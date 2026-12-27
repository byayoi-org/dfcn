// SDL-only receiver for the PE renderer's drawing methods. This is not a
// second renderer: no owning STL object, pending texture deletion list or
// swap/resize state is transferred. The ABI holes are deliberately unused.
// Only the current grid, the displayed grid, raster parameters and borrowed
// SDL handles are visible to the native drawing code.
struct NativePipelineRendererView {
    void **methods = nullptr;
    std::array<void *, 14> grid{};                   // +008
    uintptr_t unused_grid = 0;
    std::array<void *, 14> displayed{};              // +080
    uintptr_t unused_displayed = 0;
    int32_t *refresh = nullptr;                     // +0f8
    SDL_Window *window = nullptr;
    SDL_Renderer *sdl = nullptr;                    // +108
    uintptr_t unused_target = 0;
    void *tile_cache = nullptr;                     // +118, address, not contents
    unsigned char unused_cache[0x38]{};
    std::array<int32_t, 2> font_size{};              // +158
    uintptr_t unused_font = 0;
    std::array<int32_t, 4> raster{};                 // +168, tile size and origin
    uintptr_t unused_raster = 0;
    unsigned char viewport_pass = 0;                // +180, changed by tile drawing
    unsigned char padding[3]{};
    int32_t zoom = 0;                               // +184
};

// Only the SDL coordinator enters this view. Its address is stable for the
// instruction selector; producer callbacks never see the TLS association.
static NativePipelineRendererView g_native_pipeline_renderer;
static thread_local void *g_native_pipeline_renderer_owner = nullptr;

static bool native_pipeline_renderer_bind_cache(uintptr_t lookup,
        unsigned char *relay, std::vector<NativeCodePatch> &patches) {
    // tile_cache_lookup takes the address of an inline hash table exactly
    // once, then uses that address for hits, insertions and rehashing. Redirect
    // only that LEA, keeping RCX (including its private zoom flag) unchanged.
    // Other native receivers, including any plugin renderer, retain the LEA.
    constexpr unsigned char entry[]{
        0x40,0x53,0x56,0x57,0x41,0x54,0x41,0x56,0x48,0x83,0xec,0x70,0x48,0x8b,0xda,
        0x48,0x8d,0xb9,0x18,0x01,0x00,0x00,  // lea rdi,[rcx+118h]
        0x4c,0x8b,0xf1,0xe8                 // mov r14,rcx; call hash
    };
    unsigned char bytes[sizeof(entry)];
    if (!lookup || !native_history_copy_bytes(lookup, bytes, sizeof(bytes)) ||
            std::memcmp(bytes, entry, sizeof(entry)) != 0) return false;

    constexpr size_t offset = 15, length = 7;
    auto *site = reinterpret_cast<unsigned char *>(lookup + offset);
    NativeCodePatch selector{site, {entry + offset, entry + offset + length},
        std::vector<unsigned char>(length, 0x90)};
    // The arithmetic flags left by SUB RSP are dead at this instruction;
    // no register other than the original LEA destination is overwritten.
    unsigned char code[]{
        0x48,0xbf,0,0,0,0,0,0,0,0,             // mov rdi,private receiver
        0x48,0x39,0xf9,                         // cmp rcx,rdi
        0x48,0x8d,0xb9,0x18,0x01,0x00,0x00,     // lea rdi,[rcx+118h]
        0x75,0x03,                              // jne resume
        0x48,0x8b,0x3f                          // mov rdi,[rdi]
    };
    const auto view = reinterpret_cast<uintptr_t>(&g_native_pipeline_renderer);
    std::memcpy(code + 2, &view, sizeof(view));
    std::memcpy(relay, code, sizeof(code));
    const auto distance = reinterpret_cast<intptr_t>(relay) -
        reinterpret_cast<intptr_t>(site + 5);
    if (distance < INT32_MIN || distance > INT32_MAX ||
            !native_relative_branch(relay + sizeof(code), 0xe9, site + length)) return false;
    selector.replacement[0] = 0xe9;
    const auto relative = static_cast<int32_t>(distance);
    std::memcpy(selector.replacement.data() + 1, &relative, sizeof(relative));
    patches.push_back(std::move(selector));
    return true;
}

static bool native_pipeline_renderer_ready(void *owner) noexcept {
    const auto &inputs = g_native_dfhack_display_inputs;
    if (!owner || g_native_pipeline_renderer_owner || !inputs.installed ||
            !inputs.renderer_cache_bound ||
            inputs.native_texture_base_slot == ~size_t{0}) return false;
    // display dispatches through slots 0..9, Present uses 13 and the nested
    // DFHack compositor gets SDL via 19. Do not hand an unknown interceptor
    // a drawing-only object. These are relative to the resolved update_tile,
    // not absolute image addresses; both PE layouts use the same draw group.
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    const auto tile = native_pe_address(base, 0x8ddc20);
    void **methods = nullptr;
    if (!tile || !native_history_copy(reinterpret_cast<uintptr_t>(owner), methods) ||
            !methods) return false;
    constexpr intptr_t offsets[]{
        0, -0x460, 0x3c0, -0x230, 0x19a0, 0x560, 0x4060, 0x4020, 0x4670, 0x4600
    };
    for (size_t i = 0; i < std::size(offsets); ++i)
        if (reinterpret_cast<uintptr_t>(methods[i]) != tile + offsets[i]) return false;
    return reinterpret_cast<uintptr_t>(methods[13]) == tile + 0x4700 &&
        reinterpret_cast<uintptr_t>(methods[19]) == tile + 0x46e0;
}

static void *native_pipeline_renderer_begin(void *owner, graphicst &current,
        const graphicst *baseline) noexcept {
    if (!native_pipeline_renderer_ready(owner) || !current.screentexpos_refresh_buffer)
        return nullptr;
    auto &view = g_native_pipeline_renderer;
    auto *native = static_cast<unsigned char *>(owner);
    std::memcpy(&view.methods, native, sizeof(view.methods));
    std::memcpy(&view.window, native + 0x100, sizeof(view.window));
    std::memcpy(&view.sdl, native + 0x108, sizeof(view.sdl));
    std::memcpy(view.font_size.data(), native + 0x158, sizeof(view.font_size));
    std::memcpy(view.raster.data(), native + 0x168, sizeof(view.raster));
    std::memcpy(&view.zoom, native + 0x184, sizeof(view.zoom));
    if (!view.window || !view.sdl || view.font_size[0] <= 0 || view.font_size[1] <= 0 ||
            view.raster[0] <= 0 || view.raster[1] <= 0) {
        view = {};
        return nullptr;
    }
    view.tile_cache = native + 0x118;
    view.refresh = current.screentexpos_refresh_buffer;
    view.grid = NativeDfhackOutputBinding::capture(current).pointers;
    view.displayed = baseline ? NativeDfhackOutputBinding::capture(*baseline).pointers : view.grid;
    g_native_pipeline_renderer_owner = owner;
    return &view;
}

static void *native_pipeline_renderer_select(void *candidate) noexcept {
    return candidate && candidate == g_native_pipeline_renderer_owner ?
        &g_native_pipeline_renderer : candidate;
}

static void native_pipeline_renderer_end() noexcept {
    if (!g_native_pipeline_renderer_owner) return;
    g_native_pipeline_renderer_owner = nullptr;
    g_native_pipeline_renderer = {};
}
