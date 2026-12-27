// Only the SDL coordinator has a selected frame. This binding spans the
// native display / render pair, never async_wait or event processing.
struct NativePipelinePaint {
    void *receiver = nullptr;
    SDL_Renderer *sdl = nullptr;
    graphicst *source = nullptr, *masked = nullptr;
    SDL_Texture *overlay = nullptr, *glyphs = nullptr;
    uint64_t serial = 0, layout = 0;
    bool ui_drawn = false, failed = false, submitted = false;
    bool composite(SDL_Renderer *renderer) noexcept;
};
static thread_local NativePipelinePaint *g_pipeline_paint = nullptr;

static bool install_native_pipeline_schedule();
static void uninstall_native_pipeline_schedule();
static bool native_pipeline_schedule_active();
static void native_pipeline_schedule_interrupt() noexcept;
static void native_pipeline_native_draw(void *renderer);
static void native_pipeline_produced() noexcept;
static void native_pipeline_step() noexcept;
static std::atomic_bool g_pipeline_enabled{false};
static void native_pipeline_publish(void *renderer) noexcept;
static void native_pipeline_reset_resources() noexcept;
static void native_pipeline_stop() noexcept;
static bool native_pipeline_busy() noexcept;
static std::atomic_bool native_pipeline_needs_redraw{false};
