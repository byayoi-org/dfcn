// The prepare renderer reuses the same temporary for both words of every
// skill. Snapshot its owner at addst, before the next formatter overwrites it.
static uintptr_t native_embark_prepare_view(int32_t &page) {
    static const auto table = native_ui_semantic_address(0x17490b0);
    const auto view = native_current_viewscreen();
    uintptr_t actual = 0;
    return table && view && native_history_copy(view, actual) && actual == table &&
        native_history_copy(view + 0x740, page) && page >= 0 && page <= 2 ? view : 0;
}

static void capture_native_resident_tabs(NativeEmbarkSkill &fact, uintptr_t frame, int columns) {
    // Graphical tabs are anchored font tiles, not addst rows. Each loop
    // leaves its own array of tab bounds in the renderer's frame.
    if (native_ui_classic().value_or(true)) return;
    const bool main = fact.field == NativeEmbarkSkill::Field::Header;
    int32_t origin = 0;
    if (main && (!native_history_copy(frame - 0x54, origin) || origin < 0 || origin >= columns)) return;
    for (int i = 0; i < (main ? 3 : 4); ++i) {
        int32_t left = -1, right = -1;
        // The shared tab loop uses the panel origin; the item page has
        // already repurposed some of its temporary arrays by the heading.
        if (main) left = origin + 5 + 16*i;
        else if (!native_history_copy(frame - 8 + 4*i, left)) continue;
        if (left < 0 || left >= columns) continue;
        if (main) right = left + 16;
        else if (!native_history_copy(frame + 0x30 + 4*i, right)) continue;
        if (right <= left || right > columns) continue;
        std::string label(embark_preparation_tabs[main ? i : i+3]);
        if (main && i == 0) {
            int16_t race = -1;
            const auto race_id = native_history_named_global("plotinfost", "race_id", sizeof(race));
            if (!race_id || !native_history_copy(race_id, race) ||
                    !capture_native_history_creature_label(native_history_profile_base(),
                        race, -1, true, label, false) || label.empty()) continue;
            if (label.size() >= 13) label = "Citizens";
            else if (label.front() >= 'a' && label.front() <= 'z') label.front() -= 'a' - 'A';
        }
        const int width = right - left;
        if (int(label.size()) > width) continue;
        const bool selected = i == (main ? fact.page : fact.category);
        fact.tabs.push_back({left + (width - int(label.size())) / 2,
            selected ? 0x462c00 : 0xffffff, std::move(label)});
    }
}

static std::shared_ptr<const NativeEmbarkSkill> capture_native_embark_skill(
        uintptr_t caller, uintptr_t source, int y, int columns) {
    using Field = NativeEmbarkSkill::Field;
    // All call sites are in the same bound setupdwarfgamest renderer.
    static const auto anchor = native_ui_semantic_address(0x105cda3);
    if (!anchor || source < 0x1000) return {};
    Field field;
    uintptr_t frame;
    int expected_page = 0;
    if (caller == anchor + 0xd13 || caller == anchor + 0xdd9) {
        field = caller == anchor + 0xd13 ? Field::Rating : Field::Title;
        frame = source - 0x228;
    } else if (caller == anchor - 0x898 || caller == anchor + 0xb24) {
        field = Field::Tab;
        frame = source - (caller == anchor - 0x898 ? 0x248 : 0x288);
        if (caller == anchor - 0x898) expected_page = -1;
    } else if (caller == anchor - 0x787) {
        field = Field::Header;
        frame = source - 0x928;
    } else if (caller == anchor + 0x17a1 || caller == anchor + 0x3663) {
        field = Field::Header;
        expected_page = caller == anchor + 0x17a1 ? 1 : 2;
        frame = source - (expected_page == 1 ? 0x808 : 0x8c8);
    } else return {};
    uintptr_t owner = 0;
    int32_t page = -1;
    if (!native_history_copy(frame - 0x70, owner) || !owner ||
            owner != native_embark_prepare_view(page) ||
            (expected_page >= 0 && page != expected_page)) return {};
    auto fact = std::make_shared<NativeEmbarkSkill>();
    fact->field = field;
    fact->view = owner;
    fact->page = page;
    if (field == Field::Tab) return fact;
    if (field == Field::Header) {
        capture_native_resident_tabs(*fact, frame, columns);
        return fact;
    }

    // Read the actual loop index and category vector, not a row number
    // reconstructed from the scrollbar, button positions or screen text.
    int32_t row = -1, first = -1;
    if (!native_history_copy(owner + 0x768, row) || row != y - 1 ||
            !native_history_copy(frame - 0x80, fact->index) || fact->index < 0 ||
            !native_history_copy(owner + 0x750, fact->category) ||
            fact->category < 0 || fact->category > 3) return fact;
    if (field == Field::Rating && native_history_copy(owner + 0x748, first) &&
            first == fact->index) capture_native_resident_tabs(*fact, frame, columns);

    NativeBorrowedVector<int16_t> skills;
    NativeBorrowedVector<uintptr_t> sheets, units;
    if (!native_history_copy(owner + 0x744, fact->citizen) || fact->citizen < 0 ||
            !native_history_copy(owner + 0x4b0 + 0x18 * fact->category, skills) ||
            !skills.valid() || size_t(fact->index) >= skills.size() ||
            !native_history_copy(reinterpret_cast<uintptr_t>(skills.begin + fact->index), fact->skill) ||
            fact->skill < 0 || 0x7c + 4 * fact->skill >= 0x2ec ||
            !native_history_read_vector(owner + 0x498, sheets) ||
            !native_history_read_vector(owner + 0x1f30, units)) return fact;
    const auto sheet = native_history_vector_at(sheets, fact->citizen);
    const auto unit = native_history_vector_at(units, fact->citizen);
    if (!sheet || !unit || !native_history_copy(sheet + 0x7c + 4 * fact->skill,
            fact->rating)) return fact;
    fact->sheet = sheet;
    fact->unit = unit;
    int32_t left = -1, right = -1;
    if (native_history_copy(frame - 0x90, left) && native_history_copy(frame - 0x8c, right) &&
            left >= 0 && right >= 14 && right < columns && left < right - 14) {
        fact->left = left + 8;
        fact->right = right - 6; // the increment button starts here
    }
    return fact;
}
