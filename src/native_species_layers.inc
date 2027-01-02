// setupadventure normally overwrites the hovered box with the world overview
// on a single base plane. Give each native writer its own arrays;
// the list, Select button and footer always stay on the parent grid.
static NativeUiLayerStorage g_native_species_map, g_native_species_card;
static NativeInfoCapturedText g_native_species_text;
static std::optional<NativeInfoCapturedTextScope> g_native_species_captions;
static std::optional<NativeUiGridBinding> g_native_species_output;
static uintptr_t g_native_species_owner = 0;
static int32_t g_native_species_mode = -1;
static std::vector<uintptr_t> g_native_origin_lines;

static void native_species_present_layers(SDL_Renderer *renderer);
static uintptr_t native_adventure_background_sheet(uintptr_t screen);
struct NativeAdventureProfileView {
    uintptr_t sheet = 0;
    int32_t tab = -1;
    bool departure = false;
    explicit operator bool() const { return sheet || departure; }
};
static NativeAdventureProfileView native_adventure_profile_view(uintptr_t screen);

static bool native_species_view(uintptr_t screen, int32_t &mode) {
    return screen && native_history_object_is(screen, "viewscreen_setupadventurest") &&
        native_history_copy(native_history_object_member(screen, "viewscreen_setupadventurest",
            "mode", sizeof(mode)), mode) && (mode == 1 || mode == 2 || mode == 4 ||
            (mode == 5 && native_adventure_background_sheet(screen)));
}

static bool native_setup_card_view(const graphicst *gps) {
    return gps && g_native_species_card.ready &&
        gps->screen == g_native_species_card.foreground.graphics()->screen;
}

static bool native_species_prepare_layer(NativeUiLayerStorage &layer, graphicst *gps,
        const SDL_Rect &bounds, uintptr_t screen, int32_t mode) {
    if (!gps || !gps->screen || !gps->screen_top ||
            gps->dimx <= 0 || gps->dimx > 1000 ||
            gps->dimy <= 0 || gps->dimy > 1000 || !g_native_help_layer.native_renderer ||
            !g_native_help_layer.renderer || native_private_ui_write_active(gps) ||
            bounds.x < 0 || bounds.y < 0 || bounds.w <= 0 || bounds.h <= 0 ||
            int64_t(bounds.x) + bounds.w > gps->dimx ||
            int64_t(bounds.y) + bounds.h > gps->dimy ||
            (g_native_species_owner && (g_native_species_owner != screen ||
                g_native_species_mode != mode))) return false;
    layer.ready = false;
    layer.foreground.prepare(*gps);
    auto &view = *layer.foreground.graphics();
    native_ui_detach_map_output(view);
    layer.foreground.clear(bounds);
    layer.frames = {bounds};
    view.clipx[0] = bounds.x;
    view.clipx[1] = bounds.x + bounds.w - 1;
    view.clipy[0] = bounds.y;
    view.clipy[1] = bounds.y + bounds.h - 1;
    view.top_in_use = gps->top_in_use;
    layer.native_renderer = g_native_help_layer.native_renderer;
    layer.renderer = g_native_help_layer.renderer;
    g_native_species_owner = screen;
    g_native_species_mode = mode;
    return true;
}

static void native_species_end_card() {
    if (!g_native_species_output) return;
    auto *gps = native_graphics();
    const auto cursor = NativeDfhackOutputBinding::capture(*gps).draw;
    g_native_species_card.foreground.graphics()->top_in_use = gps->top_in_use;
    g_native_species_output.reset();
    g_native_species_captions.reset();
    std::memcpy(&gps->screenx, cursor.data(), cursor.size());
    g_native_species_card.ready = true;
}

static void native_species_begin_frame() {
    native_species_end_card();
    if (!g_native_species_owner) return;
    g_native_species_owner = 0;
    g_native_species_mode = -1;
    g_native_origin_lines.clear();
    for (auto *layer : {&g_native_species_map, &g_native_species_card}) {
        layer->ready = false;
        layer->frames.clear();
        layer->renderer = nullptr;
        layer->native_renderer = nullptr;
    }
    g_native_species_text.clear();
}
