// Live adventure, compact-log and fortress alerts own their drawn rows before
// item, hover, name or generic UI recognizers edit screen_rows. Native parents and exact
// draw addresses establish identity; inferred panel artwork only improves
// the layout bounds and must not decide whether the report is translated.
    {
        const bool notification = gps_ == g_native_notification_layer.foreground.graphics();
        const bool notification_background = g_native_notification_layer.ready &&
            native_map_background_view(gps_);
        auto paragraphs = notification ? g_native_notification_paragraphs
            : native_adventure_announcement_paragraphs();
        // The completed private layer owns alert rows even when a live
        // parent changed before source capture. The map HUD cannot borrow
        // those parents or retry their global history discovery.
        if (!notification && !notification_background) {
            auto alert_paragraphs = native_fortress_alert_paragraphs();
            paragraphs.insert(paragraphs.end(),
                std::make_move_iterator(alert_paragraphs.begin()),
                std::make_move_iterator(alert_paragraphs.end()));
        }
        const bool popup_controls = !notification && !notification_background &&
            native_gameplay_map_screen();
        auto draws = paragraphs.empty() && !popup_controls ? std::vector<NativeDrawnTextRow>{}
            : captured_native_drawn_text_rows();
        if (!paragraphs.empty() || popup_controls) {
            auto top_draws = captured_native_drawn_text_rows(true);
            draws.insert(draws.end(), std::make_move_iterator(top_draws.begin()),
                std::make_move_iterator(top_draws.end()));
        }
        std::unordered_multimap<uintptr_t, const NativeDrawnTextRow *> by_address;
        for (const auto &draw : draws)
            if (draw.address) by_address.emplace(draw.address, &draw);
        // The native renderer emits these two complete control captions at
        // its own addst sites, independently of every report's grammar and
        // of whether that report translated. More and Okay own their button
        // before generic map/caption classification. The live caller,
        // layer and bytes prove this is the popup's
        // control; its spelling alone does not claim a map label.
        const uintptr_t popup_base = native_history_profile_base();
#ifdef _WIN32
        const uintptr_t more_caller = native_reference_address(popup_base, 0x8029ab);
        const uintptr_t okay_caller = native_reference_address(popup_base, 0x802a24);
#else
        const uintptr_t more_caller = native_reference_address(popup_base, 0xdb3c4b);
        const uintptr_t okay_caller = native_reference_address(popup_base, 0xdb30c3);
#endif
        for (const auto &draw : draws) {
            const bool more = more_caller && draw.native_caller == more_caller;
            const bool okay = okay_caller && draw.native_caller == okay_caller;
            if ((!more && !okay) || draw.source != (more ? "More" : "Okay") ||
                    draw.draw_dimx != gps_->dimx || draw.draw_dimy != gps_->dimy ||
                    draw.x < 0 || draw.y < 0 || draw.y >= gps_->dimy ||
                    draw.x + 4 > gps_->dimx || (only_y >= 0 && draw.y != only_y) ||
                    screen_rows[draw.y].compare(draw.x, 4, draw.source) != 0) continue;
            bool current = true;
            for (int column = draw.x; column < draw.x + 4; ++column) {
                bool top = false;
                cell_at(column, draw.y, &top);
                const auto origin = native_text_grid_origin(*gps_,
                    static_cast<size_t>(column) * gps_->dimy + draw.y, top);
                if (draw.draw_grid != origin.grid || draw.top_layer != origin.top_layer ||
                        (screen_override && screen_override !=
                            (top ? gps_->screen_top : gps_->screen))) {
                    current = false;
                    break;
                }
            }
            if (!current) continue;
            const auto target = exact_literal_translation(draw.source);
            if (!target || target->empty()) continue;
            Match match{draw.x, draw.y, 4, kUiMessageRule, *target, draw.source};
            match.layout_x = draw.x;
            match.layout_length = 4;
            match.layout_left = false;
            match.layout_clip_right = draw.x + 4;
            result.push_back(std::move(match));
            std::fill_n(screen_rows[draw.y].begin() + draw.x, 4, ' ');
        }
        const NativePanelBorders borders(*gps_);
        const auto settings = native_ui_settings();
        const auto report_panel = [&](const NativeDrawnTextRow &draw)
                -> std::optional<SDL_Rect> {
            // Classic report frames are CP437 artwork. Use the complete
            // four-sided ASCII reader already used by character panels;
            // generic texture/text boundary inference can reject this frame
            // beside its two-column shaded scrollbar.
            if (settings && settings->classic) {
                if (const auto frame = find_ascii_panel_frame(draw.x, draw.x + 1,
                        draw.y, gps_->dimx, gps_->dimy,
                        [&](int x, int y) {
                            bool top = false;
                            const auto *cell = cell_at(x, y, &top);
                            return cell ? cell[0] : 0;
                        }))
                    return SDL_Rect{frame->left + 1, frame->top + 1,
                        frame->right - frame->left - 1,
                        frame->bottom - frame->top - 1};
            }
            return native_panel_interior(borders, *gps_,
                SDL_Rect{draw.x, draw.y, 1, 1});
        };
        for (const auto &paragraph : paragraphs) {
            std::vector<Match> spans;
            std::optional<SDL_Rect> paragraph_panel;
            size_t first_line = 0, last_line = 0;
            bool intact = true;
            for (size_t line = 0; line < paragraph.rows.size(); ++line) {
                const auto &row = paragraph.rows[line];
                const auto [first, last] = by_address.equal_range(row.address);
                for (auto at = first; at != last; ++at) {
                    const auto &draw = *at->second;
                    if (draw.source != row.source || row.source.empty() ||
                        draw.y < 0 || draw.y >= gps_->dimy || draw.x < 0 ||
                        draw.x >= gps_->dimx)
                        continue;
                    if (paragraph.conversation_y && (draw.y < 7 ||
                            draw.y != *paragraph.conversation_y + static_cast<int>(line)))
                        continue;
                    // The native 95-column wrap does not subtract the speech
                    // inset. Its right tail can lie behind the scrollbar or
                    // frame. Establish that frame from the draw origin, then
                    // match only its exposed prefix, retaining parent::text
                    // as the complete translation unit.
                    const auto panel = paragraph.fortress_alert || paragraph.conversation_y
                        ? std::optional<SDL_Rect>{} : report_panel(draw);
                    const int clip_right = paragraph.width > 0
                        ? std::min(gps_->dimx, draw.x + paragraph.width)
                        : panel ? panel->x + panel->w - 2 : gps_->dimx;
                    if (clip_right <= draw.x) continue;
                    size_t exposed = std::min(row.source.size(),
                        static_cast<size_t>(clip_right - draw.x));
                    // Native wrapping retains the space after the last word.
                    // That padding can be overwritten by the scrollbar even
                    // though EVERY visible letter still matches this draw.
                    // Padding owns no ink: do not reject the first line of a
                    // complete report because its final space is now a widget.
                    while (exposed && row.source[exposed - 1] == ' ') --exposed;
                    if (!exposed) continue;
                    // Current native history writes are already bound by the
                    // exact wrapped string, owner and row. Earlier field
                    // consumers may have blanked a word in the work buffer.
                    bool owned_history = false;
#ifdef _WIN32
                    owned_history = paragraph.conversation_y &&
                        draw.conversation_writer == ConversationWriter::History &&
                        draw.draw_grid == gps_->screen && draw.draw_dimx == gps_->dimx &&
                        draw.draw_dimy == gps_->dimy;
#endif
                    if (!owned_history && screen_rows[draw.y].compare(draw.x, exposed,
                            row.source, 0, exposed) != 0) continue;
                    bool visible = true;
                    if (owned_history && screen_override && screen_override != draw.draw_grid) continue;
                    for (size_t i = 0; !owned_history && i < exposed; ++i) {
                        if (row.source[i] == ' ') continue;
                        bool top = false;
                        cell_at(draw.x + static_cast<int>(i), draw.y, &top);
                        if (screen_override && screen_override !=
                                (top ? gps_->screen_top : gps_->screen)) visible = false;
                    }
                    if (!visible) continue;
                    if (panel) paragraph_panel = panel;
                    if (spans.empty()) first_line = line;
                    else if (line != last_line + 1 || draw.y != spans.back().y + 1) {
                        intact = false;
                        break;
                    }
                    spans.push_back({draw.x, draw.y, static_cast<int>(exposed),
                        kUiMessageRule, {}, row.source.substr(0, exposed)});
                    last_line = line;
                    break;
                }
                if (!intact) break;
            }
            if (!intact || spans.empty()) continue;
            const auto &first = spans.front();
            int left = first.x, right = first.x + first.length;
            for (const auto &span : spans) {
                left = std::min(left, span.x);
                right = std::max(right, span.x + span.length);
            }
            if (paragraph.conversation_y) {
                // PE 868855 draws @: / 1: separately and advances two cells
                // only on speaker changes. Wrapped lines can start further
                // left; erase their ink but never paint over that first tag.
                if (!paragraph.centered) left = first.x;
            } else if (paragraph.width > 0) {
                left = first.x;
                right = std::min(gps_->dimx, left + paragraph.width);
            } else if (const auto &panel = paragraph_panel) {
                left = paragraph.centered ? panel->x + 1 : first.x;
                right = panel->x + panel->w - 2;
            }
            bool top = false;
            const auto *cell = cell_at(first.x, first.y, &top);
            const int foreground = cell ? (cell[1] << 16) | (cell[2] << 8) | cell[3] : 0xffffff;
            const auto source = native_announcement_display_source(paragraph.source);
            std::vector<int> colors;
            std::optional<std::string> target;
            constexpr std::array<std::string_view, 3> empty_summaries = {
                "is fighting!", "is sparring.", "is hunting."};
            const bool valid_category = paragraph.category >= 0 && paragraph.category < 3;
            const bool empty_summary = paragraph.fortress_alert && paragraph.unit &&
                paragraph.name_source.empty() &&
                (valid_category ? source == empty_summaries[paragraph.category] : source == "is");
            if (paragraph.fortress_alert && (!paragraph.name_source.empty() || empty_summary)) {
                // The popup's parallel unit/category fields select the
                // complete summary. Keep its identity on the native typed
                // formatter, then fill the existing finite status rule.
                std::optional<std::string> identity;
                if (empty_summary) identity = std::string{};
                else if (paragraph.unit)
                    identity = translate_native_unit_identity_reference(
                        paragraph.unit, 0, paragraph.name_source, true);
                else if (paragraph.name_source == "Somebody")
                    identity = exact_literal_translation("Somebody");
                constexpr std::array<std::string_view, 3> summaries = {
                    "{n} is fighting!", "{n} is sparring.", "{n} is hunting."};
                if (identity && paragraph.category >= 0 && paragraph.category < 3) {
                    const auto found = ui_message_template_sources_.find(summaries[paragraph.category]);
                    if (found != ui_message_template_sources_.end()) {
                        const auto &rule = rules_[static_cast<size_t>(found->second)];
                        const std::vector<std::optional<std::string>> resolved{identity};
                        target = fill_template(rule, {paragraph.name_source}, nullptr,
                            nullptr, &resolved);
                    }
                }
                // 40e48d..40e50e has a real default branch: the unit
                // caption is followed by " is " with no status appended.
                // Chinese has no corresponding empty copula; retain the
                // proven identity without inventing a fourth activity.
                if (identity && (paragraph.category < 0 || paragraph.category >= 3))
                    target = identity;
                if (target)
                    for (unsigned char ch : *target)
                        if ((ch & 0xc0) != 0x80) colors.push_back(foreground);
            } else {
                if (notification && paragraph.parent) {
                    // The producer owns this report and prepares its complete
                    // translation before publishing the visible notification.
                    // SDL never retries its grammar under the display lock.
                    auto translated = native_notification_retained_translation(paragraph, foreground);
                    if (!translated) translated = native_announcement_log_translation_request(
                        paragraph.report_document, foreground, true);
                    if (translated && !translated->needs_owned_dependency) {
                        target = translated->target;
                        colors = translated->colors;
                    }
                } else if (paragraph.report_document || paragraph.parent) {
                    // Popup/report panels retain the same native producer
                    // and typed fields as notifications. Do not discard the
                    // COMBAT_* type before selecting its grammar.
                    // Freeze only this proven visible parent. Discovery is
                    // also used by map ownership and must not prepare every
                    // offscreen report merely to identify its original rows.
                    const auto document = paragraph.report_document
                        ? paragraph.report_document : native_adventure_popup_report(paragraph.parent);
                    if (document && document->report.source == paragraph.source)
                        target = translate_native_announcement_log_record(
                            *document, source, foreground, colors);
                } else {
                    target = translate_complete_announcement(source,
                        std::vector<int>(source.size(), foreground), colors);
                }
                if (target && paragraph.repeats > 0) {
                    const int32_t count = static_cast<int32_t>(
                        static_cast<uint32_t>(paragraph.repeats) + uint32_t{1});
                    const std::string suffix = " ×" +
                        std::to_string(count);
                    *target += suffix;
                    for (unsigned char ch : suffix)
                        if ((ch & 0xc0) != 0x80) colors.push_back(foreground);
                }
            }
            if (empty_summary && target && target->empty()) {
                // A proven empty native caption plus the invalid-category
                // copula has no translated ink. Erase only this owner's
                // existing source spans; it adds no activity or layout rows.
                for (auto &span : spans) {
                    std::fill_n(screen_rows[span.y].begin() + span.x, span.length, ' ');
                    span.target.clear();
                    span.graphical_clear_x = span.x;
                    span.graphical_clear_y = span.y;
                    span.graphical_clear_width = span.length;
                    span.graphical_clear_height = 1;
                    result.push_back(std::move(span));
                }
                continue;
            }
            std::optional<NativeParagraphViewport> viewport;
            if (first_line || last_line + 1 != paragraph.rows.size())
                viewport = NativeParagraphViewport{static_cast<int>(first_line),
                    static_cast<int>(paragraph.rows.size())};
            const size_t first_match = result.size();
            if (target && append_bounded_paragraph(spans, *target, screen_rows,
                    result, only_y, right, right, colors, false, left, viewport, {},
                    static_cast<int>(paragraph.rows.size()))) {
                if (paragraph.centered)
                    for (size_t at = first_match; at < result.size(); ++at)
                        result[at].layout_left = false;
                continue;
            }
            // Unknown complete records still own their original ink. Later
            // noun/name heuristics must not turn them into mixed fragments.
            spans.front().native_help_review_source = source;
            for (auto &span : spans) {
                span.native_help_source_only = true;
                std::fill_n(screen_rows[span.y].begin() + span.x, span.length, ' ');
                untranslated_help_rows.push_back(std::move(span));
            }
        }
    }
