// The creator uses a plain curses_text_boxst, not the rich-text Health
// widget. Its addst loop submits only the beginning of long descriptions.
// Bind the visible writes to this sheet before reading any off-screen prose.
void Overlay::append_native_adventure_appearance(uintptr_t owner,
        const std::vector<const NativeDrawnTextRow *> &draws,
        std::vector<Match> &out, int only_y) const {
    const auto field = [&](std::string_view member, size_t size) {
        return native_history_object_member(owner, "setup_character_info", member, size);
    };
    NativeBorrowedVector<uintptr_t> text;
    if (!native_history_read_vector(field("appearance_text.text", sizeof(text)), text) ||
            !text.valid(4096) || !text.size() || draws.empty()) return;
    std::vector<uintptr_t> addresses(text.size());
    if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(text.begin),
            addresses.data(), addresses.size() * sizeof(uintptr_t))) return;

    // The frame spans center +/- 40. Text starts two cells inside the
    // left edge. The renderer compares y to the lower edge AFTER addst.
    constexpr int top = 17;
    const auto &first = *draws.front();
    const int left = first.x;
    const int width = std::min(77, gps_->dimx - left);
    int32_t grid_height = 0;
    if (!native_history_copy(native_reference_address(native_history_profile_base(), 0x23cd788),
            grid_height) || grid_height <= 0 || grid_height > 1000) grid_height = gps_->dimy;
    const int bottom = std::min({grid_height - 18, top + static_cast<int>(text.size()),
        static_cast<int>(gps_->dimy)});
    if (width <= 0 || bottom <= top) return;
    const int height = bottom - top;
    std::vector<const NativeDrawnTextRow *> visible(height + 1);
    for (const auto *draw : draws) {
        const int i = draw->y - top;
        if (i < 0 || i > height || static_cast<size_t>(i) >= addresses.size() ||
                draw->address != addresses[i] || draw->draw_epoch != first.draw_epoch ||
                draw->x != left || draw->source.size() > 78) return;
        visible[i] = draw;
    }

    auto raw = std::make_shared<NativeHealthRaw>();
    NativeBorrowedVector<uintptr_t> creatures;
    int16_t race = -1;
    if (native_history_copy(field("race", sizeof(race)), race) && race >= 0 &&
            native_history_copy(field("caste", sizeof(raw->caste)), raw->caste) &&
            native_history_read_vector(native_history_global(0x24eca68), creatures)) {
        raw->race = race;
        raw->description = native_adventure_caste_description(
            native_history_vector_at(creatures, race), raw->caste);
    }

    // Blank entries delimit paragraphs. Compare the opening native line
    // without wrap/justification spaces, then take the complete DESCRIPTION
    // from this caste. The rest of the RAW need not fit in the visible rows.
    std::string source;
    bool paragraph = false;
    for (size_t i = 0; i < addresses.size(); ++i) {
        std::string line;
        if (!native_history_copy_string(addresses[i], line) || line.size() > 4096 ||
                source.size() + line.size() > 262144) return;
        if (i < visible.size() && visible[i] && !line.starts_with(visible[i]->source)) return;
        const auto part = normalize_utterance(line);
        if (part.empty()) {
            paragraph = true;
            continue;
        }
        if ((paragraph || source.empty()) && !raw->description.empty() &&
                catalog_literal_end(raw->description, 0, part, false)) {
            if (!source.empty()) source += "[B]";
            source += raw->description;
            break;
        }
        if (paragraph && !source.empty()) source += "[B]";
        else if (!source.empty() && !source.ends_with('-')) source += ' ';
        paragraph = false;
        source += part;
    }
    if (source.empty()) return;
    const auto &layout = prepare_native_adventure_description(source, width, raw);
    if (layout.lines.empty() || layout.line_height_pixels <= 0) return;

    // Section labels carry the meaning. Reclaim decorative rows before
    // clipping any prose, without shrinking the UI font or moving the frame.
    const bool compact = layout.lines.size() > static_cast<size_t>(height);
    const SDL_Rect clip = native_setup_layer_pixels(*gps_, {left, top, width, height});
    size_t line = 0;
    for (int i = 0; i <= height; ++i) {
        const auto *draw = visible[i];
        while (compact && line < layout.lines.size() &&
                (layout.lines[line].empty() || layout.divider_lines.contains(line))) ++line;
        const bool display = i < height && line < layout.lines.size();
        const size_t index = line;
        if (display) ++line;
        const int y = top + i;
        if ((!display && !draw) || (only_y >= 0 && only_y != y)) continue;
        Match m{left, y, draw ? static_cast<int>(draw->source.size()) : 0,
            kNativeAdventureAppearanceRule, display ? layout.lines[index] : std::string{},
            draw ? draw->source : std::string{}};
        m.native_map_text_top = false;
        m.translation_result = layout.translation_result;
        m.language_converted = config_.language == "zh-Hant";
        m.layout_x = left;
        m.layout_y = y;
        m.layout_length = width;
        m.layout_left = m.layout_prepared = m.layout_fixed_baseline = true;
        m.layout_reflowed_paragraph = true;
        m.layout_line_height_pixels = layout.line_height_pixels;
        m.layout_clip_right = left + width;
        m.layout_native_clip = clip;
        m.layout_horizontal_rule = display && layout.divider_lines.contains(index);
        m.layout_foreground_rgb = first.foreground_rgb;
        if (i == height) {
            // Suppression only. The intact first inset tile supplies the
            // lower border glyph; this row never gets a translated baseline.
            m.native_picture_caption_box = SDL_Rect{left - 2, top - 1, 81, height + 2};
            m.layout_native_clip = native_setup_layer_pixels(*gps_, {left, y, m.length, 1});
        }
        out.push_back(std::move(m));
    }
}
