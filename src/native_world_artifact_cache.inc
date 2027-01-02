#ifdef _WIN32
// The artifact tab advances the title and status writers together. Its
// parallel rumor vector belongs to the visible list, not artifact.storage_site.
static bool capture_native_world_artifact_record(uintptr_t panel, int offset,
        int capacity, NativeWorldArtifactRecord &record) {
    if (!panel || offset < 0 || offset >= capacity) return false;
    dfhack_require_world_read();
    const auto base = native_history_profile_base();
    const auto field = [&](std::string_view member, size_t size) {
        return native_history_object_member(panel, "viewscreen_worldst", member, size);
    };
    int32_t scroll = 0;
    NativeBorrowedVector<uintptr_t> artifacts, rumors;
    if (!base || !native_history_copy(field("scroll_position_artifacts", sizeof(scroll)), scroll) ||
            !native_history_read_vector(field("artifact", sizeof(artifacts)), artifacts) ||
            !native_history_read_vector(field("artifact_arl", sizeof(rumors)), rumors) ||
            artifacts.size() > INT32_MAX) return false;
    const int count = static_cast<int>(artifacts.size());
    const int first = std::clamp<int>(scroll, 0, std::max(0, count - capacity));
    const size_t index = static_cast<size_t>(first + offset);
    const uintptr_t artifact = native_history_vector_at(artifacts, index);
    struct {
        uintptr_t artifact;
        int32_t site, structure, holder, region, layer;
    } location{};
    if (!artifact || !native_history_copy(native_history_vector_at(rumors, index), location) ||
            location.artifact != artifact) return false;

    record.columns = count > capacity ? 50 : 52;
    record.status_writer = native_world_report_writer(location.holder != -1 ? 0x1d4cf4 :
        location.site != -1 ? 0x1d4dd8 : location.region != -1 ? 0x1d4ebc :
        location.layer != -1 ? 0x1d4fa0 : 0x1d4fd7);
    const auto title = native_history_object_field(artifact, "artifact_record", 8);
    if (!title || !capture_native_history_name(base, title, record.title)) return false;
    if (location.holder != -1) {
        bool read = false;
        const auto figure = native_history_find_subject(base, NativeHistoryObjectKind::Figure,
            location.holder, &read);
        if (!figure && !read) return false;
        if (figure) {
            auto &holder = record.holder.emplace();
            holder.id = location.holder;
            const auto address = native_history_object_field(figure, "historical_figure", 0x38);
            if (!address || !capture_native_history_name(base, address, holder.name) ||
                    !capture_native_history_species(base, figure, holder.species, &record.curse))
                return false;
            if (holder.name.has_name && holder.name.first_name.empty())
                capture_native_history_original_name(base, address, holder.name.native_name);
        }
    }
    int32_t current = -1;
    return native_history_copy(field("scroll_position_artifacts", sizeof(current)), current) &&
        current == scroll && native_world_report_panel(7) == panel;
}
#endif

// viewscreen_worldst::render indexes artifact and artifact_arl with the
// same clamped scroll position. An artifact's own storage_site predates
// rumor updates and can describe a different place from the displayed row.
static bool native_world_artifact_row_place(int row_offset, int panel_height,
        NativeHistoryObjectKind &kind, NativeHistoryName &name, bool &title_group) {
    const int capacity = panel_height / 3;
    if (row_offset < 0 || row_offset % 3 || row_offset / 3 >= capacity) return false;
    dfhack_require_world_read();
    const uintptr_t base = native_history_profile_base();
    const uintptr_t screen = native_current_viewscreen();
    if (!base || !screen || !native_history_object_is(screen, "viewscreen_worldst")) return false;
    const auto field = [&](std::string_view member, size_t size) {
        return native_history_object_member(screen, "viewscreen_worldst", member, size);
    };
    int32_t mode = -1, scroll = 0;
    NativeBorrowedVector<uintptr_t> artifacts, rumors;
    if (!native_history_copy(field("view_mode", sizeof(mode)), mode) || mode != 7 ||
            !native_history_copy(field("scroll_position_artifacts", sizeof(scroll)), scroll) ||
            !native_history_read_vector(field("artifact", sizeof(artifacts)), artifacts) ||
            !native_history_read_vector(field("artifact_arl", sizeof(rumors)), rumors))
        return false;
    const int first = std::clamp<int>(scroll, 0, std::max(0, int(artifacts.size()) - capacity));
    const size_t index = static_cast<size_t>(first + row_offset / 3);
    const uintptr_t artifact = native_history_vector_at(artifacts, index);
    // Leading fields of artifact_rumor_locationst in both x64 ABIs.
    struct {
        uintptr_t artifact;
        int32_t site, structure, holder, region;
    } location{};
    if (!artifact || !native_history_copy(native_history_vector_at(rumors, index), location) ||
            location.artifact != artifact || location.holder != -1) return false;
    kind = location.site != -1 ? NativeHistoryObjectKind::Site : NativeHistoryObjectKind::Region;
    const int32_t id = kind == NativeHistoryObjectKind::Site ? location.site : location.region;
    if (id < 0) return false; // Underground labels and empty fields have no EnglishName.
    const uintptr_t object = native_history_find_subject(base, kind, id);
    if (!object || !capture_native_history_name(base, object, name, nullptr, false, &title_group) ||
            !name.has_name) return false;
    if (kind == NativeHistoryObjectKind::Site)
        capture_native_history_site_name_context(base, object, name, true, false);
    return true;
}

// Read-only access to the native world-map artifact paragraph cache. The
// caller binds the writer to the retained NativeString objects: a cached
// paragraph alone does not own UI.
static std::optional<std::vector<std::string>> native_world_artifact_description_lines(
        std::vector<uintptr_t> *addresses) {
    const uintptr_t base = native_history_profile_base();
    if (!base) return std::nullopt;
    const auto current_screen = [&]() -> uintptr_t {
        const uintptr_t view = native_reference_address(base, native_history_layout::gview_rva);
        if (!view || view > UINTPTR_MAX - 8) return 0;
        uintptr_t screen = view + 8;
        std::array<uintptr_t, 64> visited{};
        for (size_t depth = 0; depth < visited.size(); ++depth) {
            if (!screen || screen > UINTPTR_MAX - 8 ||
                    std::find(visited.begin(), visited.begin() + depth, screen) !=
                        visited.begin() + depth) return 0;
            visited[depth] = screen;
            uintptr_t child = 0;
            if (!native_history_copy(screen + 8, child)) return 0;
            if (child) { screen = child; continue; }
            return native_history_object_is(screen, "viewscreen_worldst") ? screen : 0;
        }
        return 0;
    };
    const uintptr_t screen = current_screen();
    if (!screen) return std::nullopt;
    const uintptr_t artifact_field = native_history_object_member(screen,
        "viewscreen_worldst", "last_hover_artifact", sizeof(uintptr_t));
    const uintptr_t lines_field = native_history_object_member(screen,
        "viewscreen_worldst", "artifact_description.text", sizeof(NativeBorrowedVector<uintptr_t>));
    uintptr_t artifact = 0, item = 0;
    NativeBorrowedVector<uintptr_t> native_lines;
    // PE 0x1d9c30 inlines wrapping; ELF 0x140a4d1 calls add_paragraph at
    // width 53. Both retain the complete vector after rendering only its
    // first eight rows. The live cache also covers paragraphs constructed
    // before hook installation or evicted from the shared capture registry.
    // No-hover clears last_hover_artifact but retains the old text vector.
    if (!native_history_copy(artifact_field, artifact) || !artifact) return std::nullopt;
    const uintptr_t item_field = native_history_object_member(artifact,
        "artifact_record", "item", sizeof(uintptr_t));
    if (!native_history_copy(item_field, item) || !item ||
            !native_history_copy(lines_field, native_lines) ||
            !native_lines.valid(4096) || !native_lines.size()) return std::nullopt;
    std::vector<uintptr_t> pointers(native_lines.size());
    if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(native_lines.begin),
            pointers.data(), pointers.size() * sizeof(uintptr_t))) return std::nullopt;
    std::vector<std::string> lines;
    lines.reserve(pointers.size());
    size_t bytes = 0;
    for (const uintptr_t address : pointers) {
        std::string line;
        // The generated field layout and guarded string reader select the
        // actual host ABI; never read an ELF string as an MSVC GameString.
        if (!native_history_copy_string(address, line) || line.size() > 53 ||
                line.size() > 65536 - bytes) return std::nullopt;
        if (std::any_of(line.begin(), line.end(), [](char ch) {
                return ch == '\0' || ch == '\r' || ch == '\n';
            })) return std::nullopt;
        bytes += line.size();
        lines.push_back(std::move(line));
    }
    uintptr_t current_artifact = 0, current_item = 0;
    NativeBorrowedVector<uintptr_t> current_lines;
    // No state survives this call. Reject selection changes, replaced
    // vectors and detached world screens instead of accepting a stale cache.
    if (!bytes || current_screen() != screen ||
            !native_history_copy(artifact_field, current_artifact) ||
            current_artifact != artifact ||
            !native_history_copy(item_field, current_item) || current_item != item ||
            !native_history_copy(lines_field, current_lines) ||
            current_lines.begin != native_lines.begin || current_lines.end != native_lines.end ||
            current_lines.capacity != native_lines.capacity) return std::nullopt;
    if (addresses) *addresses = std::move(pointers);
    return lines;
}
