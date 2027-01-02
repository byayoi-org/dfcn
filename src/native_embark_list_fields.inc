// The banner is produced by the shared frame helper invoked with
// setupdwarfgamest's title buffer. Bind to its addst, not to the title text.
static uintptr_t native_embark_banner_writer() {
    static const auto writer = []() -> uintptr_t {
        const auto anchor = native_ui_semantic_address(0x105cda3);
        if (!anchor) return 0;
        const auto call = anchor - 0x3a17;
        uint8_t opcode = 0;
        int32_t offset = 0;
        if (!native_history_copy(call, opcode) || opcode != 0xe8 ||
                !native_history_copy(call + 1, offset)) return 0;
        return call + 5 + offset + 0x647;
    }();
    return writer;
}

static bool native_embark_list_writer(uintptr_t caller) {
    static const auto anchor = native_ui_semantic_address(0x105cda3);
    if (!anchor || !caller) return false;
    if (caller >= anchor + 0x17a1 && caller <= anchor + 0x4746) return true;
    if (caller != native_embark_banner_writer() &&
            (caller < anchor - 0x3350 || caller > anchor - 0x898)) return false;
    int32_t page = -1;
    return native_embark_prepare_view(page) && page != 0;
}

static std::shared_ptr<const NativeEmbarkListField> capture_native_embark_list_field(
        uintptr_t caller, uintptr_t source) {
    using Kind = EmbarkItemField;
    if (!source || !native_embark_list_writer(caller)) return {};
    static const auto anchor = native_ui_semantic_address(0x105cda3);
    auto field = std::make_shared<NativeEmbarkListField>();
    if (caller >= anchor + 0x3663 && caller <= anchor + 0x4746) {
        field->animal = capture_native_embark_animal(caller, source);
        if (!field->animal) return {};
        const auto &animal = *field->animal;
        field->view = animal.view;
        field->page = 2;
        field->kind = Kind::Animal;
        field->left = animal.left;
        field->right = animal.right;
        field->number = animal.points;
        using Part = NativeEmbarkAnimalChoice::Field;
        switch (animal.field) {
        case Part::Header: field->kind = Kind::Header; break;
        case Part::PointsLabel: field->kind = Kind::PointsLabel; break;
        case Part::Points: field->kind = Kind::Points; break;
        case Part::Cost: field->kind = Kind::Cost; break;
        default: break;
        }
        return field;
    }
    const auto view = native_embark_prepare_view(field->page);
    if (!view || !field->page) return {};
    field->view = view;
    if (caller == native_embark_banner_writer()) {
        field->kind = Kind::Title;
        return field;
    }
    if (caller < anchor) {
        // Native menu buttons and the ordinary-font tab loop. Player input
        // and the filter editor are never reconstructed from a caption.
        field->kind = caller == anchor - 0x898 ? Kind::Tab : Kind::Control;
        return field;
    }
    if (field->page != 1) return {};
    // Return site, stack NativeString, meaning. The selected loop reuses
    // +268 for its price after destroying the item's formatted text.
    static constexpr struct { uintptr_t offset, text; Kind kind; } writers[] = {
        {0x17a1, 0x808, Kind::Header},      {0x1836, 0x828, Kind::PointsLabel},
        {0x185c, 0x2c8, Kind::Points},      {0x18ba, 0x848, Kind::Header},
        {0x1c89, 0x348, Kind::Category},    {0x1cbd, 0x348, Kind::Category},
        {0x1cf8, 0x348, Kind::Category},    {0x21a9, 0x268, Kind::Item},
        {0x225d, 0x268, Kind::Cost},        {0x2931, 0x3e8, Kind::Category},
        {0x2ee5, 0x2a8, Kind::Item},        {0x2f4c, 0x3a8, Kind::CostNumber},
        {0x2f75, 0x8a8, Kind::CostSuffix},
    };
    const auto writer = std::find_if(std::begin(writers), std::end(writers),
        [&](const auto &entry) { return caller - anchor == entry.offset; });
    if (writer == std::end(writers) || source < writer->text + 0x90) return {};
    const auto frame = source - writer->text;
    uintptr_t owner = 0;
    if (!native_history_copy(frame - 0x70, owner) || owner != view) return {};
    field->kind = writer->kind;
    if (writer->kind == Kind::Points || writer->kind == Kind::PointsLabel) {
        if (!native_history_copy(view + 0x1f4c, field->number)) return {};
    } else if (writer->kind == Kind::Category) {
        const bool choices = writer->offset == 0x2931;
        // In graphics mode the category uses two writes of the same string.
        field->number = writer->offset == 0x1cbd ? 1 : writer->offset == 0x1cf8 ? 2 : 0;
        if (!native_history_copy(choices ? frame - 8 : frame + 8, field->left) ||
                !native_history_copy(frame - (choices ? 0x80 : 0x78), field->right)) return {};
    } else if (writer->kind != Kind::Header) {
        const bool choices = writer->offset >= 0x2ee5;
        uintptr_t slot = 0;
        if (!native_history_copy(frame - (choices ? 8 : 0x10), slot) || !slot) return {};
        if (choices) field->record = slot;
        else if (!native_history_copy(slot, field->record) || !field->record) return {};
        if (!native_history_copy(choices ? frame - 0x8c : frame + 8, field->left) ||
                !native_history_copy(frame - (choices ? 0x90 : 0x78), field->right) ||
                field->left < 0 || field->right > 1000 || field->right - field->left <= 22)
            return {};
        field->left += 7;
        field->right -= 15;
    }
    return field;
}
