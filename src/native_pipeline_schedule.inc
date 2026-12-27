// SDL remains the sole consumer of async_frombox. Leave do_frame's simulation
// budget (including inc), resource maintenance and the outer input loop intact.
// Each replacement below starts at a call, with the native Win64 shadow space.
namespace native_pipeline_schedule {
using Bytes = unsigned char;
struct Command { int32_t kind, value; };
using Send = void (*)(void *, const Command *);
using Wait = void (*)(void *);
using Draw = void (*)(void *);
static NativeCallHook calls;
static Send send_command;
static Wait async_wait;
static Draw display;
static const int32_t *running;
static std::atomic<const uint8_t *> render_flag{nullptr};
static std::atomic_bool intent{false}, produced{false};
static std::atomic<uint64_t> interrupt{0};

// These are SDL-owned scalars. Never access async_frames, a native deque, its
// semaphore, or the producer's rendering flags here.
struct Enabler {
    Bytes *address = nullptr;
    template<class T> T read(size_t offset) const {
        T value;
        std::memcpy(&value, address + offset, sizeof(value));
        return value;
    }
    void *renderer() const { return read<void *>(0x38); }
    float rate() const { return read<float>(0xac); }
    Uint32 tick() const { return read<Uint32>(0xb4); }
    float graphics() const { return read<float>(0xbc); }
    void graphics(float value) const { std::memcpy(address + 0xbc, &value, sizeof(value)); }
    bool rebuilding() const { return read<uint8_t>(0x310) != 0; }
    void send_render() const {
        const Command command{2, 0};
        send_command(address + 0xc8, &command);
    }
};

// A graphics credit is spent on send, never on receipt or presentation.
// Native do_frame debits its own field after display, so while pacing we feed
// that branch a single dispatch ticket, not the authoritative balance. A
// completed prefetch gets a delivery ticket even when no new credit is due.
struct GraphicsClock {
    bool active = false;
    Uint32 sampled = 0;
    double balance = 0;

    void advance(Uint32 now, float rate) {
        const auto elapsed = std::min<Uint32>(now - sampled, 1000);
        sampled = now;
        balance += elapsed * static_cast<double>(rate) / 1000;
        if (balance >= 2) balance = 1 + (balance - std::floor(balance));
    }
    bool due() const { return balance >= 1; }
    // Allow up to 3 ms for binding/preparing N, never for issuing N+1.
    // At high refresh rates this window is at most 15% of one period.
    bool prepare(float rate) const { return balance + std::min(0.15, rate * 0.003) >= 1; }
    void spend() { balance -= 1; }
    void restore(Enabler owner) {
        // Rounding a value just below 1 up to 1 would create an early send.
        owner.graphics(due() ? static_cast<float>(balance) :
            std::min(std::nextafter(1.f, 0.f), static_cast<float>(balance)));
        active = false;
    }
};

// Never transfer a request between invocations of do_frame; only an already
// acknowledged, actually produced result may survive the outer event loop.
struct Scheduler {
    Enabler owner;
    GraphicsClock clock;
    void *renderer = nullptr;
    uint64_t epoch = 0, synchronized = UINT64_MAX;
    bool ready = false, fresh = false, capture = false, in_flight = false;
    flame::Counter rejection = flame::Counter::SyncPrerequisite;
    bool current() const {
        return epoch == interrupt.load(std::memory_order_acquire) &&
            renderer == owner.renderer() && !owner.rebuilding();
    }
};
static Scheduler s;
static bool live() {
    return *running != 0 && !g_native_process_exiting.load(std::memory_order_acquire);
}
static bool input_pending() {
    // Only peek: dispatch, text input, zoom and the pause handshake belong to
    // the native event loop. Held keys/buttons cover autorepeat and dragging.
    if (SDL_HasEvents(SDL_QUIT, SDL_MOUSEWHEEL) ||
            SDL_HasEvents(SDL_JOYAXISMOTION, SDL_MULTIGESTURE) ||
            SDL_HasEvents(SDL_RENDER_TARGETS_RESET, SDL_RENDER_DEVICE_RESET) ||
            SDL_GetMouseState(nullptr, nullptr)) return true;
    int count = 0;
    const auto *keys = SDL_GetKeyboardState(&count);
    return keys && std::any_of(keys, keys + count, [](Uint8 key) { return key != 0; });
}

static void pause(void *box, const Command *command) {
    NativeInputCallbackScope callback;
    // Any previous speculative send has already been drained in paint().
    // Invalidate its result before the first zoom/event/pointer update.
    native_pipeline_schedule_interrupt();
    if (s.ready) {
        s.ready = false;
        native_pipeline_invalidate();
    }
    send_command(box, command);
}

static void pause_wait(void *owner) {
    NativeInputCallbackScope callback;
    // The pause handshake shares async_wait, not the render ticket state.
    flame::RenderScope wait(flame::Phase::PauseWait);
    async_wait(owner);
}

// Second SDL_GetTicks in do_frame, immediately after inc and before the
// graphics branch. Native last_tick and all simulation fields stay untouched.
static Uint32 dispatch(Bytes *owner) {
    NativeInputCallbackScope callback;
    flame::count(flame::Counter::Dispatch);
    // A rebuild can skip both paint and the delay call when native graphics
    // debt is high. No earlier request survives to claim this dispatch.
    if (std::exchange(s.capture, false)) native_pipeline_invalidate();
    s.owner = {owner};
    const auto now = SDL_GetTicks();
    if (s.clock.active) {
        s.clock.advance(now, s.owner.rate());
        if (!live() || !s.current() || input_pending()) {
            if (std::exchange(s.ready, false)) native_pipeline_invalidate();
            s.clock.restore(s.owner);
        } else {
            // Zero means no ticket. Native branches directly to delay()
            // which consults the authoritative (fractional) balance.
            s.owner.graphics(s.ready || s.clock.due() ? 1.f : 0.f);
        }
    }
    return now;
}

static bool receive(flame::Phase phase) {
    // Native wait handles control messages (including replies, resize,
    // texture reset and FPS changes), and returns on either complete or quit.
    // No translation lock, layer binding or slot is held at this point.
    {
        flame::RenderScope wait(phase);
        async_wait(s.owner.address);
    }
    s.in_flight = false;
    return live();
}
static void send() {
    if (s.clock.active) s.clock.spend();
    produced.store(false, std::memory_order_release);
    s.in_flight = true;
    s.owner.send_render();
}

// Replaces the adjacent render + async_wait pair. No other command can
// consume this unnumbered complete. A false return bypasses display on quit.
static bool request(Bytes *owner) {
    NativeInputCallbackScope callback;
    flame::RenderScope schedule(flame::Phase::Request);
    s.owner = {owner};
    if (!*running) return false;
    if (g_native_process_exiting.load(std::memory_order_acquire)) {
        // The logic thread signals shutdown just *before* posting quit. Do
        // not send work to it, but let the native consumer clear its outer
        // loop flag. Otherwise skipping wait here would strand quit forever.
        flame::RenderScope wait(flame::Phase::RequestWait);
        async_wait(owner);
        return false;
    }
    if (std::exchange(s.ready, false)) {
        flame::count(flame::Counter::Reuse);
        s.fresh = s.capture = true;
        return true;
    }
    s.epoch = interrupt.load(std::memory_order_acquire);
    s.renderer = s.owner.renderer();
    if (s.owner.rebuilding()) {
        s.rejection = flame::Counter::SyncRebuild;
        s.capture = false;
    } else if (input_pending()) {
        s.rejection = flame::Counter::SyncInput;
        s.capture = false;
    } else {
        s.capture = native_pipeline_before_request(s.renderer, &s.rejection);
    }
    const bool paced = s.capture && s.synchronized == s.epoch && s.current();
    if (paced && !s.clock.active) {
        s.clock = {true, s.owner.tick(), s.owner.graphics()};
        s.clock.advance(SDL_GetTicks(), s.owner.rate());
    } else if (!paced && s.clock.active) {
        // Restore the unspent fraction for the original debit and delay.
        s.clock.restore(s.owner);
    }
    // Only first (non-speculative) requests may skip an early copy. A
    // prefetch always takes the complete path irrespective of its duration.
    const auto rate = s.owner.rate();
    if (paced && rate >= 1 && s.clock.balance < 2)
        native_pipeline_capture_after((2 - s.clock.balance) * 1000 / rate - 3);
    intent.exchange(false, std::memory_order_acq_rel);
    send();
    flame::count(flame::Counter::Request);
    if (!receive(flame::Phase::RequestWait)) return false;
    s.fresh = produced.load(std::memory_order_acquire);
    return true;
}

// The original renderer has already run tidy_tile_cache. The only calls
// covered here are display() and renderer::render() (including Present).
static void paint(void *renderer) {
    NativeInputCallbackScope callback;
    if (!live()) return;
    // Count only the first failed gate, and only when paint actually runs.
    // An intervening resize may have bypassed paint for an earlier request.
    std::optional<flame::Counter> fallback;
    if (!s.capture) fallback = s.rejection;
    else if (!s.fresh) fallback = flame::Counter::SyncEmpty;
    else if (!s.clock.active || !s.current() || s.synchronized != s.epoch)
        fallback = flame::Counter::SyncUnstable;
    else if (input_pending()) fallback = flame::Counter::SyncInput;
    s.capture = false;
    if (!fallback) {
        s.clock.advance(SDL_GetTicks(), s.owner.rate());
        if (!s.clock.prepare(s.owner.rate())) fallback = flame::Counter::SyncPacing;
        else if (!native_pipeline_acquire(renderer)) fallback = flame::Counter::SyncAcquire;
    }
    if (fallback) {
        native_pipeline_invalidate();
        flame::count(flame::Counter::Synchronous);
        flame::count(*fallback);
        native_pipeline_native_draw(renderer);
        if (s.fresh && s.current()) s.synchronized = s.epoch;
        return;
    }

    // Preparation may itself have overlapped a completed simulation step.
    // Take the intention only at the send boundary, never for inc alone.
    s.clock.advance(SDL_GetTicks(), s.owner.rate());
    if (s.clock.due() && live() && s.current() && !input_pending() &&
            intent.load(std::memory_order_acquire) &&
            native_pipeline_before_request(renderer) && s.current() &&
            intent.exchange(false, std::memory_order_acq_rel)) {
        send();
        flame::count(flame::Counter::Prefetch);
    }
    flame::count(flame::Counter::Isolated);
    try { native_pipeline_draw(renderer); }
    catch (...) { native_pipeline_schedule_interrupt(); }
    native_pipeline_release();
    if (!s.in_flight) {
        if (!s.current()) native_pipeline_invalidate();
        return;
    }
    // This wait normally belongs to the NEXT Present interval. Do not keep
    // a profiling scope open across native_pipeline_draw or SDL submission.
    if (!receive(flame::Phase::PrefetchWait)) return;
    // An empty completion must not create a delivery ticket or a submission.
    s.ready = produced.load(std::memory_order_acquire) && s.current();
    if (!s.ready) native_pipeline_invalidate();
}

static void sleep_for_frame(Uint32 ms, flame::Phase phase) {
    flame::count(flame::Counter::DelayCalls);
    flame::count(flame::Counter::DelayMs, ms);
    flame::RenderScope sleep(phase);
    SDL_Delay(ms);
}

static void delay(Uint32 original) {
    NativeInputCallbackScope callback;
    if (!live()) return;
    // must_do_render_things_before_display can bypass paint() altogether.
    if (std::exchange(s.capture, false)) native_pipeline_invalidate();
    if (!s.clock.active) { sleep_for_frame(original, flame::Phase::NativeDelay); return; }
    const auto rate = s.owner.rate();
    s.clock.advance(SDL_GetTicks(), rate);
    if (!s.ready && !s.clock.due() && rate > 0)
        sleep_for_frame(static_cast<Uint32>(std::ceil((1 - s.clock.balance) * 1000 / rate)),
            flame::Phase::PacedDelay);
}
} // namespace native_pipeline_schedule

static void native_pipeline_schedule_interrupt() noexcept {
    native_pipeline_schedule::interrupt.fetch_add(1, std::memory_order_release);
}
static void native_pipeline_step() noexcept {
    // Only the successful simulation tick examines the render bit. Native
    // code between its return and the next command updates counters, not
    // this bit. No intent is inferred from SDL allocating an inc budget.
    const auto *flag = native_pipeline_schedule::render_flag.load(std::memory_order_acquire);
    if (flag && (*flag & 1))
        native_pipeline_schedule::intent.store(true, std::memory_order_release);
}
static void native_pipeline_produced() noexcept {
    native_pipeline_schedule::intent.store(false, std::memory_order_release);
    native_pipeline_schedule::produced.store(true, std::memory_order_release);
}
static void native_pipeline_native_draw(void *renderer) {
    native_pipeline_schedule::display(renderer);
    void **methods = nullptr;
    std::memcpy(&methods, renderer, sizeof(methods));
    reinterpret_cast<native_pipeline_schedule::Draw>(methods[13])(renderer);
}

namespace native_pipeline_schedule {
constexpr const char *label = "Native fortress frame scheduling";

static bool install() {
    if (calls.installed) return flush_native_code_patches(calls.patches, label);
    const auto base = native_history_profile_base();
    const auto anchor = native_pe_address(base, 0x8e3a10); // renderer::display
    if (!anchor || !g_native_dfhack_display_inputs.renderer_cache_bound ||
            !g_native_mouse_click_hook.installed || !g_native_help_frame_hook.installed ||
            !g_native_help_producer_hook.installed ||
            !g_native_dfhack_graphics_display_entry.installed) return false;

    // Both local PE images share the following code layout *relative to
    // display*, but not the RVAs, imports, channel functions or globals.
    // Resolve every external edge from its instruction. Unknown layouts
    // retain the entire original protocol; no subset is installed.
    const auto matches = [](uintptr_t address, std::initializer_list<Bytes> bytes) {
        std::array<Bytes, 32> actual;
        return bytes.size() <= actual.size() &&
            native_history_copy_bytes(address, actual.data(), bytes.size()) &&
            std::equal(bytes.begin(), bytes.end(), actual.begin());
    };
    const auto relative = [](uintptr_t address, int offset, int length) -> uintptr_t {
        int32_t displacement;
        return native_history_copy(address + offset, displacement)
            ? address + length + displacement : 0;
    };
    const auto callee = [&](uintptr_t offset) -> uintptr_t {
        return matches(anchor + offset, {0xe8}) ? relative(anchor + offset, 1, 5) : 0;
    };
    const auto post = callee(0x238c);
    const auto wait = callee(0x2394);
    if (!post || !wait || post != callee(0x2356) || wait != anchor + 0x1cb0 ||
            callee(0x213b) != native_pe_address(base, 0x8e4e60) ||
            callee(0x2140) != native_pe_address(base, 0xadb420) ||
            !matches(post, {0x48,0x89,0x5c,0x24,0x08,0x48,0x89,0x6c,0x24,0x10}) ||
            !matches(wait, {0x40,0x57,0x48,0x83,0xec,0x50,0x83,0x3d}) ||
            !matches(anchor + 0x212b, {0xf6,0x05}) ||
            !matches(anchor + 0x2131, {0x01,0x74,0x52}) ||
            !matches(anchor + 0x2145, {0x83,0x25}) ||
            !matches(anchor + 0x2378, {0x48,0x8d,0x54,0x24,0x60,0xc7,0x44,0x24,0x60,
                0x02,0,0,0,0x48,0x8d,0x8f,0xc8,0,0,0}) ||
            !matches(anchor + 0x2391, {0x48,0x8b,0xcf}) ||
            !matches(anchor + 0x23cc, {0x44,0x38,0xa7,0x10,0x03,0,0,0x0f,0x85,0x2b,0x01,0,0}) ||
            !matches(anchor + 0x2504, {0xf3,0x0f,0x10,0x87,0xbc,0,0,0,0xff,0x87,
                0x84,0x03,0,0,0xf3,0x0f,0x5c,0xc6,0xf3,0x0f,0x11,0x87,0xbc,0,0,0})) return false;
    const auto flag = relative(anchor + 0x212b, 2, 7);
    const auto loop = relative(wait + 6, 2, 7);
    if (!flag || !loop || flag != relative(anchor + 0x2145, 2, 7) ||
            loop != relative(wait + 0x1fa, 2, 10)) return false;

    std::vector<NativeCall> edges;
    const auto imported = [&](uintptr_t offset, const char *name, const void *replacement,
                              std::vector<Bytes> prefix = {}) {
        const auto site = anchor + offset;
        const auto dll = GetModuleHandleW(L"SDL2.dll");
        FARPROC target = nullptr;
        std::vector<Bytes> bytes(6);
        if (!dll || !native_history_copy_bytes(site, bytes.data(), bytes.size()) ||
                bytes[0] != 0xff || bytes[1] != 0x15 ||
                !native_history_copy(relative(site, 2, 6), target) ||
                !target || target != GetProcAddress(dll, name)) return false;
        edges.push_back({site - base, 0, replacement, std::move(prefix), std::move(bytes)});
        return true;
    };
    if (!imported(0x235b, "SDL_GetTicks", reinterpret_cast<const void *>(&dispatch),
                {0x48,0x8b,0xcf}) || // rcx = rdi (enabler)
            !imported(0x25b6, "SDL_Delay", reinterpret_cast<const void *>(&delay))) return false;
    const auto origin = anchor - base;
    // The native pair is exactly call send; mov rcx,rdi; call async_wait.
    // On quit, test al; jz to the same post-display path as pending resize.
    std::vector<Bytes> pair(13);
    if (!native_history_copy_bytes(anchor + 0x238c, pair.data(), pair.size())) return false;
    edges.push_back({origin + 0x238c, 0, reinterpret_cast<const void *>(&request),
        {0x48,0x8b,0xcf}, std::move(pair), {0x84,0xc0,0x0f,0x84,0x6b,0x01,0,0}});
    edges.push_back({origin + 0x24f5, 0, reinterpret_cast<const void *>(&paint), {},
        {0xe8,0x06,0xdb,0xff,0xff,0x48,0x8b,0x4f,0x38,0x48,0x8b,0x01,0xff,0x50,0x68}});
    // Zoom, event dispatch and pointer-coordinate changes each issue pause.
    for (const uintptr_t site : {0x2711, 0x2773, 0x2b0a}) {
        if (callee(site + 8) != wait) return false;
        edges.push_back({origin + site, post - base, reinterpret_cast<const void *>(&pause)});
        edges.push_back({origin + site + 8, wait - base, reinterpret_cast<const void *>(&pause_wait)});
    }
    running = reinterpret_cast<const int32_t *>(loop);
    render_flag.store(reinterpret_cast<const uint8_t *>(flag), std::memory_order_release);
    send_command = reinterpret_cast<Send>(post);
    async_wait = reinterpret_cast<Wait>(wait);
    display = reinterpret_cast<Draw>(anchor);
    return calls.install(base, edges, label);
}
} // namespace native_pipeline_schedule

static bool install_native_pipeline_schedule() {
    return native_pipeline_schedule::install();
}
static bool native_pipeline_schedule_active() {
    return native_pipeline_schedule::calls.active();
}
static void uninstall_native_pipeline_schedule() {
    namespace schedule = native_pipeline_schedule;
    native_pipeline_schedule_interrupt();
    schedule::render_flag.store(nullptr, std::memory_order_release);
    auto &hook = schedule::calls;
    if (!hook.active() || schedule::s.in_flight) return;
    if (hook.installed && !write_native_code_patches(
            hook.patches, false, schedule::label, &hook.installed)) return;
    if (!native_callbacks_idle()) return;
    native_pipeline_invalidate();
    schedule::s = {};
    schedule::intent.store(false, std::memory_order_release);
    hook.uninstall(schedule::label);
}
