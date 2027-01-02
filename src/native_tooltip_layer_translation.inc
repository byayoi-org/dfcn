void Overlay::render_native_tooltip_layer(SDL_Renderer *renderer) {
    TranslationStateScope translation;
    auto &layer = g_native_tooltip_layer;
    if (!renderer || !layer.ready || layer.renderer != renderer) return;
    if (!config_.enabled || !face_ || rules_.empty()) {
        native_ui_paint_grid(layer, renderer, {});
        return;
    }
    struct ViewScope {
        Overlay &overlay;
        graphicst *graphics;
        std::vector<Match> matches;
        std::optional<NativeToolbarTooltip> tooltip;
        std::optional<NativeTooltipWidgetFrame> widget;
        GraphicalClearReadback *readback;
        std::vector<NativeBorderRepair> repairs;
        decltype(Overlay::graphical_rects_) graphical_rects;
        decltype(Overlay::native_border_glyphs_) border_glyphs;
        decltype(Overlay::cell_composite_state_) composite;
        decltype(Overlay::cell_composite_epoch_) composite_epochs;
        decltype(Overlay::observed_glyph_chars_) glyphs;
        decltype(Overlay::observed_glyph_epoch_) glyph_epochs;
        decltype(Overlay::suppressed_glyphs_) suppressed;
        ViewScope(Overlay &value, graphicst *foreground)
            : overlay(value), graphics(value.gps_), matches(std::move(value.prepared_matches_)),
              tooltip(std::move(g_native_toolbar_tooltip)),
              widget(std::move(g_native_tooltip_widget_frame)),
              readback(value.graphical_clear_readback_),
              repairs(std::move(value.native_border_repairs_)),
              graphical_rects(std::move(value.graphical_rects_)),
              border_glyphs(std::move(value.native_border_glyphs_)),
              composite(std::move(value.cell_composite_state_)),
              composite_epochs(std::move(value.cell_composite_epoch_)),
              glyphs(std::move(value.observed_glyph_chars_)),
              glyph_epochs(std::move(value.observed_glyph_epoch_)),
              suppressed(std::move(value.suppressed_glyphs_)) {
            overlay.gps_ = foreground;
            overlay.graphical_clear_readback_ = nullptr;
        }
        ~ViewScope() {
            overlay.gps_ = graphics;
            overlay.prepared_matches_ = std::move(matches);
            g_native_toolbar_tooltip = std::move(tooltip);
            g_native_tooltip_widget_frame = std::move(widget);
            overlay.graphical_clear_readback_ = readback;
            overlay.native_border_repairs_ = std::move(repairs);
            overlay.graphical_rects_ = std::move(graphical_rects);
            overlay.native_border_glyphs_ = std::move(border_glyphs);
            overlay.cell_composite_state_ = std::move(composite);
            overlay.cell_composite_epoch_ = std::move(composite_epochs);
            overlay.observed_glyph_chars_ = std::move(glyphs);
            overlay.observed_glyph_epoch_ = std::move(glyph_epochs);
            overlay.suppressed_glyphs_ = std::move(suppressed);
        }
    } view(*this, layer.foreground.graphics());
    NativeInfoCapturedTextScope captions(g_native_tooltip_text);
    NativeUiReadScope component(gps_, nullptr);

    struct TooltipText {
        size_t frame = 0;
        std::optional<NativeToolbarTooltip> card;
        std::vector<Match> matches;
    };
    std::vector<TooltipText> text;
    std::vector<Match> source_matches;
    for (size_t index = 0; index < g_native_tooltip_frames.size(); ++index) {
        const auto &frame = g_native_tooltip_frames[index];
        const auto &box = frame.bounds;
        if (!native_tooltip_valid_bounds(*gps_, box) ||
                frame.rows.size() != static_cast<size_t>(box.h)) continue;
        auto visible = frame;
        visible.rows = frame.glyph_rows;
        if (visible.rows.size() != static_cast<size_t>(box.h)) continue;
        bool visible_text = false;
        for (size_t y = 0; y < visible.rows.size(); ++y) {
            auto &row = visible.rows[y];
            if (row.size() != static_cast<size_t>(box.w)) { row.assign(box.w, ' '); continue; }
            for (size_t x = 0; x < row.size(); ++x) {
                if (row[x] == ' ') continue;
                const int column = box.x + static_cast<int>(x);
                const int line = box.y + static_cast<int>(y);
                bool covered = std::any_of(frame.occlusions.begin(), frame.occlusions.end(),
                    [&](const SDL_Rect &clip) {
                        return column >= clip.x && column < clip.x + clip.w &&
                            line >= clip.y && line < clip.y + clip.h;
                    });
                for (size_t higher = index + 1; !covered && higher < layer.frames.size(); ++higher) {
                    const auto &front = layer.frames[higher];
                    if (column >= front.x && column < front.x + front.w &&
                            line >= front.y && line < front.y + front.h) { covered = true; break; }
                }
                const auto ch = static_cast<unsigned char>(row[x]);
                if (covered || !native_tooltip_source_cell(*gps_, column, line, ch))
                    row[x] = ' ';
                else visible_text = true;
            }
        }
        if (!visible_text) continue;
        const auto mask_source = [&](const Match &match) {
            Match mask = match;
            mask.native_source = std::string(native_match_source(match));
            for (size_t offset = 0; offset < mask.native_source->size(); ++offset) {
                const int x = match.x + static_cast<int>(offset) - box.x;
                const int y = match.y - box.y;
                if (x < 0 || x >= box.w || y < 0 || y >= box.h)
                    (*mask.native_source)[offset] = ' ';
                else
                    (*mask.native_source)[offset] =
                        visible.rows[static_cast<size_t>(y)][static_cast<size_t>(x)];
            }
            source_matches.push_back(std::move(mask));
        };
        if (frame.adventure_background) {
            // The retained native document and its private writer own this
            // card. No border discovery, page glyph proof or generic tooltip
            // catalogue participates in translating the background selector.
            prepared_matches_.clear();
            g_native_toolbar_tooltip.reset();
            g_native_tooltip_widget_frame = frame;
            std::string target;
            const auto translate_document = [&](const auto &cache, auto &&translate) {
                if (!cache || cache->paragraphs.empty()) return false;
                for (size_t paragraph = 0; paragraph < cache->paragraphs.size(); ++paragraph) {
                    const auto translated = translate(paragraph);
                    if (!translated) return false;
                    if (!target.empty()) target += "\n\n";
                    target += *translated;
                }
                return !target.empty();
            };
            bool translated = frame.adventure_belief
                ? translate_document(frame.adventure_belief, [&](size_t paragraph) {
                    return translate_adventure_belief_source(paragraph, *frame.adventure_belief);
                })
                : translate_document(frame.adventure_home, [&](size_t paragraph) {
                    return translate_adventure_home_source(
                        frame.adventure_home->paragraphs[paragraph], *frame.adventure_home);
                });
            // A hover change can invalidate the live site/controller pair
            // after the private writer has already submitted the paragraph.
            // Keep only a complete Home production from this frame; never
            // re-read the parent grid or borrow a different hover's fields.
            if (!translated && !frame.adventure_belief && box.w >= 4 && box.h >= 3 &&
                    frame.rows.size() == static_cast<size_t>(box.h)) {
                std::string submitted;
                for (int i = 1; i + 1 < box.h; ++i) {
                    const auto &line = frame.rows[static_cast<size_t>(i)];
                    if (line.size() != static_cast<size_t>(box.w)) { submitted.clear(); break; }
                    if (!submitted.empty()) submitted += ' ';
                    submitted += trim_view(std::string_view(line).substr(2, box.w - 3));
                }
                const auto kind = submitted.find(" is a ");
                const auto stop = submitted.find(". ");
                if (kind != std::string::npos && stop != std::string::npos && stop > kind + 6 &&
                        submitted.ends_with('.') && world_site_type_shape(
                            std::string_view(submitted).substr(kind + 6, stop - kind - 6))) {
                    if (auto paragraph = translate_adventure_background_source(submitted)) {
                        target = std::move(*paragraph);
                        translated = true;
                    }
                }
            }
            if (!translated || box.w < 4 || box.h < 3) continue;
            NativeToolbarTooltip card;
            card.left = box.x;
            card.top = box.y;
            card.right = card.text_right = box.x + box.w - 1;
            card.bottom = box.y + box.h - 1;
            card.text_x = card.body_x = box.x + 2;
            card.text_y = box.y + 1;
            card.native_frame = card.whole_frame = card.widget_frame = true;
            card.occlusions = frame.occlusions;
            bool owner = true;
            for (int y = card.text_y; y < card.bottom; ++y) {
                const auto &submitted = frame.rows[static_cast<size_t>(y - box.y)];
                if (submitted.size() != static_cast<size_t>(box.w)) continue;
                const auto source = trim_view(std::string_view(submitted).substr(2, box.w - 3));
                card.rows.emplace_back(source);
                if (!card.source.empty()) card.source += '\n';
                card.source += source;
                if (source.empty()) continue;
                const int x = box.x + static_cast<int>(source.data() - submitted.data());
                Match match{x, y, static_cast<int>(source.size()),
                    kToolbarTooltipBodyRule, owner ? target : std::string{}, std::string(source)};
                owner = false;
                for (size_t offset = 0; offset < source.size(); ++offset)
                    if (const auto *cell = native_tooltip_source_cell(*gps_,
                            x + static_cast<int>(offset), y,
                            static_cast<unsigned char>(source[offset]))) {
                        match.layout_foreground_rgb = (cell[1] << 16) | (cell[2] << 8) | cell[3];
                        break;
                    }
                match.layout_left = true;
                prepared_matches_.push_back(std::move(match));
            }
            if (prepared_matches_.empty()) continue;
            g_native_toolbar_tooltip = std::move(card);
            layout_toolbar_tooltip(renderer);
            for (auto &match : prepared_matches_) {
                match.graphical_clear_width = match.graphical_clear_height = 0;
                match.graphical_auto_foreground = false;
                mask_source(match);
            }
            text.push_back({index, std::move(g_native_toolbar_tooltip),
                std::move(prepared_matches_)});
            continue;
        }
        // Translation uses the complete producer-owned document. Visibility
        // selects source glyphs to mask, never the bytes used for lookup.
        const auto submitted_draw = [&](const NativeDrawnTextRow &draw, bool top_layer) {
            if (draw.source.empty() || draw.draw_grid !=
                    (top_layer ? gps_->screen_top : gps_->screen) ||
                    draw.draw_dimx != gps_->dimx || draw.draw_dimy != gps_->dimy ||
                    draw.x < box.x || draw.x >= box.x + box.w ||
                    draw.y < box.y || draw.y >= box.y + box.h ||
                    draw.source.size() > static_cast<size_t>(box.x + box.w - draw.x)) return false;
            return frame.rows[static_cast<size_t>(draw.y - box.y)].compare(
                static_cast<size_t>(draw.x - box.x), draw.source.size(), draw.source) == 0;
        };
        bool authored = false;
        for (bool top_layer : {false, true})
            for (const auto &draw : captured_native_drawn_text_view(top_layer))
                if (draw.squad_alias_target && submitted_draw(draw, top_layer)) authored = true;
        prepared_matches_.clear();
        // A proven authored field cannot become catalogue prose. Its actual
        // visible bytes retain their original spelling and UTF-8 display.
        append_toolbar_tooltip_matches(frame, prepared_matches_, authored);
        layout_toolbar_tooltip(renderer);
        for (bool top_layer : {false, true})
            for (const auto &draw : captured_native_drawn_text_view(top_layer)) {
                if ((!draw.squad_alias_target &&
                        (!draw.unit_identity_target || draw.unit_identity_ready)) ||
                        draw.editable_text || !submitted_draw(draw, top_layer)) continue;
                const auto *screen = top_layer ? gps_->screen_top : gps_->screen;
                if (!screen) continue;
                const auto &visible_row = visible.rows[static_cast<size_t>(draw.y - box.y)];
                bool visible_identity = false;
                for (size_t offset = 0; offset < draw.source.size(); ++offset)
                    if (draw.source[offset] != ' ' &&
                            visible_row[static_cast<size_t>(draw.x - box.x) + offset] == draw.source[offset] &&
                            native_tooltip_glyph_at(*gps_, draw.x + static_cast<int>(offset), draw.y,
                                static_cast<unsigned char>(draw.source[offset]), top_layer)) {
                        visible_identity = true;
                        break;
                    }
                if (!visible_identity) continue;
                const int right = draw.x + static_cast<int>(draw.source.size());
                std::erase_if(prepared_matches_, [&](const Match &match) {
                    return match.y == draw.y && match.x < right &&
                        draw.x < match.x + match.length;
                });
                // A formatter-owned tooltip identity waits without submitting
                // its native glyphs. Unknown tooltip text is unaffected.
                Match identity{draw.x, draw.y, static_cast<int>(draw.source.size()),
                    draw.squad_alias_target ? kFortressSquadRowRule : kCreatureNameRule,
                    draw.squad_alias_target ? *draw.squad_alias_target : std::string{}, draw.source};
                if (draw.squad_alias_target) {
                    identity.layout_left = true;
                    identity.layout_x = draw.x;
                    identity.layout_y = draw.y;
                    identity.layout_length = identity.length;
                    identity.layout_clip_right = draw.x + identity.length;
                    identity.layout_prepared = true;
                    auto result = TranslationResult::translated(draw.source,
                        *draw.squad_alias_target, "squad.alias");
                    result.status = TranslationStatus::PreservedAuthored;
                    result.fragments.front().status = result.status;
                    identity.translation_result = std::make_shared<TranslationResult>(std::move(result));
                }
                prepared_matches_.push_back(std::move(identity));
            }
        for (auto &match : prepared_matches_) {
            match.graphical_clear_width = match.graphical_clear_height = 0;
            match.graphical_auto_foreground = false;
            mask_source(match);
        }
        text.push_back({index, std::move(g_native_toolbar_tooltip),
            std::move(prepared_matches_)});
    }

    // All source masking happens inside the private arrays before any native
    // background, border or anchored artwork is painted. No readback is needed.
    g_native_toolbar_tooltip.reset();
    prepared_matches_ = std::move(source_matches);
    native_ui_paint_grid(layer, renderer, prepared_matches_);
    for (auto &document : text) {
        g_native_toolbar_tooltip = std::move(document.card);
        g_native_tooltip_widget_frame = g_native_tooltip_frames[document.frame];
        auto higher_frames = g_native_tooltip_frames[document.frame].occlusions;
        for (size_t index = document.frame + 1; index < layer.frames.size(); ++index)
            higher_frames.push_back(layer.frames[index]);
        const auto occluders = std::make_shared<const std::vector<SDL_Rect>>(
            std::move(higher_frames));
        for (const auto &match : document.matches) {
            if (match.target.empty() || match.native_help_source_only ||
                    match.native_split_duplicate) continue;
            if (occluders->empty()) draw_match(renderer, match);
            else {
                Match clipped = match;
                clipped.native_help_background_frames = occluders;
                draw_help_clipped_match(renderer, clipped, *occluders, nullptr, nullptr);
            }
        }
    }
}
