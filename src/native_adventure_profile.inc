struct NativeAdventureProfileFields {
    const graphicst &gps;
    std::vector<Match> &out;
    int only_y;
    int rule;

    // Source ownership and translated geometry are separate. A centered
    // caption can fill its button, but never masks the button's padding.
    Match *operator()(const NativeDrawnTextRow &draw, std::string_view ink, std::string target,
            int width, bool left = true, int lines = 1) const {
        if ((only_y >= 0 && only_y != draw.y) || ink.empty()) return nullptr;
        width = std::min(width, int(gps.dimx) - draw.x);
        if (width <= 0 || draw.y + lines > gps.dimy) return nullptr;
        const int length = std::min(width, static_cast<int>(ink.size()));
        Match m{draw.x, draw.y, length, rule,
            std::move(target), std::string(ink.substr(0, length))};
        m.native_map_text_top = false;
        m.layout_x = draw.x;
        m.layout_y = draw.y;
        m.layout_length = width;
        m.layout_left = left;
        m.layout_prepared = m.layout_fixed_baseline = m.layout_reflowed_control = true;
        m.layout_ellipsize = true;
        m.layout_clip_right = draw.x + width;
        m.layout_native_clip = native_setup_layer_pixels(gps, {draw.x, draw.y, width, lines});
        m.layout_foreground_rgb = draw.foreground_rgb;
        if (lines == 2) m.layout_pixel_y = gps.tile_pixel_y / 2;
        out.push_back(std::move(m));
        return &out.back();
    }
};

// A returning adventurer can have a different name on their historical
// figure. The two OriginalName calls already tell us which owner was used.
static uintptr_t native_adventure_departure_name(uintptr_t sheet, bool historical) {
    if (!sheet) return 0;
    if (!historical) return native_history_object_member(sheet,
        "setup_character_info", "name.first_name", sizeof(NativeString));
    int32_t index = -1;
    NativeBorrowedVector<uintptr_t> records;
    if (!native_history_copy(native_history_object_member(sheet, "setup_character_info",
            "nemesis_index", sizeof(index)), index) || index < 0 ||
            !native_history_read_vector(native_history_page_address(
                NativeHistoryPageSymbol::Nemeses), records)) return 0;
    const auto record = native_history_vector_at(records, index);
    uintptr_t figure = 0;
    if (!record || !native_history_copy(record + 0x10, figure) || !figure) return 0;
    return native_history_object_member(figure, "historical_figure", "name.first_name", sizeof(NativeString));
}

// Each setup tab or the final party page owns its entire native view.
// The game can replace the last byte of a label, rotate its output buffer,
// or omit an action entirely. None of these changes the active page.
bool Overlay::find_native_adventure_profile_matches(int only_y,
        const unsigned char *screen_override, std::vector<Match> &out) const {
    const auto screen = native_current_viewscreen();
    const auto view = native_adventure_profile_view(screen);
    if (!view) return false;
    if ((screen_override && screen_override != gps_->screen) ||
            gps_->tile_pixel_x <= 0 || gps_->tile_pixel_y <= 0) return true;

    NativeCapturedTextReadScope read_scope;
    const auto owner = view.sheet;
    const int32_t tab = view.tab;
    if (!view.departure) append_native_adventure_sheet(nullptr, out, only_y, screen_override);
    uint8_t editing = 0;
    const bool personality = tab == 8 && native_history_copy(native_history_object_member(
        owner, "setup_character_info", "doing_specific_personality", sizeof(editing)), editing);
    if (personality && !editing) append_adventure_personality_description(out, only_y);

    using Row = NativeDrawnTextRow;
    const auto draws = captured_native_drawn_text_view(false);
    const int cols = gps_->dimx, height = gps_->dimy;
    const auto valid = [&](const Row &draw) {
        return draw.adventure_setup_writer && draw.address && draw.draw_grid == gps_->screen &&
            draw.draw_dimx == cols && draw.draw_dimy == height && !draw.source.empty() &&
            draw.x >= 0 && draw.x < cols && draw.y >= 0 && draw.y < height &&
            draw.source.size() <= static_cast<size_t>(cols - draw.x);
    };
    const auto complete = [](const Row &draw) -> const std::string & {
        return draw.complete_source.empty() ? draw.source : draw.complete_source;
    };
    const bool loadout = tab == 10 || tab == 11;
    const NativeAdventureProfileFields field{*gps_, out, only_y,
        loadout || view.departure ? kNativeAdventureSheetRule : kAdventurePersonalityFieldRule};
    const auto literal = [&](const Row &draw, int width, bool left = true) {
        if (auto target = exact_literal_translation(complete(draw)))
            field(draw, draw.source, std::move(*target), width, left);
    };

    if (view.departure) {
        const auto member = [&](std::string_view name, size_t size) {
            return native_history_object_member(screen, "viewscreen_setupadventurest", name, size);
        };
        NativeBorrowedVector<uintptr_t> sheets;
        const bool roster = native_history_read_vector(member("csheet", sizeof(sheets)), sheets) &&
            sheets.valid(64);
        NativeBorrowedVector<int32_t> sites;
        int32_t scroll = 0;
        const bool choices = native_history_copy(member("final_start_site_id_cand", sizeof(sites)), sites) &&
            sites.valid() && native_history_copy(member("scroll_final", sizeof(scroll)), scroll);
        const int capacity = std::max(0, (height - 8) / 3);
        const int count = choices ? static_cast<int>(sites.size()) : 0;
        const int first = std::clamp<int>(scroll, 0, std::max(0, count - capacity));
        for (const auto &draw : draws) {
            if (!valid(draw) || (only_y >= 0 && only_y != draw.y)) continue;
            switch (draw.adventure_setup_writer) {
            case 0x63437e: case 0x6343b5:
                literal(draw, 40);
                break;
            case 0x63465e:
                literal(draw, 27, false);
                break;
            case 0x6344e0: case 0x63452b: {
                // The roster starts at y=3 and advances once per sheet,
                // including empty names. Never renumber by observed draws.
                if (!roster || draw.y < 3) break;
                const auto sheet = native_history_vector_at(sheets, draw.y - 3);
                const auto address = native_adventure_departure_name(sheet,
                    draw.adventure_setup_writer == 0x6344e0);
                if (!address) break;
                auto name = native_adventure_name_pair(address, complete(draw), {}).first;
                if (!name.empty()) field(draw, draw.source, std::move(name), 40);
                break;
            }
            case 0x63493e: {
                // Site buttons scroll independently in three-row steps.
                if (draw.y < 4 || (draw.y - 4) % 3 != 0) break;
                const int index = first + (draw.y - 4) / 3;
                int32_t id = -1;
                if (index < count)
                    native_history_copy(reinterpret_cast<uintptr_t>(sites.begin + index), id);
                const auto site = native_history_find_subject(native_history_profile_base(),
                    NativeHistoryObjectKind::Site, id);
                if (auto target = native_adventure_site_caption(site, draw))
                    field(draw, draw.source, std::move(*target), count > capacity ? 31 : 33);
                break;
            }
            }
        }
        return true;
    }

    // Flagged tab captions have two physical submits in graphics mode and
    // one in Classic. Keep both masks but give each tab just one baseline.
    std::map<uint32_t, std::array<const Row *, 2>> tabs;
    std::vector<const Row *> instruction;
    std::vector<const Row *> loadout_rows;
    int strength_x = -1;
    for (const auto &draw : draws) {
        if (!valid(draw)) continue;
        const auto site = draw.adventure_setup_writer;
        if (site >= 0x628954 && site <= 0x628a70) {
            auto &pair = tabs[site];
            if (!pair[0] || draw.y < pair[0]->y) {
                pair[1] = pair[0];
                pair[0] = &draw;
            } else pair[1] = &draw;
        } else if (site == 0x628588) {
            literal(draw, static_cast<int>(draw.source.size()));
        } else if (site == 0x628665) {
            literal(draw, 27, false);
        } else if (loadout) {
            if (site >= 0x630dc9) loadout_rows.push_back(&draw);
        } else if (tab == 7) {
            switch (site) {
            case 0x62dbdd: case 0x62dc21: literal(draw, 81); break;
            case 0x62dd1f: case 0x62de09: literal(draw, 77, false); break;
            case 0x62de3c: case 0x62defe: literal(draw, 27, false); break;
            }
        } else if (site >= 0x63079f && site <= 0x6308ad) {
            strength_x = draw.x;
            literal(draw, 13);
        } else if (site == 0x6309c0 || site == 0x630d46) {
            literal(draw, 27, false);
        } else if (site >= 0x630ade && site <= 0x630c7d) {
            literal(draw, 31, false);
        } else if (personality && editing) {
            if (site >= 0x62dfe3 && site <= 0x62e19c) {
                instruction.push_back(&draw);
            } else if (site == 0x62e1f5) {
                literal(draw, static_cast<int>(draw.source.size()));
            } else if (site >= 0x62e308 && site <= 0x62e9c2) {
                const auto &value = complete(draw);
                auto target = exact_literal_translation("Adventure performance value: " +
                    (value == "Self-control" ? std::string("Self-Control") : value));
                if (!target) target = exact_literal_translation(value);
                if (target) field(draw, draw.source, std::move(*target), 28);
            } else if (site == 0x62ebf3) {
                // The fifth cell of " N/A " can be the [C] marker.
                if (auto target = exact_literal_translation("Personality value: N/A"))
                    field(draw, draw.source, std::move(*target), 4, false);
            } else if (site >= 0x62eded && site <= 0x62f83d) {
                // Look up all 29 authored bytes (including leading spaces).
                // The first rating slot owns the last column, even if blank.
                const auto &key = complete(draw);
                const auto found = capture_translations_.find(key);
                const auto target = found != capture_translations_.end()
                    ? std::optional<std::string>(found->second) : exact_literal_translation(key);
                if (target && !target->empty()) {
                    if (auto *m = field(draw, draw.source, *target, 28))
                        layout_adventure_facet_label(*m, trim_view(key));
                }
            }
        }
    }
    for (const auto &[site, pair] : tabs) {
        const auto &first = *pair[0];
        auto target = exact_literal_translation(complete(first));
        if (!target) continue;
        const bool split = pair[1] && pair[1]->x == first.x && pair[1]->y == first.y + 1;
        const int width = static_cast<int>(first.source.size());
        field(first, first.source, std::move(*target), width, false, split ? 2 : 1);
        if (split) field(*pair[1], pair[1]->source, {}, width);
    }
    if (loadout) {
        append_native_adventure_loadout(owner, tab, loadout_rows, field);
        return true;
    }
    // The need column is shared by both subpages. A missing strength does
    // not invalidate its label, nor does a short label move the next field.
    if (tab == 8) for (const auto &draw : draws) {
        const auto site = draw.adventure_setup_writer;
        if (site < 0x63011e || site > 0x630736 || !valid(draw)) continue;
        literal(draw, strength_x > draw.x ? strength_x - draw.x : static_cast<int>(draw.source.size()));
    }

    // Join only the instruction's seven native color runs, not other ink
    // on that row. Preserve their semantic highlights after translation.
    if (!instruction.empty()) {
        const auto &first = *instruction.front();
        std::string source;
        for (const auto *part : instruction) {
            if (part->y != first.y || part->x != first.x + static_cast<int>(source.size()))
                return true;
            source += part->source;
        }
        auto target = exact_literal_translation(source);
        if (!target) return true;
        auto *m = field(first, source, std::move(*target), static_cast<int>(source.size()));
        if (!m) return true;
        std::vector<uint32_t> glyphs;
        if (!decode_utf8(m->target, glyphs)) return true;
        m->layout_ellipsize = false;
        m->layout_glyph_foreground_rgb.assign(glyphs.size(), first.foreground_rgb);
        for (const auto *part : instruction) {
            std::string term;
            switch (part->adventure_setup_writer) {
            case 0x62e02d: term = "价值观"; break;
            case 0x62e0c0: term = "人格"; break;
            case 0x62e153: term = "[C]"; break;
            default: continue;
            }
            const auto at = m->target.find(term);
            std::vector<uint32_t> before, highlight;
            if (at != std::string::npos && decode_utf8(m->target.substr(0, at), before) &&
                    decode_utf8(term, highlight))
                std::fill_n(m->layout_glyph_foreground_rgb.begin() + before.size(),
                    highlight.size(), part->foreground_rgb);
        }
    }
    return true;
}
