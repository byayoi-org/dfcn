// Each addst is owned by one occupant and one entry of the native skill
// vector. The same temporary address (or even identical words) can recur in
// every entry. Coordinates only specify where a captured field is painted.
void Overlay::append_native_embark_skills(uintptr_t view, int32_t page, std::vector<Match> &fields,
        int only_y, const unsigned char *raw) const {
    if (!gps_ || !gps_->screen || (raw && raw != gps_->screen)) return;
    using Field = NativeEmbarkSkill::Field;
    using Key = std::tuple<uint64_t, uintptr_t, uintptr_t, int, int, int, int>;
    struct Row { const NativeDrawnTextRow *rank = nullptr, *title = nullptr; };
    std::map<Key, Row> rows;
    const auto draws = captured_native_drawn_text_view(false);
    const auto reserve = [&](const NativeDrawnTextRow &draw) -> Match & {
        fields.push_back({draw.x, draw.y, int(draw.source.size()),
            kNativeEmbarkResidentFieldRule, {}, draw.source});
        auto &field = fields.back();
        field.native_embark_top = false;
        field.layout_x = draw.x;
        field.layout_y = draw.y;
        field.layout_length = field.length;
        field.layout_prepared = field.layout_fixed_baseline = true;
        field.layout_foreground_rgb = draw.foreground_rgb;
        return field;
    };
    for (const auto &draw : draws) {
        if (!draw.embark_skill || draw.embark_skill->view != view || draw.embark_skill->page != page ||
                draw.draw_grid != gps_->screen || draw.draw_dimx != gps_->dimx ||
                draw.draw_dimy != gps_->dimy || draw.y < 0 || draw.y >= gps_->dimy ||
                (only_y >= 0 && only_y != draw.y) || draw.x < 0 || draw.x >= gps_->dimx ||
                draw.source.empty() || draw.source.size() > size_t(gps_->dimx - draw.x)) continue;
        const auto &owner = *draw.embark_skill;
        if (owner.field == Field::Header) continue;
        if (owner.field == Field::Tab) {
            auto target = exact_literal_translation(draw.source);
            if (!target) target = translate_creature_descriptor(draw.source, true);
            reserve(draw).target = target.value_or("");
            continue;
        }
        if (!owner.sheet || !owner.unit) {
            reserve(draw);
            continue;
        }
        auto &row = rows[{draw.draw_epoch, owner.unit, owner.sheet, owner.citizen,
            owner.category, owner.index, owner.skill}];
        (owner.field == Field::Rating ? row.rank : row.title) = &draw;
    }

    for (const auto &[key, row] : rows) {
        const auto *rank = row.rank, *title = row.title;
        if (!rank || !title || rank->address != title->address ||
                rank->embark_skill->rating != title->embark_skill->rating ||
                rank->y != title->y || rank->x + int(rank->source.size()) > title->x) {
            // Even incomplete native writes are not generic dictionary text.
            if (rank) reserve(*rank);
            if (title) reserve(*title);
            continue;
        }
        const auto &owner = *rank->embark_skill;
        auto &field = reserve(*rank);
        const int end = title->x + int(title->source.size());
        field.length = end - rank->x;
        field.source.resize(title->x - rank->x, ' ');
        field.source += title->source;
        field.layout_length = field.length;
        field.layout_left = true;
        field.layout_line_height_pixels = gps_->tile_pixel_y;
        if (owner.left == rank->x && owner.right > rank->x) {
            field.layout_clip_right = owner.right;
            field.layout_length = owner.right - rank->x;
            field.length = std::min(field.length, field.layout_length);
            field.source.resize(field.length);
        }
        // The title formatter has already selected the caste or creature
        // RAW override for this unit. Only the skill glossary owns that noun.
        const auto &name = title->complete_source.empty() ? title->source : title->complete_source;
        auto skill = translate_skill_name(name, true);
        if (!skill) skill = translate_unit_profession(name, true);
        const auto &grade = rank->complete_source.empty() ? rank->source : rank->complete_source;
        const auto rating = translate_skill_rating(owner.rating <= 0 ? "Not" : grade);
        if (skill && rating) field.target = *skill + "（" + *rating + "）";
    }
}
