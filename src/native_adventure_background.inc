// setupadventure draws the active character's name and species before
// dispatching to any tab. A change of tab does not change their owner.
static uintptr_t native_adventure_active_sheet(uintptr_t screen) {
    const auto field = [&](std::string_view member, size_t size) {
        return native_history_object_member(screen, "viewscreen_setupadventurest", member, size);
    };
    int32_t selected = -1;
    NativeBorrowedVector<uintptr_t> sheets;
    if (!native_history_copy(field("active_sheet_index", sizeof(selected)), selected) ||
            selected < 0 || !native_history_read_vector(field("csheet", sizeof(sheets)), sheets) ||
            !sheets.valid(64)) return 0;
    return native_history_vector_at(sheets, static_cast<size_t>(selected));
}

// The separate overview map must not follow the header to other tabs.
static uintptr_t native_adventure_background_sheet(uintptr_t screen) {
    const auto sheet = native_adventure_active_sheet(screen);
    return native_adventure_background_active(sheet) ? sheet : 0;
}

// Departure belongs to the whole party, not the last edited character.
// Its ownership survives a missing active sheet or a frame without captions.
static NativeAdventureProfileView native_adventure_profile_view(uintptr_t screen) {
    int32_t mode = -1;
    if (!screen || !native_history_object_is(screen, "viewscreen_setupadventurest") ||
            !native_history_copy(native_history_object_member(screen, "viewscreen_setupadventurest",
                "mode", sizeof(mode)), mode)) return {};
    if (mode == 12) return {.departure = true};
    if (mode != 5) return {};
    const auto owner = native_adventure_active_sheet(screen);
    int32_t tab = -1;
    if (!owner || !native_history_copy(native_history_object_member(owner,
            "setup_character_info", "sub_mode", sizeof(tab)), tab)) return {};
    if (tab == 7 || tab == 8 || tab == 10 || tab == 11) return {owner, tab};
    return {};
}

std::pair<std::string, std::string> Overlay::native_adventure_name_pair(
        uintptr_t address, const std::string &native, const std::string &gloss) const {
    // OriginalName and EnglishName are different renderings of the
    // same language_name. Use its actual language and WORD indices for
    // pronunciation rather than reverse-matching a mod's compound name.
    NativeUnitIdentity person;
    std::array<int32_t, 7> indices{};
    const bool known = address && capture_native_history_name(
        native_history_profile_base(), address, person.name, &indices) &&
        person.name.has_name;
    person.form = NativeUnitIdentityForm::NameOnly;
    person.native_name = native;
    const auto original = native_text_to_utf8(person.native_name);
    auto spelling = original;
    if (known && person.name.uses_native_pronunciation()) {
        person.native_name_words_valid = capture_native_unit_identity_name_words(
            address, person.name, person.native_name_words, &indices);
        if (auto target = translate_native_unit_identity(person); target && !target->empty())
            spelling = std::move(*target);
    }
    // Some mod names have no resolvable WORDs. Only pronounce plain
    // groups from the OriginalName writer, never an authored nickname
    // or a language-less literal copied unchanged into both captions.
    if (!config_.native_language_original && spelling == original &&
            person.name.nickname.empty() && !contains_cjk_utf8(original) &&
            (known ? person.name.uses_native_pronunciation() : !gloss.empty() && person.native_name != gloss) &&
            std::all_of(person.native_name.begin(), person.native_name.end(), [](unsigned char ch) {
                return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    is_cp437_latin_letter_byte(ch) || ch == ' ' || ch == '-';
            })) {
        std::istringstream input(person.native_name);
        std::string group, phonetic;
        while (input >> group) {
            if (!phonetic.empty()) phonetic += "·";
            phonetic += transliterate_native_language_word(group);
        }
        if (!phonetic.empty()) spelling = std::move(phonetic);
    }
    // The departure roster only submits OriginalName.
    if (gloss.empty()) return {std::move(spelling), {}};
    auto english = translate_english_character_name(gloss, person.name.first_name);
    if (!english && known) english = translate_history_name(person.name, true);
    return {std::move(spelling), "“" + english.value_or(native_text_to_utf8(gloss)) + "”"};
}

// Both Home and departure can abbreviate a site's EnglishName before
// submitting it. Use the full identity for the current list element only.
std::optional<std::string> Overlay::native_adventure_site_caption(uintptr_t site,
        const NativeDrawnTextRow &draw) const {
    const auto base = native_history_profile_base();
    NativeHistoryName identity;
    if (site && capture_native_history_name(base,
            native_history_object_field(site, "world_site", 0), identity) &&
            capture_native_history_site_name_context(base, site, identity, true)) {
        const auto english = reconstruct_site_english_name(identity);
        const auto &ink = draw.source;
        if (english && (*english == ink || (ink.ends_with("...") &&
                english->starts_with(ink.substr(0, ink.size() - 3))))) {
            if (auto target = translate_adventure_home_name(*english, &identity)) return target;
        }
    }
    return translate_adventure_home_name(draw.complete_source.empty() ? draw.source : draw.complete_source);
}

void Overlay::append_native_adventure_sheet(std::vector<std::string> *rows,
        std::vector<Match> &out, int only_y, const unsigned char *screen_override) const {
    if ((screen_override && screen_override != gps_->screen) ||
            gps_->tile_pixel_x <= 0 || gps_->tile_pixel_y <= 0) return;
    const auto screen = native_current_viewscreen();
    if (!screen || !native_history_object_is(screen, "viewscreen_setupadventurest")) return;
    int32_t mode = -1;
    if (!native_history_copy(native_history_object_member(screen, "viewscreen_setupadventurest",
            "mode", sizeof(mode)), mode) || mode != 5) return;
    const auto owner = native_adventure_active_sheet(screen);
    if (!owner) return;
    const auto field = [&](std::string_view member, size_t size) {
        return native_history_object_member(owner, "setup_character_info", member, size);
    };
    const int cols = gps_->dimx, height = gps_->dimy;
    const auto draws = captured_native_drawn_text_view(false);
    using Row = NativeDrawnTextRow;
    const Row *name = nullptr, *open = nullptr, *gloss = nullptr, *close = nullptr;
    const Row *label = nullptr, *species = nullptr;
    std::vector<const Row *> titles(height), types, occupations, biography, appearance;
    for (const auto &draw : draws) {
        if (!draw.adventure_setup_writer || !draw.address || draw.draw_grid != gps_->screen ||
                draw.draw_dimx != cols || draw.draw_dimy != height || draw.source.empty() ||
                draw.x < 0 || draw.x >= cols || draw.y < 0 || draw.y >= height ||
                draw.source.size() > static_cast<size_t>(cols - draw.x)) continue;
        switch (draw.adventure_setup_writer) {
        case 0x628201: label = &draw; break;
        case 0x6282f6: name = &draw; break;
        case 0x62835f: open = &draw; break;
        case 0x628381: gloss = &draw; break;
        case 0x6283aa: close = &draw; break;
        case 0x628525: species = &draw; break;
        case 0x62da7b: appearance.push_back(&draw); break;
        case 0x62bd2b: biography.push_back(&draw); break;
        case 0x62c434: titles[draw.y] = &draw; break;
        case 0x62c62c: types.push_back(&draw); break;
        case 0x62c9ec: // Race/caste profession formatter
        case 0x62cab0: // Entity position title
        case 0x62caea: // Missing position: "Squad member"
            occupations.push_back(&draw);
            break;
        }
    }
    const auto complete = [](const Row &row) -> const std::string & {
        return row.complete_source.empty() ? row.source : row.complete_source;
    };
    // Suppression always uses the submitted cells. Display coordinates and
    // clipping come from this single button, never a neighbouring list row.
    const auto caption = [&](const Row &draw, std::string ink, std::string target,
            SDL_Rect box, bool align_left = true) {
        const int right = box.x + box.w;
        if (box.x < 0 || right > cols || box.y < 0 || box.y + box.h > height ||
                draw.x < box.x || draw.x >= right || ink.empty() || target.empty()) return;
        const int length = std::min(right - draw.x, static_cast<int>(ink.size()));
        if (rows) std::fill_n((*rows)[draw.y].begin() + draw.x, length, ' ');
        if (only_y >= 0 && only_y != draw.y) return;
        Match m{draw.x, draw.y, length, kNativeAdventureSheetRule,
            std::move(target), ink.substr(0, length)};
        m.native_map_text_top = false;
        m.native_picture_caption_box = box;
        m.layout_native_clip = native_setup_layer_pixels(*gps_, box);
        m.layout_x = draw.x;
        m.layout_y = draw.y;
        if (box.h == 3) {
            // Native rows occupy the middle and bottom of a three-cell
            // skin. Center the pair without changing either source span.
            --m.layout_y;
            m.layout_pixel_y = gps_->tile_pixel_y / 2;
        }
        m.layout_fixed_baseline = m.layout_reflowed_control = true;
        m.layout_prepared = m.layout_ellipsize = true;
        m.layout_left = align_left;
        m.layout_length = right - draw.x;
        m.layout_clip_right = right;
        m.layout_foreground_rgb = draw.foreground_rgb;
        out.push_back(std::move(m));
    };
    if (label) {
        if (auto target = exact_literal_translation(complete(*label)))
            caption(*label, label->source, std::move(*target),
                {label->x, label->y, static_cast<int>(label->source.size()), 1}, false);
    }
    uint8_t editing = 1;
    if (name && open && gloss && close &&
            native_history_copy(field("entering_name", sizeof(editing)), editing) && !editing &&
            name->draw_epoch == gloss->draw_epoch && open->draw_epoch == gloss->draw_epoch &&
            close->draw_epoch == gloss->draw_epoch && name->y + 1 == gloss->y &&
            open->y == gloss->y && close->y == gloss->y && name->x == open->x &&
            open->x + 1 == gloss->x && close->x == gloss->x + static_cast<int>(gloss->source.size())) {
        auto [spelling, meaning] = native_adventure_name_pair(
            field("name.first_name", sizeof(NativeString)), complete(*name), complete(*gloss));
        const SDL_Rect box{name->x, name->y - 1, std::min(35, cols - name->x), 3};
        caption(*name, name->source, std::move(spelling), box);
        caption(*open, open->source + gloss->source + close->source,
            std::move(meaning), box);
    }
    if (species) {
        std::string_view visible = species->source;
        const auto sex = take_unit_sex_suffix(visible);
        std::string raw;
        int16_t race = -1, caste = -1;
        // This writer resizes the species to 24 bytes BEFORE adding sex.
        // Restore only a proven prefix of the current race/caste, never a
        // similarly spelled ID from another character or a previous tab.
        if (visible.size() == 24 && native_history_copy(field("race", sizeof(race)), race) && race >= 0) {
            const auto prefix = lower(std::string(visible));
            const auto matches = [&](int16_t index) {
                return native_adventure_raw_singular(race, index, raw) &&
                    lower(raw).starts_with(prefix);
            };
            if ((native_history_copy(field("caste", sizeof(caste)), caste) && caste >= 0 &&
                    matches(caste)) || matches(-1)) visible = raw;
        }
        auto target = translate_creature_descriptor(visible, true);
        caption(*species, species->source, (target ? *target : native_text_to_utf8(visible)) + sex,
            {species->x, species->y, std::min(27, cols - species->x), 1}, false);
    }

    if (!appearance.empty()) {
        int32_t submode = -1;
        if (native_history_copy(field("sub_mode", sizeof(submode)), submode) && submode == 7) {
            append_native_adventure_appearance(owner, appearance, out, only_y);
            return;
        }
    }

    // Only the list and biography below depend on the Background tab.
    if (!rows || !native_adventure_background_active(owner)) return;
    int32_t column = -1;
    const bool have_column = (!types.empty() || !occupations.empty()) &&
        native_history_copy(field("active_column", sizeof(column)), column);
    if (have_column && column == 1) {
        // Claim the whole submitted button before any word or generated-name
        // matches. An unknown role is still an occupation, not a person.
        for (const Row *job : occupations) {
            const auto &source = complete(*job);
            auto target = translate_adventure_occupation(source, job->adventure_setup_writer == 0x62cab0);
            caption(*job, job->source, target ? std::move(*target) : native_text_to_utf8(source),
                {job->x, job->y, std::min(46, cols - job->x), 1});
        }
    }
    NativeBorrowedVector<uintptr_t> sites;
    if (!types.empty() && have_column && column == 0 &&
            native_history_read_vector(field("goodsite", sizeof(sites)), sites)) {
        for (const Row *kind : types) {
            const Row *title = kind->y ? titles[kind->y - 1] : nullptr;
            if (!title || title->x + 2 != kind->x || title->draw_epoch != kind->draw_epoch ||
                    title->adventure_home_index != kind->adventure_home_index) continue;
            const auto category = translate_world_site_type(complete(*kind));
            if (!category) continue;
            const auto site = title->adventure_home_index < 0 ? uintptr_t{} :
                native_history_vector_at(sites, title->adventure_home_index);
            const auto target = native_adventure_site_caption(site, *title);
            // The 50-column Home control reserves two columns for its
            // scrollbar. Both strings keep their native two-cell indent.
            const SDL_Rect box{title->x, title->y - 1, std::min(46, cols - title->x), 3};
            caption(*title, title->source, target.value_or(native_text_to_utf8(title->source)), box);
            caption(*kind, kind->source, *category, box);
        }
    }

    // The biography is a different retained document from background_desc
    // (the yellow hover card). Only join this sheet's consecutive writers.
    NativeBorrowedVector<uintptr_t> text;
    if (biography.empty() || !native_history_read_vector(field("background_text.text",
            sizeof(text)), text) || text.size() != biography.size()) return;
    const auto &first = *biography.front();
    const int right = std::min(cols, first.x + 60);
    const SDL_Rect box{first.x, first.y, right - first.x, std::min(7, height - first.y)};
    std::vector<Match> lines;
    std::string joined;
    for (size_t i = 0; i < biography.size(); ++i) {
        const auto &draw = *biography[i];
        if (draw.address != native_history_vector_at(text, i) || draw.draw_epoch != first.draw_epoch ||
                draw.x != first.x || draw.y != first.y + static_cast<int>(i) ||
                draw.x + static_cast<int>(draw.source.size()) > right)
            return;
        if (i) joined += ' ';
        joined += trim_view(draw.source);
        Match line{draw.x, draw.y, static_cast<int>(draw.source.size()),
            kNativeAdventureSheetRule, {}, draw.source};
        line.native_map_text_top = false;
        line.layout_foreground_rgb = draw.foreground_rgb;
        line.layout_native_clip = native_setup_layer_pixels(*gps_, box);
        lines.push_back(std::move(line));
    }
    NativeParagraphViewport viewport{};
    auto source = native_source_for_rows(lines, right, nullptr, &viewport);
    if (!source || viewport.first_line != 0 || viewport.total_lines != static_cast<int>(lines.size()))
        source = std::move(joined);
    // Restore the entire document before limiting suppression to the area
    // above the tabs. A long belief clause can wrap past the last visible row.
    if (lines.size() > static_cast<size_t>(box.h)) lines.resize(box.h);
    NativeAdventureWorship worship;
    if (!native_history_copy(field("worship_hfid", sizeof(worship.figure_id)), worship.figure_id))
        worship.figure_id = -1;
    if (!native_history_copy(field("worship_enid", sizeof(worship.religion_id)), worship.religion_id))
        worship.religion_id = -1;
    if (auto target = translate_adventure_background_source(*source, &worship))
        append_bounded_paragraph(std::move(lines), *target, *rows, out, only_y, right, right);
}

void Overlay::repair_native_adventure_sheet_edges() {
    for (const auto &m : prepared_matches_) {
        if ((m.rule != kNativeAdventureSheetRule && m.rule != kNativeAdventureAppearanceRule &&
                m.rule != kNativeConversationChoiceRule &&
                m.rule != kNativeAdventureInventoryRule &&
                m.rule != kAdventureCreationDescriptionRule) ||
                !m.native_picture_caption_box ||
                m.x <= 0 || m.length <= 0) continue;
        const auto &box = *m.native_picture_caption_box;
        const bool upper_edge = m.rule == kAdventureCreationDescriptionRule;
        if (box.h < 3 || m.y != (upper_edge ? box.y : box.y + box.h - 1)) continue;
        // A two-line button or a clipped document can overwrite the
        // Classic border. Restore its own inset glyph.
        bool top = false;
        const auto *edge = cell_at(m.x - 1, m.y, &top);
        if (!edge || top || !is_cp437_box_drawing_byte(edge[0])) continue;
        NativeBorderRepair repair;
        repair.cells = {m.x, m.y, m.length, 1};
        std::copy_n(edge, repair.cell.size(), repair.cell.begin());
        native_border_repairs_.push_back(repair);
    }
}
