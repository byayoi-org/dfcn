// The caller has already separated the map, ecological/neighbor writers and
// the civilization layer. Only the chooser's own NativeString submissions
// remain. No neighboring caption, painted glyph or panel skin owns a field.
void Overlay::append_native_embark_controls(uintptr_t view,
        const std::vector<const NativeDrawnTextRow *> &draws,
        std::vector<Match> &matches, int only_y) const {
    if (!view || draws.empty() || !gps_ || gps_->tile_pixel_x <= 0 ||
            gps_->tile_pixel_y <= 0) return;
    const auto member = [&](std::string_view name, auto &value) {
        const auto address = native_history_object_member(view,
            "viewscreen_choose_start_sitest", name, sizeof(value));
        return address && native_history_copy(address, value);
    };
    uint8_t finder = 0, reclaim = 0;
    if (!member("doing_site_finder", finder) || !member("choosing_reclaim", reclaim))
        return;

    // The finder writes both columns with addst(width=0). Its label starts
    // at right-41, the value at right-23 and the first +/- button at right-7
    // (right-9 when the eleven-row list needs its scrollbar).
    const auto finder_anchor = finder ? native_ui_semantic_address(0x104eb8d) : 0;
    NativeBorrowedVector<int32_t> parameters;
    const bool scrollbar = finder_anchor && (!member("find_param_list", parameters) ||
        !parameters.valid() || parameters.size() > 11);
    const auto control_width = [&](const NativeDrawnTextRow &draw) {
        const int source_width = static_cast<int>(draw.source.size());
        if (!finder_anchor || draw.native_caller <= finder_anchor) return source_width;
        // Use the same relocated call-start coordinates as the overview
        // report. Metal filters have a separate pair of writers.
        const auto at = draw.native_caller - finder_anchor + 0x9f0d - 5;
        int columns;
        if (at == 0xada6 || (at >= 0xaf5d && at <= 0xb419)) {
            columns = 18;
        } else if ((at >= 0xadff && at <= 0xae84) || (at >= 0xb4ac && at <= 0xba65)) {
            columns = scrollbar ? 14 : 16;
            // The soil comparison glyph has already advanced the cursor.
            if (at == 0xb961 || at == 0xb9ac || at == 0xb9f7) --columns;
        } else return source_width;
        const int right = draw.draw_clip ? draw.draw_clip->x + draw.draw_clip->w : draw.draw_dimx;
        return std::min(columns, right - draw.x);
    };

    const auto caption = [&](const NativeDrawnTextRow &draw)
            -> std::optional<std::string> {
        const auto &original = draw.complete_source.empty() ? draw.source : draw.complete_source;
        const auto text = trim_view(original);
        if (text.empty()) return std::nullopt;
        if (draw.site_name) return translate_site_display(*draw.site_name, text);
        // The finder reports its final status on the overview as well. These
        // keys translate whole writes; they never establish a form or row.
        if (auto scoped = exact_literal_translation("Embark finder: " + std::string(text)))
            return scoped;
        if (finder) {
            if (text == "N/A") return "不限";
            constexpr std::string_view prefix = "Searching ", separator = " of ";
            if (text.starts_with(prefix) && text.ends_with("...")) {
                const auto counts = text.substr(prefix.size(), text.size() - prefix.size() - 3);
                const auto split = counts.find(separator);
                if (split != std::string_view::npos) {
                    const auto current = counts.substr(0, split);
                    const auto total = counts.substr(split + separator.size());
                    const auto number = [](std::string_view value) {
                        return !value.empty() &&
                            value.find_first_not_of("0123456789") == std::string_view::npos;
                    };
                    if (number(current) && number(total))
                        if (auto label = exact_literal_translation("Embark finder: Searching"))
                            return *label + " " + std::string(current) + "/" +
                                std::string(total) + "……";
                }
            }
            // The soil constraint has a single native CP437 comparison byte.
            const auto first = static_cast<unsigned char>(text.front());
            if (first == 0xf2 || first == 0xf3) {
                const std::string amount(trim_view(text.substr(1)));
                auto quantity = exact_literal_translation(amount);
                if (!quantity && config_.compositional_rules) quantity = translate_compositional(amount);
                if (quantity) return cp437_to_utf8(text.substr(0, 1)) + " " + *quantity;
                return std::nullopt;
            }
        }
        if (reclaim) {
            for (const std::string_view action : {"Reclaim ", "Unretire "}) {
                if (!text.starts_with(action)) continue;
                const auto name = trim_view(text.substr(action.size()));
                const auto label = exact_literal_translation(
                    "Embark site action: " + std::string(trim_view(action)));
                if (!label || name.empty() || name.ends_with("...")) return std::nullopt;
                // Resolve the actual full native spelling, not a site inferred
                // from list order, selection index or an adjacent gloss.
                const auto site = resolve_site_reference_name(name);
                const auto native = site && site->native_name == name
                    ? site_name_full_transliteration(*site) : native_text_to_utf8(name);
                return *label + native;
            }
        }
        // Some control fragments deliberately carry leading/trailing spaces
        // in the catalog (e.g. the suffix after a configurable hotkey).
        if (const auto found = capture_translations_.find(original);
                found != capture_translations_.end()) return found->second;
        if (auto literal = exact_literal_translation(text)) return literal;
        if (reclaim) {
            if (text.ends_with("...")) return std::nullopt;
            if (auto gloss = translate_site_reference(text, true)) return gloss;
        }
        std::vector<std::string> captures;
        for (const int index : candidate_template_rules(text)) {
            const auto &rule = rules_[static_cast<size_t>(index)];
            size_t end = 0;
            if (!match_template(rule, text, 0, &end, &captures) || end != text.size()) continue;
            bool complete = false;
            auto target = translate_template_captures(rule, captures, &complete);
            if (complete && !target.empty()) return target;
        }
        // Complete placement instructions and keybinding templates are in
        // the UI prose catalog rather than the ordinary literal index.
        if (text.find(' ') != std::string_view::npos) {
            std::vector<int> colors(text.size(), draw.foreground_rgb), unused;
            if (auto prose = translate_help_paragraph(text, colors, unused, true)) return prose;
        }
        if (config_.compositional_rules) return translate_compositional(std::string(text));
        return std::nullopt;
    };

    const int tw = gps_->tile_pixel_x, th = gps_->tile_pixel_y;
    const int ox = (gps_->screen_pixel_x - gps_->dimx * tw) / 2;
    const int oy = (gps_->screen_pixel_y - gps_->dimy * th) / 2;
    const auto emit = [&](const NativeDrawnTextRow &draw, std::string target,
            int width, bool history) {
        if (only_y >= 0 && only_y != draw.y) return;
        Match match{draw.x, draw.y, static_cast<int>(draw.source.size()),
            history ? kWorldSiteHistoryRule : kEmbarkFinderFieldRule,
            std::move(target), draw.source};
        match.layout_x = draw.x;
        match.native_embark_top = draw.top_layer;
        match.layout_y = draw.y;
        match.layout_length = width;
        match.layout_clip_right = draw.x + width;
        match.layout_left = true;
        match.layout_fixed_baseline = true;
        match.layout_prepared = true;
        match.layout_foreground_rgb = draw.foreground_rgb;
        match.layout_reflowed_paragraph = history;
        match.language_converted = history && config_.language == "zh-Hant";
        const auto clip = draw.draw_clip.value_or(SDL_Rect{draw.x, draw.y, width, 1});
        match.layout_native_clip = SDL_Rect{ox + clip.x * tw, oy + clip.y * th,
            clip.w * tw, clip.h * th};
        matches.push_back(std::move(match));
    };

    // The retained history formatter submits one NativeString per line.
    // Group only by the event object frozen by that writer. No date prefix,
    // blank line or positional neighbor can turn into an event boundary.
    using Event = NativeEmbarkReclaimHistoryParagraph;
    std::map<const Event *, std::vector<const NativeDrawnTextRow *>> paragraphs;
    const auto history_writer = native_ui_semantic_address(0x1051865);
    for (const auto *draw : draws) {
        if (!draw || draw->source.empty() || draw->editable_text ||
                draw->squad_alias_target || draw->squad_generated_name) continue;
        if (draw->reclaim_history || (history_writer && draw->native_caller == history_writer)) {
            if (!reclaim) continue;
            const auto *owner = draw->reclaim_history.get();
            if (owner && owner->document && owner->document->owner == view)
                paragraphs[owner].push_back(draw);
            continue;
        }
        if (only_y >= 0 && only_y != draw->y) continue;
        auto target = caption(*draw);
        if (!target || target->empty() || target->find_first_of("\r\n") != std::string::npos ||
                target->find("[C:") != std::string::npos ||
                *target == native_text_to_utf8(draw->source)) continue;
        emit(*draw, std::move(*target), control_width(*draw), false);
    }

    int32_t width = 0;
    if (paragraphs.empty() || !member("reclaim_detail_box_last_processing_dimx", width) ||
            width <= 0 || width > gps_->dimx) return;
    for (auto &[owner, rows] : paragraphs) {
        std::sort(rows.begin(), rows.end(), [](const auto *a, const auto *b) {
            return a->sequence < b->sequence;
        });
        std::string source;
        int columns = width;
        for (const auto *draw : rows) {
            if (!source.empty()) source += ' ';
            source += draw->source;
            const int right = draw->draw_clip
                ? draw->draw_clip->x + draw->draw_clip->w : draw->draw_dimx;
            columns = std::min(columns, right - draw->x);
        }
        if (columns <= 0 || normalize_utterance(source) != owner->visible_source) continue;
        auto translated = translate_history_event(*owner->document);
        if (!translated) continue;
        std::string target;
        for (const auto &piece : *translated) target += piece.target;
        std::vector<std::string> lines;
        std::vector<std::vector<int>> colors;
        int pixels = 0;
        if (target.empty() || !measure_paragraph_layout(target, columns, {}, {},
                lines, colors, pixels) || lines.empty() || lines.size() > rows.size()) continue;
        // Even when the translation is shorter, each original NativeString
        // keeps its exact suppression span. Never borrow extra display rows.
        lines.resize(rows.size());
        for (size_t i = 0; i < rows.size(); ++i)
            emit(*rows[i], std::move(lines[i]), columns, true);
    }
}
