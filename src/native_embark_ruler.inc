// The chooser has separate write sites for an occupied office and a vacancy.
// The NativeString identifies the renderer frame, not the (often clipped) name.
static std::shared_ptr<const NativeEmbarkRuler> capture_native_embark_ruler(
        uintptr_t caller, uintptr_t source) {
    if (!caller || !source || !g_native_embark_site_owner) return {};
    const auto anchor = native_ui_semantic_address(0x105275e);
    if (caller >= anchor) return {};
    using Field = NativeEmbarkRuler::Field;
    static constexpr struct {
        uintptr_t back, temporary;
        Field field;
        bool vacant;
    } writers[] = {
        {0x2be, 0x830,  Field::Office,    false},
        {0x291, 0x2e30, Field::Delimiter, false},
        {0x18f, 0x530,  Field::Figure,    false},
        {0xec,  0x850,  Field::Office,    true},
        {0xbf,  0x2e50, Field::Delimiter, true},
        {0x5a,  0x2e70, Field::Vacant,    true},
    };
    const auto writer = std::find_if(std::begin(writers), std::end(writers),
        [&](const auto &entry) { return anchor - caller == entry.back; });
    if (writer == std::end(writers) || source < writer->temporary + 0x60) return {};
    const uintptr_t frame = source - writer->temporary;
    uintptr_t view = 0;
    if (!native_history_copy(frame - 0x60, view) || view != g_native_embark_site_owner ||
            view != native_embark_site_view()) return {};

    // Both loops retain iterators into pointer vectors. The vacant branch
    // has exhausted positions.assignments and must never dereference its end.
    const auto current = [&](size_t slot, size_t limit, uintptr_t &object) {
        uintptr_t it = 0, end = 0;
        return native_history_copy(frame + slot, it) && it &&
            native_history_copy(frame + limit, end) && it < end &&
            (end - it) % sizeof(uintptr_t) == 0 && native_history_copy(it, object) && object;
    };
    uintptr_t position = 0;
    int32_t precedence = 0;
    if (!current(0, 0x120, position) || !native_history_copy(native_history_object_member(
            position, "entity_position", "precedence", sizeof(precedence)), precedence) ||
            precedence != 1) return {};

    auto ruler = std::make_shared<NativeEmbarkRuler>();
    ruler->field = writer->field;
    ruler->position = position;
    int8_t sex = -1;
    if (!writer->vacant) {
        uintptr_t assignment = 0;
        int32_t id = -1, assigned = -1, histfig = -1;
        if (!current(0x10, 0xb0, assignment) ||
                !native_history_copy(native_history_object_member(position,
                    "entity_position", "id", sizeof(id)), id) || id < 0 ||
                !native_history_copy(native_history_object_member(assignment,
                    "entity_position_assignment", "position_id", sizeof(assigned)), assigned) ||
                assigned != id || !native_history_copy(native_history_object_member(assignment,
                    "entity_position_assignment", "histfig", sizeof(histfig)), histfig) ||
                histfig < 0) return {};
        const auto base = native_history_profile_base();
        const auto figure = native_history_find_subject(base, NativeHistoryObjectKind::Figure, histfig);
        if (!figure || !native_history_copy(native_history_object_member(figure,
                "historical_figure", "sex", sizeof(sex)), sex)) return {};
        const auto address = native_history_object_field(figure, "historical_figure", 0x38);
        NativeHistoryName name;
        if (!address || !capture_native_history_name(base, address, name) || !name.has_name ||
                (name.first_name.empty() && !capture_native_history_original_name(
                    base, address, name.native_name))) return {};
        ruler->figure = std::make_shared<const NativeHistoryName>(std::move(name));
    }

    // Each RAW name array starts with the singular. A missing sex-specific
    // title falls back to that same position's neutral singular.
    const auto title = [&](std::string_view member) {
        return native_history_copy_string(native_history_object_member(position,
            "entity_position", member, sizeof(NativeString)), ruler->office);
    };
    if ((sex == 0 || sex == 1) && !title(sex == 0 ? "name_female" : "name_male")) return {};
    if (ruler->office.empty() && (!title("name") || ruler->office.empty())) return {};
    return ruler;
}
