// Classic race, subrace, origin and background overview writers use this output.
// Graphical maps already have a viewport, which the detached card never owns.
using NativeSpeciesMapFn = void (*)(void *, int, int, int, int, int, int,
    uint8_t, int, int, uint8_t, uint8_t, void *);
using NativeSpeciesColorFn = void (*)(graphicst *, int32_t, int32_t, uint8_t);
static NativeCallHook g_native_species_hook;
static NativeAdventureHoverCountFn g_native_species_count_fn = nullptr;
static NativeAdventureHoverDestroyFn g_native_species_destroy_fn = nullptr;
static NativeSpeciesColorFn g_native_species_color_fn = nullptr;
static NativeSpeciesMapFn g_native_species_map_fn = nullptr;
static NativeUiLayerTarget g_native_species_card_target, g_native_species_map_target;

static size_t native_species_count(const void *lines, int left, int right) {
    NativeInputCallbackScope callback;
    const auto count = callback.call_native([&] { return g_native_species_count_fn(lines); });
    try {
        auto *gps = native_graphics();
        const auto screen = native_current_viewscreen();
        int32_t mode = -1;
        if (!g_overlay.translation_enabled() || !gps || !lines || !count || count > 4096 ||
                left < 0 || right >= gps->dimx ||
                right <= left + 3 || g_native_species_output || !native_species_view(screen, mode) ||
                native_history_object_member(screen, "viewscreen_setupadventurest",
                    mode == 4 ? "civ_desc.text" : "race_desc.text", 24) !=
                    reinterpret_cast<uintptr_t>(lines)) return count;
        if (mode == 4) {
            NativeBorrowedVector<uintptr_t> text;
            int32_t id = -1;
            if (!native_history_copy(native_history_object_member(screen, "viewscreen_setupadventurest",
                    "civ_desc_id", sizeof(id)), id) || id < 0 ||
                    !native_history_copy(reinterpret_cast<uintptr_t>(lines), text) ||
                    !text.valid(4096) || text.size() != count) return count;
            g_native_origin_lines.resize(count);
            if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(text.begin),
                    g_native_origin_lines.data(), count * sizeof(uintptr_t))) return count;
        }
        const int bottom = gps->dimy - 7;
        const int top = std::max(10, bottom - static_cast<int>(count) - 1);
        if (bottom <= top + 1 || !native_species_prepare_layer(g_native_species_card, gps,
                {left, top, right - left + 1, bottom - top + 1}, screen, mode)) return count;
        g_native_species_text.clear();
        g_native_species_captions.emplace(g_native_species_text);
        g_native_species_output.emplace(gps, *g_native_species_card.foreground.graphics());
    } catch (...) {
        g_native_species_output.reset();
        g_native_species_captions.reset();
    }
    return count;
}

// The two inlined text loops have different continuations. Restore the parent
// before it paints another list entry, not at the end of the whole page.
static void native_species_finish_race(NativeString *source) {
    NativeInputCallbackScope callback;
    native_species_end_card();
    callback.call_native([&] { g_native_species_destroy_fn(source); });
}

static void native_species_finish_subrace(graphicst *gps, int32_t fg, int32_t bg, uint8_t bright) {
    NativeInputCallbackScope callback;
    native_species_end_card();
    callback.call_native([&] { g_native_species_color_fn(gps, fg, bg, bright); });
}

static void native_species_world_map(void *world, int sx, int sy, int x, int y,
        int width, int height, uint8_t a, int b, int c, uint8_t d, uint8_t e, void *options) {
    NativeInputCallbackScope callback;
    auto *gps = native_graphics();
    std::optional<NativeUiGridBinding> binding;
    auto &layer = g_native_species_map;
    try {
        const auto screen = native_current_viewscreen();
        int32_t mode = -1;
        uintptr_t owner = 0;
        if (g_overlay.translation_enabled() && gps && world && !g_native_species_output &&
                native_species_view(screen, mode) &&
                native_history_copy(native_history_global(0x24ebb58), owner) &&
                owner == reinterpret_cast<uintptr_t>(world) &&
                native_species_prepare_layer(layer, gps, {x, y, width, height}, screen, mode))
            binding.emplace(gps, *layer.foreground.graphics());
    } catch (...) {}
    callback.call_native([&] { g_native_species_map_fn(world, sx, sy, x, y, width, height,
        a, b, c, d, e, options); });
    if (!binding) return;
    const auto cursor = NativeDfhackOutputBinding::capture(*gps).draw;
    layer.foreground.graphics()->top_in_use = gps->top_in_use;
    binding.reset();
    std::memcpy(&gps->screenx, cursor.data(), cursor.size());
    layer.ready = true;
}

static void native_species_release_layers() {
    native_species_begin_frame();
    g_native_species_map_target.release();
    g_native_species_card_target.release();
}

static void uninstall_native_species_layers() {
    if (!g_native_species_hook.uninstall("Adventure setup layers restore")) return;
    native_species_release_layers();
    g_native_species_count_fn = nullptr;
    g_native_species_destroy_fn = nullptr;
    g_native_species_color_fn = nullptr;
    g_native_species_map_fn = nullptr;
}

static bool install_native_species_layers() {
    if (g_native_species_hook.installed) return true;
    // All these calls are in the same setupadventure function. Require the
    // overview calls to reference the same painter and the size calls
    // and continuations to resolve to their existing concrete bindings.
    const auto base = native_history_profile_base();
    const auto anchor = native_reference_address(base, 0x627ac2);
    const auto count = native_reference_address(base, 0x6ee50);
    const auto destroy = native_reference_address(base, 0x67e30);
    const auto color = native_reference_address(base, 0xbb130);
    if (!base || anchor <= base + 0x627ac2 - 0x624e8f || !count || !destroy || !color) return false;
    const auto site = [&](uintptr_t ref) { return anchor - base + ref - 0x627ac2; };
    const auto map_site = site(0x6255ad);
    int32_t displacement = 0;
    if (!native_history_copy(base + map_site + 1, displacement)) return false;
    const auto map = static_cast<int64_t>(map_site + 5) + displacement;
    if (map <= 0 || map >= pe_runtime::state().size) return false;
    g_native_species_count_fn = reinterpret_cast<NativeAdventureHoverCountFn>(count);
    g_native_species_destroy_fn = reinterpret_cast<NativeAdventureHoverDestroyFn>(destroy);
    g_native_species_color_fn = reinterpret_cast<NativeSpeciesColorFn>(color);
    g_native_species_map_fn = reinterpret_cast<NativeSpeciesMapFn>(base + map);
    // RCX is the text vector. R14D and EDI (ESI for civ_desc) bound the frame.
    const std::vector<unsigned char> edges{0x44,0x89,0xf2,0x41,0x89,0xf8};
    const std::vector<unsigned char> civ_edges{0x44,0x89,0xf2,0x41,0x89,0xf0};
    const auto counter = reinterpret_cast<const void *>(&native_species_count);
    const auto painter = reinterpret_cast<const void *>(&native_species_world_map);
    const std::vector<NativeCall> calls{
        {site(0x624e8f), count - base, counter, edges},
        {site(0x62504c), destroy - base, reinterpret_cast<const void *>(&native_species_finish_race)},
        {site(0x625cdf), count - base, counter, edges},
        {site(0x625ebf), color - base, reinterpret_cast<const void *>(&native_species_finish_subrace)},
        {site(0x627929), count - base, counter, civ_edges},
        {site(0x627b17), destroy - base, reinterpret_cast<const void *>(&native_species_finish_race)},
        {map_site, static_cast<uintptr_t>(map), painter},
        {site(0x6263da), static_cast<uintptr_t>(map), painter},
        {site(0x627f34), static_cast<uintptr_t>(map), painter},
        {site(0x62d8b7), static_cast<uintptr_t>(map), painter}
    };
    if (g_native_species_hook.install(base, calls, "Adventure setup card and world map")) return true;
    uninstall_native_species_layers();
    return false;
}
