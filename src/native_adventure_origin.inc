// The origin picker is a different setupadventure mode from the race
// picker. A list entry and the Select action have separate owners; the
// retained civ_desc belongs to the hovered entry, not the selection.
bool Overlay::find_native_adventure_origin_matches(int only_y,
        const unsigned char *screen_override, std::vector<Match> &result) const {
    const auto screen = native_current_viewscreen();
    if (!screen || !native_history_object_is(screen, "viewscreen_setupadventurest")) return false;
    const auto field = [&](std::string_view name, size_t size) {
        return native_history_object_member(screen, "viewscreen_setupadventurest", name, size);
    };
    int32_t mode = -1;
    if (!native_history_copy(field("mode", 4), mode) || mode != 4) return false;
    if ((screen_override && screen_override != gps_->screen) ||
            gps_->tile_pixel_x <= 0 || gps_->tile_pixel_y <= 0) return true;

    const int cols = gps_->dimx, rows = gps_->dimy;
    const int tw = gps_->tile_pixel_x, th = gps_->tile_pixel_y;
    const int ox = (gps_->screen_pixel_x - cols * tw) / 2;
    const int oy = (gps_->screen_pixel_y - rows * th) / 2;
    const auto caption = [&](int x, int y, const std::string &source,
            std::optional<std::string> target, int left, int width, bool align_left, int color) {
        if (!target || (only_y >= 0 && only_y != y) || y < 0 || y >= rows ||
                x < 0 || x >= cols || left < 0 || left >= cols) return;
        width = std::min(width, cols - left);
        if (width <= 0) return;
        const int length = std::min(cols - x, static_cast<int>(source.size()));
        Match m{x, y, length, kAdventureOriginLabelRule, std::move(*target), source.substr(0, length)};
        m.native_map_text_top = false;
        m.layout_x = left;
        m.layout_y = y;
        m.layout_length = width;
        m.layout_clip_right = left + width;
        m.layout_native_clip = SDL_Rect{ox + left * tw, oy + y * th, width * tw, th};
        m.layout_prepared = m.layout_ellipsize = true;
        m.layout_left = align_left;
        m.layout_foreground_rgb = color;
        result.push_back(std::move(m));
    };

    // All of these addst writers share the already-bound civ_desc function.
    const auto draws = captured_native_drawn_text_view(false);
    const NativeDrawnTextRow *heading = nullptr, *race = nullptr, *rank = nullptr;
    const NativeDrawnTextRow *select = nullptr, *back = nullptr;
    std::vector<const NativeDrawnTextRow *> document;
    for (const auto &draw : draws) {
        if (!draw.adventure_setup_writer || !draw.address || draw.draw_grid != gps_->screen ||
                draw.draw_dimx != cols || draw.draw_dimy != rows ||
                draw.x < 0 || draw.x >= cols || draw.y < 0 || draw.y >= rows) continue;
        switch (draw.adventure_setup_writer) {
        case 0x626d59: heading = &draw; break;
        case 0x626dd7: race = &draw; break;
        case 0x626e4f: case 0x626e82: case 0x626eb5: rank = &draw; break;
        case 0x627ac2:
            if (draw.y < rows - 7) document.push_back(&draw);
            break;
        case 0x627d0d: select = &draw; break;
        case 0x627dfe: back = &draw; break;
        }
    }

    // The list's dedicated resize/draw hook holds the full, unshortened
    // title and the exact valid_civ_id element used for this row.
    const bool isolated = native_setup_card_view(gps_);
    std::vector<NativeOriginCaption> origins;
    const auto epoch = heading ? heading->draw_epoch : select ? select->draw_epoch :
        g_embark_item_capture_epoch.load(std::memory_order_acquire);
    if (!isolated) {
        std::lock_guard<std::mutex> lock(g_origin_caption_mutex);
        if (g_origin_caption_epoch == epoch) origins = g_origin_captions;
    }
    for (const auto &entry : origins) {
        if (entry.screen != screen) continue;
        caption(entry.x, entry.y, entry.visible, translate_adventure_origin_source(entry.complete),
            entry.x, entry.width, true, -1);
    }

    if (select) {
        NativeBorrowedVector<int32_t> ids;
        int32_t index = -1, id = -1;
        if (native_history_copy(field("selected_civ_id", 4), index) && index >= 0 &&
                native_history_copy(field("valid_civ_id", sizeof(ids)), ids) && ids.valid() &&
                static_cast<size_t>(index) < ids.size() &&
                native_history_copy(reinterpret_cast<uintptr_t>(ids.begin + index), id) &&
                (id == -1) == (select->source == "Select outsider"))
            caption(select->x, select->y, select->source, translate_adventure_origin_source(select->source),
                select->x, 47, false, select->foreground_rgb);
    }
    if (back)
        caption(back->x, back->y, back->source, exact_literal_translation(back->source),
            back->x, static_cast<int>(back->source.size()), false, back->foreground_rgb);
    if (heading)
        caption(heading->x, heading->y, heading->source, exact_literal_translation(heading->source),
            select ? select->x : heading->x, select ? 47 : static_cast<int>(heading->source.size()),
            false, heading->foreground_rgb);
    if (race && rank && race->draw_epoch == rank->draw_epoch && race->y == rank->y &&
            race->x + static_cast<int>(race->source.size()) + 2 == rank->x) {
        const auto source = race->source + ", " + rank->source;
        auto target = exact_literal_translation(source);
        if (!target) {
            const auto species = translate_creature_descriptor(race->source, true);
            const auto destiny = exact_literal_translation(rank->source);
            if (species && destiny) target = *species + "，" + *destiny;
        }
        caption(race->x, race->y, source, std::move(target), race->x,
            static_cast<int>(source.size()), true, race->foreground_rgb);
    }

    // Map writes can replace part of a line. Reconstruct both paragraphs
    // from the text-box NativeStrings, including the blank separator.
    if (document.empty()) return true;
    int32_t hover = -1;
    NativeBorrowedVector<uintptr_t> lines;
    if (!isolated && (!native_history_copy(field("civ_desc_id", 4), hover) || hover < 0 ||
            !native_history_read_vector(field("civ_desc.text", sizeof(lines)), lines) ||
            !lines.valid(4096) || !lines.size())) return true;
    const auto &first = *document.front();
    const int left = first.x, top = first.y;
    const int count = std::min(static_cast<int>(isolated ? g_native_origin_lines.size() :
        lines.size()), rows - 7 - top);
    const auto map = isolated || g_native_species_map.ready ? SDL_Rect{} :
        native_adventure_species_map_rect(cols, rows, true);
    const int right = isolated ? g_native_species_card.frames.front().x +
        g_native_species_card.frames.front().w - 2 : std::min(cols - 2, left + 67);
    const int width = right - left;
    if (count <= 0 || width <= 0) return true;
    std::vector<const NativeDrawnTextRow *> written(count);
    for (const auto *draw : document) {
        const int i = draw->y - top;
        if (i < 0 || i >= count || draw->x != left || draw->draw_epoch != first.draw_epoch ||
                (isolated ? g_native_origin_lines[i] : native_history_vector_at(lines, i)) !=
                    draw->address) return true;
        written[i] = draw;
    }
    for (int begin = 0; begin < count;) {
        if (!written[begin] || trim_view(written[begin]->source).empty()) {
            ++begin;
            continue;
        }
        std::string source;
        int end = begin;
        while (end < count && written[end] && !trim_view(written[end]->source).empty()) {
            if (!source.empty()) source += ' ';
            source += written[end++]->source;
        }
        const auto target = translate_adventure_origin_source(source);
        std::vector<std::string> translated;
        std::vector<std::vector<int>> colors;
        int font_pixels = 0;
        if (target && measure_paragraph_layout(*target, width, {}, {}, translated, colors, font_pixels)) {
            const int y = top + begin;
            const int bottom = end < count ? top + end : rows - 7;
            const SDL_Rect clip{ox + left * tw, oy + y * th, width * tw, (bottom - y) * th};
            const int n = std::min(bottom - y, std::max(end - begin, static_cast<int>(translated.size())));
            for (int i = 0; i < n; ++i) {
                if (only_y >= 0 && only_y != y + i) continue;
                const auto *draw = i < end - begin ? written[begin + i] : nullptr;
                auto ink = draw ? draw->source.substr(0, right - left) : std::string{};
                if (y + i >= map.y && y + i < map.y + map.h) {
                    const int from = std::max(0, map.x - left);
                    const int to = std::min(static_cast<int>(ink.size()), map.x + map.w - left);
                    if (from < to) std::fill(ink.begin() + from, ink.begin() + to, ' ');
                }
                Match m{left, y + i, static_cast<int>(ink.size()), kAdventureOriginDescriptionRule,
                    i < static_cast<int>(translated.size()) ? std::move(translated[i]) : std::string{},
                    std::move(ink)};
                m.native_map_text_top = false;
                m.language_converted = config_.language == "zh-Hant";
                m.layout_x = left;
                m.layout_y = y + i;
                m.layout_length = width;
                m.layout_prepared = m.layout_left = m.layout_reflowed_paragraph = true;
                m.layout_fixed_baseline = true;
                m.layout_line_height_pixels = th;
                m.layout_clip_right = left + width;
                m.layout_native_clip = clip;
                m.layout_foreground_rgb = written[begin]->foreground_rgb;
                if (!i) {
                    m.graphical_clear_x = left;
                    m.graphical_clear_y = y;
                    m.graphical_clear_width = width;
                    m.graphical_clear_height = end - begin;
                }
                result.push_back(std::move(m));
            }
        }
        begin = end;
    }
    return true;
}
