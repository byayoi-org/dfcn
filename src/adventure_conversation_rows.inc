// The chooser writes a title, an edit field, wrapped captions, and separate
// scored search terms. Only the live entry supplies their meaning; the same
// screen row can also contain the button's bottom edge.
{
    using Draw = NativeDrawnTextRow;
    struct ChoiceInk {
        const NativeConversationChoiceDraw *entry = nullptr;
        std::vector<const Draw *> captions, words;
        const Draw *label = nullptr;
    };
    std::map<int, ChoiceInk> choices;
    const auto emit = [&](const Draw &draw, std::string ink, std::string target,
                          const NativeConversationChoiceDraw *entry, int line,
                          std::vector<int> colors = {}) {
        if (only_y >= 0 && only_y != draw.y) return;
        int visible_right = gps_->dimx;
        if (draw.draw_clip)
            visible_right = std::min(visible_right, draw.draw_clip->x + draw.draw_clip->w);
        if (occluding_frame && draw.y >= occluding_frame->y &&
                draw.y < occluding_frame->y + occluding_frame->h &&
                draw.x < occluding_frame->x + occluding_frame->w)
            visible_right = std::min(visible_right, occluding_frame->x);
        const int right = std::min(visible_right, entry ? entry->right : draw.x + 58);
        if (right <= draw.x) return;
        const int width = right - draw.x;
        int length = std::min(static_cast<int>(ink.size()), width);
        // The keyword writer fits words to the outer frame, not the button.
        // Its last letter can occupy the button's right edge; the scrollbar
        // is drawn afterwards at right + 1. Mask the overwritten cell without
        // widening the translated line or claiming an intact corner in a gap.
        if (draw.conversation_writer == ConversationWriter::Label && right < visible_right &&
                ink.size() > size_t(width) && ink[width] != ' ')
            ++length;
        Match m{draw.x, draw.y, length, kNativeConversationChoiceRule,
            std::move(target), ink.substr(0, length)};
        m.native_map_text_top = false;
        m.native_adventure_choice_row = true;
        m.layout_prepared = m.layout_reflowed_control = m.layout_fixed_baseline = true;
        m.layout_left = m.layout_ellipsize = true;
        m.layout_foreground_rgb = draw.foreground_rgb;
        m.layout_glyph_foreground_rgb = std::move(colors);
        m.layout_x = draw.x;
        m.layout_y = draw.y;
        m.layout_length = width;
        m.layout_clip_right = right;
        if (entry) {
            // Only the native click skin is three rows tall. Fit two
            // baselines inside it even for a multi-line English caption,
            // keeping the actual ink at its original suppression position.
            const int top = entry->top;
            const int first = std::max({top, entry->first_y, 0});
            const int bottom = std::min({std::max(top + 3, first + 2),
                entry->last_y + 1, entry->keyword_y + 1, int(gps_->dimy)});
            if (bottom <= first) return;
            m.native_picture_caption_box = SDL_Rect{draw.x - 9, top, width + 10, 3};
            m.layout_native_clip = native_setup_layer_pixels(*gps_,
                {draw.x, first, width, bottom - first});
            if (bottom - first == 3) {
                m.layout_y = first + line;
                m.layout_pixel_y = gps_->tile_pixel_y / 2;
            } else {
                m.layout_y = std::min(first + line, bottom - 1);
            }
        }
        result.push_back(std::move(m));
    };
    for (const auto &draw : portrait_draws) {
        const auto writer = draw.conversation_writer;
        if (writer == ConversationWriter::None || writer == ConversationWriter::History ||
                draw.top_layer || !draw.address ||
                draw.draw_grid != gps_->screen || (screen_override && screen_override != draw.draw_grid) ||
                draw.draw_dimx != gps_->dimx || draw.draw_dimy != gps_->dimy ||
                draw.x < 0 || draw.x >= gps_->dimx || draw.y < 0 || draw.y >= gps_->dimy ||
                draw.source.empty() || draw.source.size() > size_t(gps_->dimx - draw.x)) continue;
        native_conversation_menu = true;
        const int end = draw.x + static_cast<int>(draw.source.size());
        const auto overlaps = [&](const Match &m) {
            return m.y == draw.y && m.x < end && draw.x < m.x + m.length;
        };
        std::erase_if(result, overlaps);
        std::erase_if(untranslated_help_rows, overlaps);
        std::fill_n(context[draw.y].begin() + draw.x, draw.source.size(), ' ');
        std::fill_n(screen_rows[draw.y].begin() + draw.x, draw.source.size(), ' ');
        if (writer == ConversationWriter::Query) continue; // editable, never translate
        if (writer == ConversationWriter::Prompt) {
            const auto prompt = normalize_utterance(draw.complete_source.empty()
                ? draw.source : draw.complete_source);
            auto target = exact_literal_translation("Conversation prompt: " + prompt);
            if (!target) target = exact_literal_translation(prompt);
            if (target) emit(draw, draw.source, *target, nullptr, 0);
        } else if (writer == ConversationWriter::Keyword) {
            choices[draw.y].words.push_back(&draw);
        } else if (draw.conversation_choice) {
            auto &record = choices[draw.conversation_choice->keyword_y];
            record.entry = draw.conversation_choice.get();
            if (writer == ConversationWriter::Label) record.label = &draw;
            else record.captions.push_back(&draw);
        }
    }
    for (auto &[keyword_y, record] : choices) {
        const auto *entry = record.entry;
        if (!entry) continue;
        if (only_y >= 0 && (only_y <= entry->top || only_y > keyword_y)) continue;
        auto &lines = record.captions;
        if (!lines.empty()) {
            auto target = translate_conversation_choice(entry->caption);
            if (!target && !entry->caption.starts_with("Summarize the conflict in which ")) {
                std::vector<int> colors(entry->caption.size(), lines.front()->foreground_rgb), unused;
                auto whole = translate_help_paragraph(entry->caption, colors, unused, true);
                if (translation_complete_with_native_nicknames(whole, entry->caption))
                    target = std::move(whole);
            }
            if (target && !target->empty()) {
                for (const auto *draw : lines) {
                    // The remainder of a wrapped caption contributes its
                    // source mask and border repair, not another translation.
                    emit(*draw, draw->source, draw == lines.front() ? *target : "", entry, 0);
                }
            }
        }
        if (!record.label) continue;
        const auto &label = *record.label;
        std::string ink = label.source;
        for (const auto *word : record.words) {
            const int offset = word->x - label.x;
            if (offset < static_cast<int>(ink.size())) continue;
            ink.resize(offset, ' ');
            ink.append(word->source);
        }
        const auto prefix = exact_literal_translation("Conversation keyword label").value_or("关键词：");
        const auto terms = translate_conversation_keywords(entry->keywords, entry->caption);
        const auto text = prefix + (terms ? *terms : native_text_to_utf8(entry->keywords));
        std::vector<uint32_t> title_glyphs, glyphs;
        decode_utf8(prefix, title_glyphs);
        decode_utf8(text, glyphs);
        std::vector<int> colors(glyphs.size(), record.words.empty()
            ? label.foreground_rgb : record.words.front()->foreground_rgb);
        std::fill_n(colors.begin(), std::min(colors.size(), title_glyphs.size()), label.foreground_rgb);
        emit(label, std::move(ink), text, entry, 1, std::move(colors));
    }
}
