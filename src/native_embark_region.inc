// The caller has identified the chooser's title writer and its render frame.
// Both EnglishName calls use the world tile selected by the renderer, not
// screen coordinates. The detailed view has already resolved biome offsets.
static std::shared_ptr<const NativeHistoryName> capture_native_embark_region(
        uintptr_t frame, bool detailed, bool landform) {
    if (frame < 0x8c) return {};
    int32_t x = -1, y = -1;
    if (detailed) {
        int16_t tile_x = -1, tile_y = -1;
        if (!native_history_copy(frame - 0x64, tile_x) ||
                !native_history_copy(frame - 0x68, tile_y)) return {};
        x = tile_x;
        y = tile_y;
    } else if (!native_history_copy(frame - 0x8c, x) ||
            !native_history_copy(frame - 0x84, y)) return {};

    const auto base = native_history_profile_base();
    uintptr_t world = 0, map = 0, column = 0;
    int32_t width = 0, height = 0;
    if (!base || x < 0 || y < 0 ||
            !native_history_copy(native_history_global(0x24ebb58), world) || !world ||
            !native_history_copy(native_history_object_member(world, "world_data",
                "world_width", sizeof(width)), width) || x >= width ||
            !native_history_copy(native_history_object_member(world, "world_data",
                "world_height", sizeof(height)), height) || y >= height ||
            !native_history_copy(native_history_object_member(world, "world_data",
                "region_map", sizeof(map)), map) || !map) return {};

    const auto column_offset = static_cast<uintptr_t>(x) * sizeof(uintptr_t);
    const auto entry_offset = static_cast<uintptr_t>(y) * 0x70;
    if (map > UINTPTR_MAX - column_offset ||
            !native_history_copy(map + column_offset, column) || !column ||
            column > UINTPTR_MAX - entry_offset) return {};

    // These are direct vector indices in the map lookups, not historical
    // subject IDs. Both world_region and landmass start with language_name.
    int32_t index = -1;
    NativeBorrowedVector<uintptr_t> objects;
    if (!native_history_copy(native_history_object_member(column + entry_offset,
            "region_map_entry", landform ? "landmass_id" : "region_id", sizeof(index)),
            index) || index < 0 ||
            !native_history_read_vector(native_history_object_member(world, "world_data",
                landform ? "landmasses" : "regions", sizeof(objects)), objects)) return {};
    const auto address = native_history_vector_at(objects, static_cast<size_t>(index));
    NativeHistoryName name;
    if (!address || !capture_native_history_name(base, address, name) || !name.has_name)
        return {};
    return std::make_shared<const NativeHistoryName>(std::move(name));
}
