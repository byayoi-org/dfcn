// administrators::noblelist contains pointers to office rows. Both IDs
// matter: another historical entity can reuse the same local position ID.
static std::string native_noble_position_description(uintptr_t administrators) {
    NativeBorrowedVector<uintptr_t> offices;
    int32_t entity = -1, position = -1;
    if (!native_history_copy(administrators + 0x84, entity) ||
            !native_history_copy(administrators + 0x88, position) ||
            !native_history_read_vector(administrators, offices) || offices.size() > 65536)
        return {};
    for (size_t i = 0; i < offices.size(); ++i) {
        const auto row = native_history_vector_at(offices, i);
        uintptr_t office = 0;
        int32_t owner = -1, id = -1;
        if (!row || !native_history_copy(row + 0x28, owner) || owner != entity ||
                !native_history_copy(row + 0x18, office) || !office ||
                !native_history_copy(native_history_object_member(office,
                    "entity_position", "id", sizeof(id)), id) || id != position) continue;
        std::string original;
        if (native_history_copy_string(native_history_object_member(office,
                "entity_position", "description", sizeof(NativeString)), original))
            return original;
    }
    return {};
}

// The description and the generic instructions reuse desc_hover_text. Only
// the position-description writer uses last_hover_entity_id / last_hover_ep_id.
static void capture_native_noble_description(const graphicst &graphics, const NativeString *source) {
    const auto owner = g_native_info_administrators;
    NativeBorrowedVector<uintptr_t> lines;
    if (!native_history_read_vector(owner + 0x68, lines)) return;
    auto &document = g_native_info_text.noble_description;
    const size_t index = document ? document->lines.size() : 0;
    if (index >= 3 || native_history_vector_at(lines, index) != reinterpret_cast<uintptr_t>(source))
        return;
    const int x = graphics.screenx, y = graphics.screeny;
    if (x < 0 || x < graphics.clipx[0] || x >= graphics.dimx || y < 0 ||
            y < graphics.clipy[0] || y > graphics.clipy[1] || y >= graphics.dimy) return;
    std::string ink;
    if (!native_history_copy_string(reinterpret_cast<uintptr_t>(source), ink)) return;
    if (!document) {
        int32_t width = 0;
        if (!native_history_copy(owner + 0x80, width) || width <= 0) return;
        width = std::min({width, int(graphics.dimx) - x, int(graphics.clipx[1]) - x + 1});
        if (width <= 0) return;
        auto &first = document.emplace();
        first.x = x;
        first.y = y;
        first.width = width;
        first.original = native_noble_position_description(owner);
        if (graphics.use_old_16_colors) {
            const int palette = static_cast<int8_t>(graphics.screenf) + (graphics.screenbright ? 8 : 0);
            if (palette >= 0 && palette < 16)
                first.color = (graphics.uccolor[palette][0] << 16) |
                    (graphics.uccolor[palette][1] << 8) | graphics.uccolor[palette][2];
        } else first.color = (graphics.screen_color_r << 16) |
            (graphics.screen_color_g << 8) | graphics.screen_color_b;
    }
    if (x != document->x || y != document->y + int(index)) return;
    if (ink.size() > size_t(document->width)) ink.resize(document->width);
    document->lines.push_back(std::move(ink));
}
