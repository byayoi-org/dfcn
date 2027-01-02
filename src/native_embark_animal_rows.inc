// Animal names have already gone through the renderer's ellipsis pass at
// addst. Keep the animal's unabridged RAW name independent of the draw bytes.
static bool capture_native_embark_animal_raw(NativeEmbarkAnimalChoice &fact) {
    NativeBorrowedVector<uintptr_t> creatures, castes;
    if (fact.race < 0 || !native_history_read_vector(
            native_history_page_address(NativeHistoryPageSymbol::Creatures), creatures)) return false;
    const auto creature = native_history_vector_at(creatures, fact.race);
    if (!creature || !native_history_read_vector(native_history_object_member(
            creature, "creature_raw", "caste", sizeof(castes)), castes)) return false;
    const auto caste = fact.caste < 0 ? 0 : native_history_vector_at(castes, fact.caste);
    if (fact.caste >= 0 && !caste) return false;

    if (caste && !native_history_copy(native_history_object_member(caste, "caste_raw",
            "sex", sizeof(fact.sex)), fact.sex)) return false;

    const bool plural = fact.count != 1;
    const bool baby = fact.profession == 104, child = fact.profession == 103;
    const size_t form = plural ? sizeof(NativeString) : 0;
    const size_t specific = baby ? 0xc0 : child ? 0x100 : 0x20;
    const size_t general = baby ? 0x80 : child ? 0xc0 : 0x20;
    if (caste && !native_history_copy_string(native_history_object_field(caste,
            "caste_raw", specific + form, sizeof(NativeString)), fact.label)) return false;
    if (fact.label.empty() && !native_history_copy_string(native_history_object_field(
            creature, "creature_raw", general + form, sizeof(NativeString)), fact.label)) return false;
    if (fact.label.empty() && baby) fact.label = plural ? "babies" : "baby";
    if (fact.label.empty() && child) fact.label = plural ? "children" : "child";
    return !fact.label.empty();
}

static std::shared_ptr<const NativeEmbarkAnimalChoice> capture_native_embark_animal(
        uintptr_t caller, uintptr_t source) {
    using Field = NativeEmbarkAnimalChoice::Field;
    // Return addresses and NativeString slots in the same setup renderer.
    // The count, points and price all use one temporary at different times.
    static constexpr struct {
        uintptr_t offset, temporary;
        Field field;
        bool available;
    } writers[] = {
        {0x3663, 0x8c8, Field::Header,      false},
        {0x36d5, 0x8e8, Field::PointsLabel, false},
        {0x36f7, 0x208, Field::Points,      false},
        {0x39e4, 0x208, Field::Count,       false},
        {0x3a11, 0x908, Field::Separator,   false},
        {0x3b3b, 0x1e8, Field::Name,        false},
        {0x3ba6, 0x208, Field::Cost,        false},
        {0x4032, 0x948, Field::Header,      true},
        {0x44ea, 0x208, Field::Count,       true},
        {0x4513, 0x968, Field::Separator,   true},
        {0x46b2, 0x1e8, Field::Name,        true},
        {0x4746, 0x208, Field::Cost,        true},
    };
    static const auto anchor = native_ui_semantic_address(0x105cda3);
    if (!anchor || caller < anchor + writers[0].offset ||
            caller > anchor + writers[std::size(writers) - 1].offset) return {};
    const auto writer = std::find_if(std::begin(writers), std::end(writers),
        [&](const auto &entry) { return caller - anchor == entry.offset; });
    if (writer == std::end(writers) || source < writer->temporary + 0x80) return {};
    const uintptr_t frame = source - writer->temporary;
    uintptr_t view = 0;
    int32_t page = -1;
    if (!native_history_copy(frame - 0x70, view) || !view ||
            view != native_embark_prepare_view(page) || page != 2) return {};

    const bool available = writer->available;
    int32_t origin = 0, edge = 0;
    if (!native_history_copy(frame - (available ? 0x78 : 0x58), edge)) return {};
    if (available) {
        if (!native_history_copy(frame - 8, origin)) return {};
    } else {
        int32_t inset = 0;
        uint8_t compact = 0;
        if (!native_history_copy(frame - 0x54, origin) ||
                !native_history_copy(frame - 0x60, inset) ||
                !native_history_copy(frame - 0x4c, compact)) return {};
        const int64_t start = int64_t(origin) + inset + (compact ? 3 : 0);
        if (start < 0 || start >= edge) return {};
        origin = static_cast<int32_t>(start);
    }
    if (origin < 0 || edge <= origin || edge == INT32_MAX) return {};
    auto fact = std::make_shared<NativeEmbarkAnimalChoice>();
    fact->field = writer->field;
    fact->view = view;
    fact->available = available;
    if (writer->field == Field::Header || writer->field == Field::PointsLabel ||
            writer->field == Field::Points) {
        fact->left = origin;
        fact->right = edge + 1;
        if (writer->field != Field::Header && !native_history_copy(view + 0x1f4c, fact->points))
            return {};
        return fact;
    }
    // The sprite precedes the quantity; the cost starts fifteen columns
    // before the native inclusive edge, independently of label clipping.
    if (edge - origin <= 22) return {};
    fact->left = origin + 7;
    fact->right = edge - 15;
    if (!native_history_copy(frame - (available ? 0x60 : 0x80), fact->index) ||
            fact->index < 0) return {};

    const auto element = [&]<typename T>(size_t offset, int32_t index, T &out) {
        NativeBorrowedVector<T> values;
        return index >= 0 && native_history_copy(view + offset, values) && values.valid() &&
            static_cast<size_t>(index) < values.size() &&
            native_history_copy(reinterpret_cast<uintptr_t>(values.begin + index), out);
    };
    if (available) {
        int16_t count = 0;
        if (!element(0x1d00, fact->index, count)) return {};
        fact->choice = fact->index;
        fact->count = count;
    } else if (!element(0x1d18, fact->index, fact->choice) ||
            !element(0x1d30, fact->index, fact->count)) return {};
    if (!element(0x1208, fact->choice, fact->race) ||
            !element(0x1220, fact->choice, fact->caste) ||
            !element(0x1238, fact->choice, fact->profession) ||
            (writer->field == Field::Name && !capture_native_embark_animal_raw(*fact))) return {};
    return fact;
}
