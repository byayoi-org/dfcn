// Resolve setupadventure's addst returns relative to nearby bound calls,
// not relative to a particular game's executable base.
static uintptr_t native_adventure_setup_writer(uintptr_t caller) {
    if (!caller) return 0;
    static const auto civ = native_reference_address(native_history_profile_base(), 0x627ac2);
    if (!civ || caller < civ - (0x627ac2 - 0x6243e4)) return 0;
    auto site = caller + 0x627ac2 - civ;
    if (site > 0x630d46) {
        // Keep the existing bindings for both equipment loops, without
        // redirecting either call into the embark-specific draw wrapper.
        static const auto left = native_reference_address(native_history_profile_base(), 0x631ac1);
        static const auto right = native_reference_address(native_history_profile_base(), 0x632b7c);
        if (!left || !right || caller > right + (0x63493e - 0x632b7c)) return 0;
        site = caller < right - (0x632b7c - 0x63257b)
            ? caller + 0x631ac1 - left : caller + 0x632b7c - right;
        if (site < 0x630dc9) return 0;
    }
    // The value, facet and need switches each contain one addst per
    // alternative. Do not include the intervening rating or [C] writers.
    if ((site >= 0x62e308 && site <= 0x62e9c2) ||
            (site >= 0x62eded && site <= 0x62f83d) ||
            (site >= 0x63011e && site <= 0x630736)) return site;
    switch (site) {
    case 0x6243e4: case 0x62489e: case 0x6248f5: case 0x624b1e: case 0x624b64:
    case 0x624c50: case 0x625013: case 0x6252a0: case 0x6252f9: case 0x6253db:
    case 0x62543b: case 0x62564b: case 0x625e70: case 0x625fab: case 0x626187:
    case 0x626280: case 0x626d59: case 0x626dd7: case 0x626e4f: case 0x626e82:
    case 0x626eb5: case 0x627ac2: case 0x627d0d: case 0x627dfe:
    case 0x628201: case 0x6282f6: case 0x62835f: case 0x628381: case 0x6283aa: case 0x628525:
    case 0x628588: case 0x628665:
    case 0x628954: case 0x62898e: case 0x6289c8: case 0x628a02: case 0x628a39: case 0x628a70:
    case 0x62bd2b: case 0x62c434: case 0x62c62c:
    case 0x62c9ec: case 0x62cab0: case 0x62caea:
    case 0x62da7b: // setup_character_info.appearance_text.text[i]
    case 0x62dbdd: case 0x62dc21: case 0x62dd1f: case 0x62de09: case 0x62de3c: case 0x62defe:
    case 0x62dfe3: case 0x62e02d: case 0x62e076: case 0x62e0c0:
    case 0x62e109: case 0x62e153: case 0x62e19c: case 0x62e1f5:
    case 0x62ebf3: // neutral slot
    case 0x62fe85: case 0x62ff4b: case 0x630015: // retained personality paragraphs
    case 0x63079f: case 0x6307fa: case 0x630855: case 0x6308ad:
    case 0x6309c0: case 0x630ade: case 0x630ba3: case 0x630c7d: case 0x630d46:
    case 0x630dc9: case 0x630e0c: // shared equipment/pet balance
    case 0x630eff: case 0x630fda: case 0x631091: case 0x6313bb: case 0x631427:
    case 0x63169f: case 0x6316df: case 0x63171d: // selected category (Classic or two halves)
    case 0x631ac6: case 0x631ba6: // selected item and full price
    case 0x63257b: case 0x6325f9: // available category and optional restriction
    // 632873 submits the editable filter and blinking cursor, not a label.
    case 0x632b81: case 0x632bf3: case 0x632c20: // choice, price and unit
    case 0x6332ee: case 0x6333de: case 0x6337d5: case 0x63388b: case 0x6339d0:
    case 0x633f50: case 0x634017: // available mount/pet and price
    case 0x63437e: case 0x6343b5: // party and solo departure titles
    case 0x6344e0: case 0x63452b: // historical figure or character sheet
    case 0x63465e: case 0x63493e: // Go! and optional starting sites
        return site;
    default:
        return 0;
    }
}

struct NativeAdventureSpeciesCard {
    uintptr_t screen = 0;
    // Addresses are identity tokens only; the next hover can free the rows.
    std::vector<uintptr_t> owners;
    int split = 0;
    std::string distribution;
    NativeHealthRaw raw;
};

static std::string native_adventure_caste_description(uintptr_t creature, int16_t index) {
    NativeBorrowedVector<uintptr_t> castes;
    if (!creature || index < 0 || !native_history_read_vector(native_history_object_member(
            creature, "creature_raw", "caste", sizeof(castes)), castes)) return {};
    const auto caste = native_history_vector_at(castes, index);
    std::string description;
    if (!caste || !native_history_copy_string(native_history_object_member(
            caste, "caste_raw", "description", sizeof(NativeString)), description)) return {};
    return normalize_utterance(description);
}

// Both previews use the Health grammar. Reuse only the RAW identity, not
// the personal appearance: the layout key also includes the full source.
const NativeKnowledgeLayout &Overlay::prepare_native_adventure_description(
        const std::string &source, int width, std::shared_ptr<const NativeHealthRaw> raw) const {
    for (const auto &layout : native_knowledge_layouts_) {
        const auto &prior = layout.health_raw;
        if (prior && prior->unit_id == -1 && prior->race == raw->race &&
                prior->caste == raw->caste && prior->description == raw->description) {
            raw = prior;
            break;
        }
    }
    return prepare_native_knowledge_layout(source, width, false, true, false, false,
        -1, false, {}, true, raw);
}

// The hovered RAW id is independent of the Select button's list cursor.
// Read the prompt, spacer, line identities and caste together while the
// native renderer still owns this particular race_desc.
static std::shared_ptr<const NativeAdventureSpeciesCard> native_adventure_species_card(
        uintptr_t screen, const NativeDrawnTextRow &first) {
    const auto field = [&](std::string_view name, size_t size) {
        return native_history_object_member(screen, "viewscreen_setupadventurest", name, size);
    };
    NativeBorrowedVector<uintptr_t> lines, creatures;
    int32_t race = -1;
    if (!native_history_copy(field("race_desc_index", 4), race) || race < 0 ||
            !native_history_read_vector(field("race_desc.text", 24), lines) ||
            !lines.valid(4096) || !lines.size() || first.y < 0 ||
            first.y >= first.draw_dimy - 7 ||
            !native_history_read_vector(native_history_global(0x24eca68), creatures)) return {};
    const auto creature = native_history_vector_at(creatures, race);
    if (!creature) return {};
    auto card = std::make_shared<NativeAdventureSpeciesCard>();
    card->screen = screen;
    card->raw.race = race;
    card->raw.caste = 0;
    card->owners.resize(std::min(lines.size(), static_cast<size_t>(first.draw_dimy - 7 - first.y)));
    if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(lines.begin),
            card->owners.data(), card->owners.size() * sizeof(uintptr_t)) ||
            card->owners.front() != first.address) return {};
    for (const auto owner : card->owners) {
        std::string line;
        if (!native_history_copy_string(owner, line)) return {};
        const auto part = trim_view(line);
        if (part.empty()) break;
        if (card->split) card->distribution += ' ';
        card->distribution += part;
        ++card->split;
    }
    if (!card->split) return {};
    if (card->split + 1 < static_cast<int>(card->owners.size()))
        card->raw.description = native_adventure_caste_description(creature, card->raw.caste);
    return card;
}

// Only the list and footer use frame-local objects. The body instead passes
// pointers into the persistent race_desc box; never derive a frame from them.
static void capture_native_adventure_species(NativeDrawnTextRow &row) {
    if (row.top_layer) return;
    const auto site = native_adventure_setup_writer(row.native_caller);
    row.adventure_setup_writer = static_cast<uint32_t>(site);
    if (site == 0x62c434 || site == 0x62c62c) {
        // The two temporaries are reused for every Home button. Record
        // the loop's goodsite index, not the selected or hovered site.
        const uintptr_t local = site == 0x62c434 ? 0x1300 : 0x1180;
        if (row.address < local + 0x100) return;
        const uintptr_t frame = row.address - local;
        uintptr_t owner = 0, sites = 0;
        int32_t index = -1;
        if (native_history_copy(frame - 0x78, owner) && owner &&
                native_history_copy(frame - 0x38, sites) && sites &&
                sites == native_history_object_member(owner, "setup_character_info",
                    "goodsite", sizeof(NativeBorrowedVector<uintptr_t>)) &&
                native_history_copy(frame - 0x7c, index) && index >= 0)
            row.adventure_home_index = index;
        return;
    }
    // In the private writer the footer belongs to a different registry.
    // Freeze the text and RAW on the first native row, before the cursor
    // can move to another list entry and replace the retained text box.
    if (g_native_species_output && (site == 0x625013 || site == 0x625e70)) {
        if (row.y == g_native_species_card.frames.front().y + 1)
            row.adventure_species_card = native_adventure_species_card(g_native_species_owner, row);
        return;
    }
    const bool list = site == 0x624c50 || site == 0x625fab;
    if (!list && site != 0x62543b && site != 0x626280) return;
    const bool child = site == 0x625fab || site == 0x626280;
    const uintptr_t local = list ? (child ? 0x12a0 : 0x12c0) : (child ? 0x1a80 : 0x1a20);
    if (row.address < local + 0x100) return;
    const uintptr_t frame = row.address - local;
    uintptr_t screen = 0;
    if (!native_history_copy(frame - 0x50, screen) || !screen ||
            !native_history_object_is(screen, "viewscreen_setupadventurest")) return;
    const auto field = [&](std::string_view name, size_t size) {
        return native_history_object_member(screen, "viewscreen_setupadventurest", name, size);
    };
    if (!list && !g_native_species_card.ready) {
        // Both footer writers run after the last card line. The registry
        // lock is held by remember_native_drawn_text_row; bind the snapshot
        // to this draw batch rather than retaining a previous hover.
        const uint32_t writer = child ? 0x625e70 : 0x625013;
        const auto first = std::find_if(g_native_drawn_text_rows.begin(),
            g_native_drawn_text_rows.end(), [&](const NativeDrawnTextRow &line) {
                return line.adventure_setup_writer == writer && line.draw_epoch == row.draw_epoch &&
                    line.draw_grid == row.draw_grid;
            });
        if (first != g_native_drawn_text_rows.end())
            row.adventure_species_card = native_adventure_species_card(screen, *first);
    }
    const auto ids = field(child ? "valid_subrace" : "valid_race", 24);
    NativeBorrowedVector<int32_t> valid;
    int32_t index = -1, id = -1;
    if (list) {
        uintptr_t vector = 0;
        if (!native_history_copy(frame - 0x70, vector) || vector != ids ||
                !native_history_copy(frame - 0x8c, index)) return;
    } else if (!native_history_copy(field(child ? "selected_subrace" : "selected_race", 4), index)) {
        return;
    }
    if (index < 0 || !native_history_copy(ids, valid) || !valid.valid() ||
            static_cast<size_t>(index) >= valid.size() ||
            !native_history_copy(reinterpret_cast<uintptr_t>(valid.begin) + index * sizeof(id), id)) return;
    if (list) {
        row.adventure_species_id = id;
        return;
    }
    // The map is painted after the footer. A hover substitutes its own
    // list of highlighted entities for the current selection's list.
    uint8_t hovering = 0;
    NativeBorrowedVector<int32_t> highlights;
    if (!native_history_copy(frame - 0x3c, hovering) || hovering > 1) return;
    const auto address = hovering ? frame + (child ? 0x210 : 0x1f8) : field("highlight_entity_id", 24);
    if (native_history_copy(address, highlights) && highlights.valid())
        row.adventure_species_map = (child || id != -2) && highlights.size() != 0;
}

// The classic overview reserves a square but only draws samples whose
// centers lie inside the world. A small or non-square world can leave
// native description text below or beyond the actual map.
static SDL_Rect native_adventure_species_map_rect(int cols, int rows, bool highlighted) {
    if (!highlighted || !native_ui_classic().value_or(false)) return {};
    const int side = std::min(cols - 80, rows - 25) + 21;
    if (side <= 0) return {};
    SDL_Rect bounds{cols - side - 1, 1, side, side};
    uintptr_t world = 0;
    if (!native_history_copy(native_history_global(0x24ebb58), world) || !world) return bounds;
    const auto samples = [&](std::string_view axis) {
        int32_t size = 0;
        if (!native_history_copy(native_history_object_member(world, "world_data", axis, 4), size) ||
                size < 1 || size > 2048) return side;
        const int step = std::max(1, (size + side - 2) / side);
        return std::min(side, (size - step / 2 + step - 1) / step);
    };
    bounds.w = samples("world_width");
    bounds.h = samples("world_height");
    return bounds;
}

bool Overlay::find_native_adventure_species_matches(int only_y,
        const unsigned char *screen_override, std::vector<Match> &result) const {
    const auto screen = native_current_viewscreen();
    int32_t mode = -1;
    if (!native_species_view(screen, mode) || (mode != 1 && mode != 2)) return false;
    // This page also owns incomplete draws. Do not let a missing RAW or a
    // partially rebuilt text box fall through to word-by-word translation.
    if ((screen_override && screen_override != gps_->screen) ||
            gps_->tile_pixel_x <= 0 || gps_->tile_pixel_y <= 0) return true;
    const bool child = mode == 2;
    const int cols = gps_->dimx, bottom = gps_->dimy - 7;
    const int tw = gps_->tile_pixel_x, th = gps_->tile_pixel_y;
    const int origin_x = (gps_->screen_pixel_x - cols * tw) / 2;
    const int origin_y = (gps_->screen_pixel_y - gps_->dimy * th) / 2;
    const auto draws = captured_native_drawn_text_view(false);
    NativeBorrowedVector<uintptr_t> creatures;
    if (!native_history_read_vector(native_history_global(0x24eca68), creatures)) creatures = {};
    const auto creature_at = [&](int32_t id) -> uintptr_t {
        if (id < 0) return 0;
        return native_history_vector_at(creatures, static_cast<size_t>(id));
    };
    const auto phrase = [&](const std::string &key, const std::string &source)
            -> std::optional<std::string> {
        if (auto target = exact_literal_translation(source)) return target;
        const auto found = history_semantic_templates_.find(key);
        if (found == history_semantic_templates_.end()) return {};
        const Rule &rule = rules_[static_cast<size_t>(found->second)];
        size_t end = 0;
        std::vector<std::string> captures;
        if (!match_template(rule, source, 0, &end, &captures) || end != source.size()) return {};
        bool complete = false;
        auto target = translate_template_captures(rule, captures, &complete);
        if (!complete || target.empty()) return {};
        return target;
    };
    SDL_Rect overview{};
    const auto source_ink = [&](const NativeDrawnTextRow &draw, int length) {
        auto ink = draw.source.substr(0, length);
        if (draw.y >= overview.y && draw.y < overview.y + overview.h) {
            const int begin = std::max(0, overview.x - draw.x);
            const int end = std::min(length, overview.x + overview.w - draw.x);
            // Only these cells were replaced by the later native map pass.
            if (begin < end) std::fill(ink.begin() + begin, ink.begin() + end, ' ');
        }
        return ink;
    };
    const auto caption = [&](const NativeDrawnTextRow &draw, std::optional<std::string> target,
                             int width, bool left, int right) {
        if (!target || (only_y >= 0 && only_y != draw.y)) return;
        const int room = std::min(cols, right) - draw.x;
        if (room <= 0) return;
        const int length = std::min(room, static_cast<int>(draw.source.size()));
        Match m{draw.x, draw.y, length, kAdventureSetupCaptionRule,
            std::move(*target), source_ink(draw, length)};
        m.native_map_text_top = draw.top_layer;
        m.layout_x = draw.x;
        m.layout_y = draw.y;
        m.layout_length = std::min(room, width);
        m.layout_clip_right = draw.x + m.layout_length;
        m.layout_native_clip = SDL_Rect{origin_x + draw.x * tw, origin_y + draw.y * th,
            m.layout_length * tw, th};
        m.layout_left = left;
        m.layout_ellipsize = true;
        m.layout_prepared = true;
        m.layout_foreground_rgb = draw.foreground_rgb;
        result.push_back(std::move(m));
    };

    std::vector<const NativeDrawnTextRow *> document;
    const NativeDrawnTextRow *wilderness = nullptr;
    std::optional<bool> map;
    std::shared_ptr<const NativeAdventureSpeciesCard> card;
    for (const auto &draw : draws) {
        const auto site = draw.adventure_setup_writer;
        if (!site || child != (site >= 0x62564b) || !draw.address ||
                draw.draw_grid != gps_->screen || draw.draw_dimx != cols ||
                draw.draw_dimy != gps_->dimy || draw.x < 0 || draw.x >= cols ||
                draw.y < 0 || draw.y >= gps_->dimy) continue;
        if (draw.adventure_species_map) map = draw.adventure_species_map;
        if (draw.adventure_species_card) card = draw.adventure_species_card;
        switch (site) {
        case 0x625013: case 0x625e70:
            if (draw.y < bottom) document.push_back(&draw);
            break;
        case 0x624c50: case 0x625fab: {
            // The same addst temporary is reused and may already have
            // been shortened. Its own valid_race entry supplies name[0].
            std::string name;
            const auto creature = creature_at(draw.adventure_species_id);
            if (creature)
                native_history_copy_string(native_history_object_member(creature,
                    "creature_raw", "name", sizeof(NativeString)), name);
            auto target = name.empty() ? std::optional<std::string>{} :
                translate_creature_descriptor(name, true);
            if (!target) target = translate_creature_descriptor(draw.source, true);
            caption(draw, std::move(target), 34, true, cols);
            break;
        }
        case 0x62489e: case 0x6248f5:
            caption(draw, exact_literal_translation(draw.source), 34, true, cols);
            break;
        case 0x624b1e:
            wilderness = &draw;
            break;
        case 0x624b64:
            if (wilderness && wilderness->draw_epoch == draw.draw_epoch) {
                if (auto target = exact_literal_translation(
                        normalize_utterance(wilderness->source + " " + draw.source))) {
                    caption(*wilderness, std::move(target), 67, true, cols - 2);
                    caption(draw, std::string{}, 67, true, cols - 2);
                }
            }
            break;
        case 0x6252a0: case 0x626187:
            caption(draw, phrase("Select {s}", draw.source), 47, false, cols);
            break;
        case 0x6243e4: case 0x62564b: case 0x6252f9:
        case 0x6253db: case 0x62543b: case 0x626280:
            caption(draw, exact_literal_translation(draw.source),
                static_cast<int>(draw.source.size()), false, cols);
            break;
        }
    }
    if (document.empty()) return true;

    // During a partial producer pass the footer may not yet exist. Only a
    // live text box owning this exact first NativeString can supply it.
    const auto &first = *document.front();
    if (!card) card = native_adventure_species_card(screen, first);
    if (!card || card->screen != screen || card->owners.front() != first.address) return true;
    const int left = first.x, top = first.y;
    const int count = static_cast<int>(card->owners.size());
    std::vector<const NativeDrawnTextRow *> rows(count);
    for (const auto *draw : document) {
        const int i = draw->y - top;
        if (i >= 0 && i < count && draw->x == left && draw->draw_epoch == first.draw_epoch &&
                card->owners[i] == draw->address) rows[i] = draw;
    }

    // A private card owns every submitted column, regardless of the map.
    // Only a non-isolated native fallback can have overwritten source cells.
    const bool isolated = native_setup_card_view(gps_);
    if (!isolated && !g_native_species_map.ready)
        overview = native_adventure_species_map_rect(cols, gps_->dimy, map.value_or(true));
    const int right = isolated ? g_native_species_card.frames.front().x +
        g_native_species_card.frames.front().w - 2 : std::min(cols - 2, left + 67);
    const int width = right - left;
    if (width <= 0) return true;
    const int split = card->split;
    if (auto target = phrase(child ? "{s} can start in the indicated locations above." :
            "{s} live in the indicated locations above.", card->distribution)) {
        caption(first, std::move(target), width, true, right);
        for (int i = 1; i < split; ++i)
            if (rows[i]) caption(*rows[i], std::string{}, width, true, right);
    }
    const int body = split + 1;
    if (body >= count || !rows[body] || card->raw.description.empty()) return true;

    const auto &layout = prepare_native_adventure_description(card->raw.description, width,
        std::shared_ptr<const NativeHealthRaw>(card, &card->raw));
    if (layout.lines.empty() || layout.line_height_pixels <= 0) return true;
    const int height = bottom - top - body;
    const SDL_Rect clip{origin_x + left * tw, origin_y + (top + body) * th, width * tw, height * th};
    const int line_height = layout.line_height_pixels;
    for (int row = 0; row < height; ++row) {
        const int i = body + row, y = top + i;
        if (only_y >= 0 && y != only_y) continue;
        const auto *draw = i < count ? rows[i] : nullptr;
        const int line = (row * th + line_height - 1) / line_height;
        const int pixel_top = line * line_height;
        const bool owns_line = pixel_top < (row + 1) * th &&
            static_cast<size_t>(line) < layout.lines.size();
        if (!draw && !owns_line) continue;
        const int length = draw ? std::min(right - left,
            static_cast<int>(draw->source.size())) : 0;
        Match m{left, y, length, kAdventureRaceDescriptionRule,
            owns_line ? layout.lines[line] : std::string{},
            draw ? source_ink(*draw, length) : std::string{}};
        m.native_map_text_top = first.top_layer;
        m.translation_result = layout.translation_result;
        m.language_converted = config_.language == "zh-Hant";
        m.layout_x = left;
        m.layout_y = y;
        m.layout_length = width;
        m.layout_left = m.layout_prepared = m.layout_fixed_baseline = true;
        m.layout_reflowed_paragraph = true;
        m.layout_line_height_pixels = line_height;
        m.layout_native_clip = clip;
        m.layout_clip_right = left + width;
        m.layout_horizontal_rule = owns_line && layout.divider_lines.contains(line);
        if (owns_line) m.layout_pixel_y = pixel_top - row * th;
        m.layout_foreground_rgb = rows[body]->foreground_rgb;
        result.push_back(std::move(m));
    }
    return true;
}

static SDL_Rect native_setup_layer_pixels(const graphicst &view, const SDL_Rect &frame) {
    const int tw = view.tile_pixel_x, th = view.tile_pixel_y;
    return {(view.screen_pixel_x - view.dimx * tw) / 2 + frame.x * tw,
        (view.screen_pixel_y - view.dimy * th) / 2 + frame.y * th, frame.w * tw, frame.h * th};
}

void Overlay::render_native_species_card(SDL_Renderer *renderer) {
    auto &layer = g_native_species_card;
    auto *view = layer.foreground.graphics();
    const auto &bounds = layer.frames.front();
    NativeDfhackLayerRendererGrid input(layer.native_renderer, *view);
    struct Restore {
        Overlay &owner;
        graphicst *previous;
        ~Restore() { owner.bind_render_graphics(previous); }
    } restore{*this, bind_render_graphics(view)};
    NativeUiReadScope component(view, nullptr);
    NativeInfoCapturedTextScope captions(g_native_species_text);
    std::vector<Match> matches;
    if (config_.enabled && face_ && !rules_.empty()) {
        try {
            if (g_native_species_mode == 4)
                find_native_adventure_origin_matches(-1, nullptr, matches);
            else
                find_native_adventure_species_matches(-1, nullptr, matches);
        } catch (...) { matches.clear(); }
    }
    // The inside of the native frame is opaque even where no tile is
    // submitted. A short translation must never expose the map through it.
    const auto panel = native_setup_layer_pixels(*view, bounds);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(renderer, &panel);
    native_ui_paint_grid(layer, renderer, matches, &bounds);
    for (const auto &match : matches) draw_match(renderer, match);
}

static void native_species_present_layers(SDL_Renderer *renderer) {
    auto &world = g_native_species_map;
    auto &card = g_native_species_card;
    if (!world.ready && !card.ready) return;
    const auto screen = native_current_viewscreen();
    int32_t mode = -1;
    if (screen != g_native_species_owner || !native_species_view(screen, mode) ||
            mode != g_native_species_mode) return;

    // Both targets use the original logical canvas. Only paint order
    // determines visibility where the opaque card overlaps the map.
    if (world.ready) {
        native_ui_present_layer(world, g_native_species_map_target, renderer, [](SDL_Renderer *out) {
            auto &layer = g_native_species_map;
            NativeDfhackLayerRendererGrid input(layer.native_renderer, *layer.foreground.graphics());
            native_ui_paint_grid(layer, out, {}, &layer.frames.front());
        });
    }
    if (card.ready)
        native_ui_present_layer(card, g_native_species_card_target, renderer,
            [](SDL_Renderer *out) { g_overlay.render_native_species_card(out); });
}
