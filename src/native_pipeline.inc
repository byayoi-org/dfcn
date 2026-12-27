// Windows fortress handoff. There is one producer and one SDL coordinator.
// Publication never authorizes drawing by itself: only do_frame, after the
// native completion, may turn ready into drawing. In particular there is no
// SDL work, dictionary access, or native wait under the ownership mutex.
namespace native_pipeline {

struct Page {
    void *owner = nullptr;
    SDL_Renderer *sdl = nullptr;
    uintptr_t screen = 0, world = 0;
    uint64_t page = 0, layout = 0;
    int columns = 0, rows = 0, width = 0, height = 0;
    bool operator==(const Page &) const = default;
};
struct Picture : Page {
    NativePipelineFrame frame;
    NativeUiLayerGrid masked;
    std::shared_ptr<const NativeDfhackLayerStorage> dfhack;
    uint64_t generation = 0, serial = 0;
    uintptr_t original_grid = 0, original_top = 0;
    struct Captions {
        uint64_t epoch, revision, clipped, sequence;
        static Captions current() {
            std::scoped_lock lock(g_native_drawn_text_mutex, g_clipped_caption_mutex);
            return {g_native_drawn_text_epoch, g_native_drawn_text_revision,
                g_clipped_caption_revision, g_native_drawn_text_sequence};
        }
        bool operator==(const Captions &) const = default;
    } captures{};
    bool follows(const Picture &previous) const noexcept {
        return generation == previous.generation && serial == previous.serial + 1 &&
            static_cast<const Page &>(*this) == previous && frame.compatible(previous.frame);
    }
};

// A slot is not a unit of queue capacity. The two reader pins live until
// all temporary aliases to the previous and current picture are gone.
struct Pool {
    std::mutex mutex;
    std::array<Picture, 3> slots;
    Picture *writing = nullptr, *ready = nullptr, *drawing = nullptr, *baseline = nullptr;
    void *armed = nullptr;
    std::chrono::steady_clock::time_point capture_after{};
    uint64_t generation = 1;
    Page hint;
    Picture *available() noexcept {
        for (auto &p : slots)
            if (&p != writing && &p != drawing && &p != baseline && &p != ready) return &p;
        return nullptr;
    }
};
static Pool pool;
static NativePipelinePaint paint;
static NativeUiLayerTarget overlay;

// The production hook is the only place that recognizes a new page. The
// previous result is merely a cheap hint to avoid allocating on other pages.
static bool ordinary_page(void *renderer, graphicst *gps) {
    if (!renderer || renderer != g_native_help_layer.native_renderer ||
            !g_native_help_layer.renderer || !gps || !gps->screen ||
            !g_overlay.fortress_render_overlap() || !g_overlay.translation_enabled() ||
            !native_map_background_view(gps) ||
            g_native_map_mixed_grid || native_private_ui_write_active(gps) ||
            g_native_map_display_source.serial != g_native_map_frame_serial ||
            g_arena_translated_search_dirty || g_name_editor_search.creator ||
            g_native_editor_has_target.load(std::memory_order_acquire) ||
            g_native_settings_menu.open || g_map_preview_layer.ready ||
            g_native_dfhack_render_current_foreign.load(std::memory_order_acquire)) return false;
    // The HUD may have a top bar, notifications, a terrain hover and a
    // coordinate label. Editors, independent documents and modals stay native.
    for (const auto *layer : {&g_native_fortress_popup_layer, &g_native_help_layer,
            &g_native_resolution_layer, &g_native_info_layer, &g_native_character_layer,
            &g_native_stocks_layer, &g_native_display_layer, &g_native_petition_layer,
            &g_native_announcement_log_layer, &g_native_reports_layer, &g_native_squads_layer,
            &g_native_pause_layer, &g_native_worldgen_layer, &g_native_embark_civilization_layer,
            &g_native_petitions_layer, &g_native_designation_layer})
        if (layer->ready) return false;
    return native_fortress_map_hud_page();
}

static bool plugin_safe() noexcept {
    if ((g_native_dfhack_gpu_frame_ready &&
            g_native_dfhack_gpu_page_revision == native_dfhack_layer_page_revision()) ||
            g_native_dfhack_ime_positioned ||
            g_native_dfhack_render_retiring.load(std::memory_order_acquire) ||
            g_native_dfhack_render_current_foreign.load(std::memory_order_acquire)) return false;
    if (!GetModuleHandleW(L"dfhack.dll")) return true;
    // A missing callback queue probe is not proof that it is empty.
    return g_native_dfhack_render_thread_entry.installed && !native_dfhack_render_callbacks_pending();
}

static bool clear_target(NativeUiLayerSdlState &state, NativeUiLayerTarget &target,
        int width, int height) {
    auto *renderer = state.renderer;
    return target.prepare(renderer, width, height) && state.bind(target.texture, width, height) &&
        SDL_RenderSetLogicalSize(renderer, width, height) == 0 &&
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE) == 0 &&
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0) == 0 && SDL_RenderClear(renderer) == 0;
}

// The completed producer transaction owns the caption registries and private
// UI grids until our next request. Resolve them ONCE in that interval. Keep
// the original address identity for recognition, not for the concurrent pass.
// A transparent, premultiplied SDL target freezes all resulting foreground
// pixels in composition order; it belongs to SDL, not to the CPU frame pool.
// This avoids cloning the translation engine or exposing it to two writers.
static bool seal(Picture &p, const Picture *previous) {
    TranslationStateScope translation("汉化 · 固定本帧界面与前景");
    auto *sdl = p.sdl;
    auto &source = *p.frame.graphics();
    const int w = source.screen_pixel_x, h = source.screen_pixel_y;
    if (!sdl || SDL_GetRenderTarget(sdl) || !plugin_safe() ||
            p.serial != g_native_map_frame_serial || p.captures != Picture::Captions::current() ||
            p.page != native_dfhack_layer_page_revision() ||
            p.screen != native_current_viewscreen() || !native_fortress_map_hud_page() ||
            g_native_settings_menu.open || g_name_editor_search.creator ||
            g_arena_translated_search_dirty || g_native_editor_has_target.load(std::memory_order_acquire))
        return false;
    NativeUiLayerSdlState state(sdl);
    if (state.logical_width != w || state.logical_height != h ||
            !g_native_map_target.prepare(sdl, w, h) || !overlay.prepare(sdl, w, h))
        return false;

    // Use the last *submitted masked* UI as history. The viewport planes
    // come from the same slot. Gaps and ownership changes force a full pass.
    if (previous && !p.follows(*previous)) previous = nullptr;
    p.frame.bind_history(previous ? &previous->frame : nullptr);
    auto *receiver = native_pipeline_renderer_begin(p.owner, source,
        previous ? reinterpret_cast<const graphicst *>(previous->masked.view.data()) : nullptr);
    if (!receiver) return false;
    NativeDfhackDisplayOwnershipScope inputs(receiver);
    if (!inputs.valid()) return false;
    auto *logical = native_graphics();
    bind_native_map_display_frame(logical);
    if (reinterpret_cast<uintptr_t>(logical->screen) != p.original_grid ||
            reinterpret_cast<uintptr_t>(logical->screen_top) != p.original_top ||
            !native_map_background_view(logical) || logical->dimx != source.dimx ||
            logical->dimy != source.dimy || logical->screen_pixel_x != w ||
            logical->screen_pixel_y != h || logical->tile_pixel_x != source.tile_pixel_x ||
            logical->tile_pixel_y != source.tile_pixel_y ||
            logical->viewport_zoom_factor != source.viewport_zoom_factor ||
            logical->main_thread_requesting_reshape || logical->do_clean_tile_cache ||
            logical->do_post_init_texture_clear) return false;
    source.force_full_display_count = std::max(source.force_full_display_count,
        logical->force_full_display_count);
    struct Read {
        graphicst *previous = g_overlay.bind_render_graphics(native_graphics());
        bool drawing = g_drawing_overlay;
        ~Read() {
            g_overlay.bind_render_graphics(previous);
            g_drawing_overlay = drawing;
        }
    } read;
    NativeFortressMapHudDisplayScope hud;
    NativeWorldgenDisplayScope worldgen;
    bind_native_worldgen_display_frame(logical);
    if (!g_overlay.prepare_native_ui_input(p.masked, sdl) || !g_overlay.native_pipeline_ui_ready())
        return false;
    auto *masked = p.masked.graphics();
    // Keep the prepared planes, but base all other operands (especially
    // texblits, map refresh hints and stamps) on the owned picture.
    auto binding = NativeDfhackOutputBinding::capture(*masked);
    binding.refresh = source.screentexpos_refresh_buffer;
    binding.refresh_value = source.refresh_buffer_val;
    binding.force_full_display = source.force_full_display_count;
    binding.detach_map_output();
    native_copy_graphics_header(masked, source);
    binding.apply(*masked);

    SDL_Texture *glyphs = nullptr;
    if (p.frame.classic) {
        auto &layer = p.frame.classic_layer;
        layer.native_renderer = receiver;
        layer.renderer = sdl;
        if (!clear_target(state, g_native_map_glyph_target, w, h)) return false;
        NativeDfhackLayerDrawingScope drawing;
        native_ui_paint_grid(layer, sdl, {});
        glyphs = g_native_map_glyph_target.texture;
        // This same target is also used by the synchronous classic branch.
        g_native_map_glyph_target.frame_cache.invalidate();
    }
    if (!clear_target(state, overlay, w, h)) return false;
    SlowBoundaryTiming boundary("fortress foreground");
    native_compose_output(sdl, boundary, p.dfhack);
    state.restore();
    if (SDL_GetRenderTarget(sdl) != state.target) return false;
    paint = {receiver, sdl, &source, masked, overlay.texture, glyphs, p.serial, p.layout};
    return true;
}
} // namespace native_pipeline

static bool native_pipeline_before_request(void *renderer, flame::Counter *reason = nullptr) noexcept {
    using namespace native_pipeline;
    // Only the regular request carries a rejection forward to paint().
    // A failed speculative send does not make this draw synchronous.
    const auto decline = [reason](flame::Counter why) {
        if (reason) *reason = why;
        return false;
    };
    if (!g_pipeline_enabled.load(std::memory_order_acquire) || !renderer ||
            !g_overlay.translation_enabled() || !native_dfhack_display_inputs_active() ||
            translation_state_detail::depth) return decline(flame::Counter::SyncPrerequisite);
    {
        std::lock_guard lock(pool.mutex);
        if (pool.hint.owner != renderer) return decline(flame::Counter::SyncPage);
    }
    if (!plugin_safe()) return decline(flame::Counter::SyncPlugin);
    if (native_pipeline_renderer_select(renderer) == renderer &&
            !native_pipeline_renderer_ready(renderer)) return decline(flame::Counter::SyncResource);
    std::lock_guard lock(pool.mutex);
    if (pool.hint.owner != renderer) return decline(flame::Counter::SyncPage);
    if (pool.writing || pool.armed || !pool.available()) return decline(flame::Counter::SyncResource);
    pool.armed = renderer;
    pool.capture_after = {};
    return true;
}

// A fast synchronous render can finish long before the next graphics
// credit. Leave its native arrays pinned by the normal protocol instead of
// copying megabytes only to discard them. Never wait to reach this time.
static void native_pipeline_capture_after(double milliseconds) noexcept {
    if (milliseconds <= 0) return;
    auto &pool = native_pipeline::pool;
    std::lock_guard lock(pool.mutex);
    pool.capture_after = std::chrono::steady_clock::now() +
        std::chrono::milliseconds(static_cast<int64_t>(milliseconds));
}

static void native_pipeline_publish(void *renderer) noexcept {
    using namespace native_pipeline;
    if (!g_pipeline_enabled.load(std::memory_order_acquire)) return;
    Picture *slot = nullptr;
    Page current;
    auto *gps = native_graphics_owner();
    try {
        uintptr_t world = 0;
        if (ordinary_page(renderer, gps) &&
                native_history_copy(native_history_global(0x24ebb58), world) && world)
            current = {renderer, g_native_help_layer.renderer, native_current_viewscreen(), world,
                native_dfhack_layer_page_revision(), native_map_layout_signature(*gps),
                gps->dimx, gps->dimy, gps->screen_pixel_x, gps->screen_pixel_y};
    } catch (...) {}
    {
        std::lock_guard lock(pool.mutex);
        const auto prior = std::exchange(pool.hint, current);
        const auto *requested = std::exchange(pool.armed, nullptr);
        pool.ready = nullptr;
        if (!current.screen || prior != current || requested != renderer || pool.writing ||
                std::chrono::steady_clock::now() < pool.capture_after) return;
        slot = pool.available();
        if (!slot) return;
        pool.writing = slot;
        slot->generation = pool.generation;
    }
    bool complete = false;
    try {
        flame::Scope capture("汉化 · 发布独立堡垒画面");
        static_cast<Page &>(*slot) = current;
        slot->original_grid = reinterpret_cast<uintptr_t>(gps->screen);
        slot->original_top = reinterpret_cast<uintptr_t>(gps->screen_top);
        slot->serial = g_native_map_frame_serial;
        slot->captures = Picture::Captions::current();
        slot->dfhack = native_dfhack_published_frame();
        const auto &layer = slot->dfhack;
        const bool isolated = !layer ? !native_dfhack_render_capture_enabled() :
            (layer->ready && layer->graphics &&
            layer->page_revision == slot->page && !layer->text_cursor &&
            layer->realms_popups.empty() && layer->dimx == gps->dimx && layer->dimy == gps->dimy);
        complete = slot->screen && isolated && slot->frame.capture(*gps);
    } catch (...) {}
    {
        std::lock_guard lock(pool.mutex);
        pool.writing = nullptr;
        if (complete && pool.generation == slot->generation &&
                g_pipeline_enabled.load(std::memory_order_acquire)) pool.ready = slot;
    }
}

static bool native_pipeline_acquire(void *renderer) noexcept {
    using namespace native_pipeline;
    flame::RenderScope acquire(flame::Phase::Acquire);
    Picture *slot, *previous;
    {
        std::lock_guard lock(pool.mutex);
        if (pool.drawing || !pool.ready || pool.ready->owner != renderer ||
                pool.ready->generation != pool.generation ||
                !g_pipeline_enabled.load(std::memory_order_acquire)) return false;
        previous = pool.baseline;
        pool.drawing = slot = std::exchange(pool.ready, nullptr);
    }
    try {
        if (seal(*slot, previous)) return true;
    } catch (...) { /* No send has occurred: native inputs are still intact. */ }
    native_pipeline_renderer_end();
    slot->frame.release_history();
    slot->dfhack.reset();
    slot->frame.classic_layer.native_renderer = nullptr;
    slot->frame.classic_layer.renderer = nullptr;
    std::lock_guard lock(pool.mutex);
    pool.drawing = nullptr;
    return false;
}

static void native_pipeline_draw(void *renderer) {
    using namespace native_pipeline;
    if (!paint.receiver || native_pipeline_renderer_select(renderer) != paint.receiver) return;
    struct Binding {
        NativePipelinePaint *previous = std::exchange(g_pipeline_paint, &paint);
        graphicst *view = std::exchange(g_native_graphics_read_view, paint.source);
        graphicst *selector = native_dfhack_display_inputs_select(paint.source);
        bool drawing = std::exchange(g_drawing_overlay, true);
        ~Binding() {
            g_drawing_overlay = drawing;
            native_dfhack_display_inputs_select(selector);
            g_native_graphics_read_view = view;
            g_pipeline_paint = previous;
        }
    } binding;
    native_pipeline_native_draw(paint.receiver);
}

bool NativePipelinePaint::composite(SDL_Renderer *renderer) noexcept {
    if (renderer != sdl || !ui_drawn || failed || submitted || !overlay) return false;
    NativeUiLayerSdlState state(renderer);
    const SDL_Rect dst{0, 0, source->screen_pixel_x, source->screen_pixel_y};
    return state.bind_composite(dst.w, dst.h) &&
        SDL_RenderCopy(renderer, overlay, nullptr, &dst) == 0;
}

static void native_pipeline_release() noexcept {
    using namespace native_pipeline;
    native_pipeline_renderer_end();
    g_native_dfhack_render_read_ready = false;
    auto *p = pool.drawing;
    p->frame.release_history();
    p->frame.classic_layer.native_renderer = nullptr;
    p->frame.classic_layer.renderer = nullptr;
    // The GPU target owns the foreground pixels now. Do not retain a plugin
    // frame for the lifetime of an unrelated differential baseline.
    p->dfhack.reset();
    {
        std::lock_guard lock(pool.mutex);
        pool.drawing = nullptr;
        if (paint.submitted && p->generation == pool.generation) pool.baseline = p;
        else {
            pool.baseline = nullptr;
            native_pipeline_needs_redraw = true;
            native_pipeline_schedule_interrupt();
        }
    }
    paint = {};
}

static void native_pipeline_invalidate() noexcept {
    using namespace native_pipeline;
    std::shared_ptr<const NativeDfhackLayerStorage> retired;
    std::lock_guard lock(pool.mutex);
    ++pool.generation;
    pool.armed = nullptr;
    if (pool.ready) retired = std::move(pool.ready->dfhack);
    pool.ready = nullptr;
    // A reentrant invalidation must not release a pinned baseline. The
    // generation mismatch retires it in release(), after unbinding.
    if (pool.baseline || pool.drawing) native_pipeline_needs_redraw = true;
    if (!pool.drawing) pool.baseline = nullptr;
}

static bool native_pipeline_busy() noexcept {
    auto &pool = native_pipeline::pool;
    std::lock_guard lock(pool.mutex);
    return pool.drawing || pool.writing;
}

static void native_pipeline_stop() noexcept {
    g_pipeline_enabled.store(false, std::memory_order_release);
    native_pipeline_schedule_interrupt();
}

static void native_pipeline_reset_resources() noexcept {
    using namespace native_pipeline;
    native_pipeline_schedule_interrupt();
    native_pipeline_invalidate();
    {
        std::lock_guard lock(pool.mutex);
        pool.hint = {};
    }
    native_pipeline_needs_redraw = true;
    if (!native_pipeline_busy()) overlay.release();
}

static void native_pipeline_event(const SDL_Event &event) noexcept {
    const auto type = event.type;
    if (type == SDL_QUIT || type == SDL_WINDOWEVENT ||
            (type >= SDL_KEYDOWN && type <= SDL_MOUSEWHEEL) ||
            (type >= SDL_JOYAXISMOTION && type <= SDL_MULTIGESTURE) ||
            type == SDL_RENDER_TARGETS_RESET || type == SDL_RENDER_DEVICE_RESET) {
        native_pipeline_schedule_interrupt();
        native_pipeline_invalidate();
    }
}
