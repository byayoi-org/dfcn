// This private layer receives only choose-start's civilization producer.
// The call site determines the field. Checkbox geometry limits the mask but
// cannot turn a title, an office, or a person into a different kind of name.
std::vector<Match> Overlay::find_native_embark_civilization_matches(int only_y,
        const unsigned char *screen_override) const {
    std::vector<Match> result;
    if (!gps_ || !native_embark_civilization_foreground_view(gps_)) return result;
    const auto &panel = g_native_embark_civilization_panel;
    const int right = panel.x + panel.w - 1, bottom = panel.y + panel.h - 1;
    if (panel.w <= 2 || panel.h <= 2) return result;
    const auto anchor = native_ui_semantic_address(0x105275e);
    if (!anchor) return result;
    std::array<std::vector<NativeDrawnTextRow>, 2> draws;
    {
        std::lock_guard<std::mutex> lock(g_native_drawn_text_mutex);
        draws = {g_native_drawn_text_rows, g_native_drawn_top_text_rows};
    }
    using Field = NativeEmbarkRuler::Field;
    for (const auto &plane : draws) {
        for (const auto &field : plane) {
            if (field.x <= panel.x || field.x >= right || field.y <= panel.y ||
                    field.y >= bottom || field.source.empty() || field.complete_source.empty() ||
                    !field.address || !field.native_caller || field.native_caller >= anchor ||
                    field.draw_dimx != gps_->dimx || field.draw_dimy != gps_->dimy ||
                    field.draw_grid != (field.top_layer ? gps_->screen_top : gps_->screen) ||
                    (only_y >= 0 && field.y != only_y) ||
                    (screen_override && screen_override != field.draw_grid)) continue;
            const auto writer = anchor - field.native_caller;
            int source_right = right, layout_right = right - 1;
            int rule = kEmbarkCivilizationDetailRule;
            const auto &source = field.complete_source;
            std::string mask = field.source;
            std::optional<std::string> target;
            if (const auto &ruler = field.embark_ruler) {
                switch (ruler->field) {
                case Field::Office: {
                    target = translate_legends_office(ruler->office);
                    const auto separator = std::find_if(plane.begin(), plane.end(), [&](const auto &part) {
                        return part.embark_ruler && part.embark_ruler->field == Field::Delimiter &&
                            part.embark_ruler->position == ruler->position &&
                            part.draw_grid == field.draw_grid && part.draw_epoch == field.draw_epoch;
                    });
                    if (target && separator != plane.end() && separator->y == field.y &&
                            separator->x == field.x + static_cast<int>(mask.size())) {
                        *target += "：";
                        mask += separator->source;
                    }
                    break;
                }
                case Field::Figure:
                    if (ruler->figure) target = translate_history_name(*ruler->figure, true);
                    break;
                case Field::Vacant: target = "空缺"; break;
                case Field::Delimiter: continue;
                }
            } else if (writer == 0xa15 || writer == 0x8f1 || writer == 0x609) {
                const bool species = writer == 0x8f1;
                if (writer != 0x609) {
                    const auto box = std::find_if(g_native_embark_civilization_boxes.begin(),
                        g_native_embark_civilization_boxes.end(), [&](const SDL_Rect &control) {
                            return field.y == control.y + (species ? 2 : 1);
                        });
                    if (box == g_native_embark_civilization_boxes.end()) continue;
                    source_right = box->x;
                    layout_right = box->x - 1;
                    rule = species ? kEmbarkCivilizationTypeRule : kEmbarkCivilizationNameRule;
                }
                if (species) {
                    target = legends_raw_field(source, "::creatures::name::the_long_night::plural");
                    if (!target) target = translate_creature_descriptor(source, true);
                    if (!target) target = exact_literal_translation(source);
                } else {
                    target = translate_civilization_reference(source);
                    if (!target) target = translate_procedural_fragment(source, false, false, {},
                        ProceduralFragmentContext::civilization_name);
                }
            } else if (writer == 0x501 || writer == 0x49f) {
                target = exact_literal_translation(source);
                if (!target) target = translate_procedural_fragment(source);
                if (!target && config_.compositional_rules) target = translate_compositional(source);
            } else continue;
            if (!target || target->empty() || target->find("[C:") != std::string::npos ||
                    target->find_first_of("\r\n") != std::string::npos) continue;
            const int length = std::min<int>(mask.size(), source_right - field.x);
            if (length <= 0 || layout_right <= field.x) continue;
            Match match{field.x, field.y, length, rule, *target, mask.substr(0, length)};
            match.native_embark_panel = panel;
            match.layout_x = field.x;
            match.layout_y = field.y;
            match.layout_length = layout_right - field.x;
            match.layout_clip_right = layout_right;
            match.layout_left = true;
            match.layout_foreground_rgb = field.foreground_rgb;
            result.push_back(std::move(match));
        }
    }
    return result;
}
