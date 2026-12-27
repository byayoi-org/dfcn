// Included inside dfcn. Only the sampler touches the histograms and files.
// Present timestamps delimit real frames, independently of the sampling rate.
namespace flame {
using Clock = std::chrono::steady_clock;
using Milliseconds = std::chrono::duration<double, std::milli>;
constexpr unsigned interval_ms = 4;
constexpr auto window_length = std::chrono::seconds(10);
static std::atomic<uint64_t> frame_serial{0};

// Only coarse frame boundaries and targeted refresh steps read the clock. The outer phase
// pauses while a child runs, so one Present interval is counted exactly once.
// Ordinary sample scopes (including per-tile SDL calls) stay clock-free.
enum class Phase : unsigned {
    BeforeDisplay, AfterDisplay, DisplayLock, Display, GameDisplay, MapComposite, Ui, GameUi,
    PresentLock, Present, HookMaintenance, Layer, Ime, CallbackHost, Callbacks, Submit,
    Request, RequestWait, PrefetchWait, PauseWait, NativeDelay, PacedDelay, Acquire, Event,
    UiCache, UiMatch, UiLayout, Character, CharacterMatch, Count
};
static constexpr std::array<const char *, static_cast<unsigned>(Phase::Count)> phase_names{
    "首次 display 前 · 未拆分（含未调用 display）", "display 返回后 · 未拆分",
    "获取翻译锁 · display", "共用 · display 入口与收尾", "原版渲染 · display", "汉化 · 地图图层合成",
    "共用 · UI 绘制准备与收尾", "原版渲染 · update_all", "获取翻译锁 · Present", "共用 · Present 合成与准备",
    "汉化 · DFHack 挂钩维护", "汉化 · DFHack 图层合成", "汉化 · DFHack 输入法",
    "汉化 · DFHack 渲染回调接入", "DFHack · 渲染线程回调", "SDL_RenderPresent",
    "共用 · 画面请求与调度", "原版 · 常规回执 async_wait", "原版 · 预取回执 async_wait",
    "原版 · 暂停握手 async_wait",
    "SDL_Delay · 原版限帧", "SDL_Delay · 重叠调度限帧", "汉化 · 独立画面绑定与前景准备",
    "汉化 · SDL 事件回调", "汉化 · 主界面缓存查找与恢复", "汉化 · 主界面重新匹配",
    "汉化 · 主界面布局", "汉化 · 角色图层绘制与布局", "汉化 · 角色图层匹配"
};
static constexpr const char *phase_name(Phase phase) {
    return phase_names[static_cast<unsigned>(phase)];
}
enum class Counter : unsigned {
    Dispatch, Request, Prefetch, Reuse, Synchronous, Isolated, DelayCalls, DelayMs,
    SyncRebuild, SyncInput, SyncPrerequisite, SyncPage, SyncPlugin, SyncResource,
    SyncEmpty, SyncUnstable, SyncPacing, SyncAcquire, Count
};
using Counters = std::array<uint64_t, static_cast<unsigned>(Counter::Count)>;
using PhaseTimes = std::array<Clock::duration, phase_names.size()>;
static double cpu_seconds(bool thread);

// Retain exclusive intervals, not an enclosing wait's full lifetime: message
// processing can itself enter another timed phase. Carry them with the Present
// stamp so a dropped frame cannot contribute any orphaned intervals.
struct RenderSlice {
    Clock::time_point begin, end;
    double cpu;
    Phase phase;
};
struct FrameSlices {
    std::array<RenderSlice, 24> entries{};
    unsigned size = 0, dropped = 0;
};
struct TimedSlice {
    RenderSlice slice;
    size_t frame;
};
static bool track_slice(Phase phase) noexcept {
    return phase == Phase::RequestWait || phase == Phase::PrefetchWait ||
           phase == Phase::PauseWait || phase == Phase::GameDisplay;
}
struct RenderTimeline {
    uint64_t serial = 0;
    Clock::time_point since{};
    Phase phase = Phase::BeforeDisplay;
    PhaseTimes elapsed{};
    Counters counters{};
    FrameSlices slices{};
    double cpu_since = -1;

    void change(Phase next, Clock::time_point now) noexcept {
        elapsed[static_cast<unsigned>(phase)] += now - since;
        if (track_slice(phase) || track_slice(next)) {
            const double cpu = cpu_seconds(true);
            if (track_slice(phase) && now > since) {
                if (slices.size < slices.entries.size())
                    slices.entries[slices.size++] = {since, now,
                        cpu_since < 0 || cpu < cpu_since ? -1 : 1000 * (cpu - cpu_since), phase};
                else ++slices.dropped;
            }
            cpu_since = cpu;
        }
        since = now;
        phase = next;
    }
};
static thread_local RenderTimeline timeline;
static std::atomic<uint64_t> displayed_serial{0};

static void count(Counter key, uint64_t amount = 1) noexcept {
    if (enabled.load(std::memory_order_relaxed) && timeline.serial)
        timeline.counters[static_cast<unsigned>(key)] += amount;
}

class RenderPhase {
    uint64_t serial_ = 0;
    Phase previous_{};
public:
    explicit RenderPhase(Phase phase) noexcept {
        if (!enabled.load(std::memory_order_relaxed) || !timeline.serial) return;
        serial_ = timeline.serial;
        previous_ = timeline.phase;
        if (phase == Phase::Display && previous_ == Phase::BeforeDisplay)
            previous_ = Phase::AfterDisplay;
        timeline.change(phase, Clock::now());
    }
    void stop() noexcept {
        // A completed Present, even one dropped by the queue, starts a new
        // timeline. Never resume a phase from the preceding interval.
        if (!serial_ || serial_ != timeline.serial) return;
        if (timeline.phase == Phase::Display && previous_ == Phase::AfterDisplay)
            displayed_serial.store(serial_, std::memory_order_relaxed);
        timeline.change(previous_, Clock::now());
        serial_ = 0;
    }
    ~RenderPhase() { stop(); }
    RenderPhase(const RenderPhase &) = delete;
    RenderPhase &operator=(const RenderPhase &) = delete;
};
struct RenderScope {
    RenderPhase phase;
    Scope sample;
    explicit RenderScope(Phase id) noexcept : phase(id), sample(phase_name(id)) {}
};

// A private timer avoids changing the resolution of system/game timers.
struct SampleTimer {
#if defined(_WIN32) && defined(CREATE_WAITABLE_TIMER_HIGH_RESOLUTION)
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_MODIFY_STATE | SYNCHRONIZE);
    ~SampleTimer() { if (timer) CloseHandle(timer); }
#endif
    void wait(unsigned ms) {
#if defined(_WIN32) && defined(CREATE_WAITABLE_TIMER_HIGH_RESOLUTION)
        LARGE_INTEGER due{};
        due.QuadPart = -10000LL * ms;
        if (timer && SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE) &&
                WaitForSingleObject(timer, ms + 50) == WAIT_OBJECT_0) return;
#endif
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }
};

static double cpu_seconds(bool thread = false) {
#ifdef _WIN32
    FILETIME created, exited, kernel, user;
    const auto ok = thread ? GetThreadTimes(GetCurrentThread(), &created, &exited, &kernel, &user)
                           : GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user);
    if (!ok) return -1;
    auto ticks = [](FILETIME t) {
        return (uint64_t(t.dwHighDateTime) << 32) | t.dwLowDateTime;
    };
    return double(ticks(kernel) + ticks(user)) / 10000000.0;
#else
    timespec time{};
    if (clock_gettime(thread ? CLOCK_THREAD_CPUTIME_ID : CLOCK_PROCESS_CPUTIME_ID, &time) != 0) return -1;
    return double(time.tv_sec) + double(time.tv_nsec) / 1e9;
#endif
}

// Never pass translated text or input to the report. Source locations supply
// static function signatures; trim return types and arguments.
static std::string display_label(std::string_view name) {
    if (const auto args = name.find('('); args != name.npos) {
        name = name.substr(0, args);
        name.remove_prefix(name.rfind(' ') + 1);
        if (name.starts_with("dfcn::")) name.remove_prefix(6);
    }
    std::string result;
    for (const unsigned char ch : name) {
        if (ch == '<') result += "\\u003c";
        else if (ch == '>') result += "\\u003e";
        else if (ch == '"' || ch == '\\') { result += '\\'; result += ch; }
        else if (ch >= 32) result += ch;
    }
    return result.empty() ? "匿名作用域" : result;
}

#include "flamegraph_refresh.inc"
#include "flamegraph_producer.inc"

struct Stamp {
    Clock::time_point at;
    unsigned thread;
    uint64_t serial;
    double thread_cpu, process_cpu;
    PhaseTimes elapsed;
    Counters counters;
    FrameSlices slices;
};

class Window {
    // Index zero in each key identifies the thread, not a stack frame.
    using Key = std::vector<unsigned>;
    struct Weight {
        uint64_t all = 0, slow = 0, worst = 0, pending = 0;
    };
    std::map<Key, Weight> histogram_;
    // Concurrent work is context, not a child of the render thread's stack.
    std::map<unsigned, Weight> contexts_;
    std::map<std::tuple<unsigned, unsigned, unsigned>, Weight> concurrent_;
    struct PhaseStats {
        double total = 0, slow = 0, worst = 0, peak = 0, slow_peak = 0;
    };
    std::array<PhaseStats, phase_names.size()> phases_{};
    std::vector<Weight *> touched_, previous_worst_;
    std::unordered_map<const char *, unsigned> indices_;
    std::vector<const char *> names_;
    std::array<Key, slots.size() + 1> snapshots_;
    Clock::time_point started_;
    double cpu_start_, render_cpu_start_;
    struct Budget {
        double process = 0, render = 0;
        Counters counters{};
        void add(const Stamp &from, const Stamp &to) {
            const auto accumulate = [](double &ms, double start, double end) {
                if (start < 0 || end < start) ms = -1;
                else if (ms >= 0) ms += 1000 * (end - start);
            };
            accumulate(process, from.process_cpu, to.process_cpu);
            accumulate(render, from.thread_cpu, to.thread_cpu);
            for (size_t i = 0; i < counters.size(); ++i) counters[i] += to.counters[i];
        }
    };
    std::array<Budget, 3> budgets_{};
    std::vector<double> frames_;
    std::vector<FrameSpan> spans_;
    std::vector<TimedSlice> slices_;
    uint64_t dropped_slices_ = 0;
    size_t worst_index_ = 0;
    unsigned render_, threshold_, slow_ = 0;
    uint64_t missed_ = 0, lost_boundaries_ = 0;
    double max_ = 0;

    unsigned label(const char *text) {
        auto [it, inserted] = indices_.try_emplace(text, names_.size());
        if (inserted) names_.push_back(text);
        return it->second;
    }

    void record(Weight &weight) {
        if (!weight.pending++) touched_.push_back(&weight);
    }

    bool add(const Key &key) {
        if (histogram_.size() >= 4096 && !histogram_.contains(key)) {
            ++missed_;
            return false;
        }
        record(histogram_[key]);
        return true;
    }

public:
    Window(const Stamp &first, unsigned threshold)
        : started_(first.at), cpu_start_(first.process_cpu), render_cpu_start_(first.thread_cpu),
          render_(first.thread), threshold_(threshold) {}

    void sample(uint64_t serial) {
        if (frame_serial.load(std::memory_order_acquire) != serial) {
            ++missed_;
            return;
        }
        // Every slot is single-writer, but an idle slot can be reassigned.
        // Copy only immutable labels and validate before dereferencing them.
        bool render_seen = false;
        std::array<unsigned, slots.size()> seen{};
        size_t count = 0;
        for (const auto &slot : slots) {
            const unsigned id = slot.owner.load(std::memory_order_acquire);
            if (!id || std::find(seen.begin(), seen.begin() + count, id) != seen.begin() + count)
                continue;
            const auto seq = slot.sequence.load(std::memory_order_acquire);
            const auto depth = slot.depth.load(std::memory_order_relaxed);
            if (!depth) continue;
            std::array<const char *, Slot::capacity> stack;
            for (unsigned i = 0; i < depth; ++i)
                stack[i] = slot.labels[i].load(std::memory_order_relaxed);
            std::atomic_thread_fence(std::memory_order_acquire);
            if ((seq & 1) || slot.sequence.load(std::memory_order_relaxed) != seq ||
                    slot.owner.load(std::memory_order_relaxed) != id) {
                ++missed_;
                if (id == render_) render_seen = true;
                continue;
            }
            auto &key = snapshots_[count];
            seen[count++] = id;
            if (id == render_) render_seen = true;
            key.clear();
            key.push_back(id);
            for (unsigned i = 0; i < depth; ++i)
                if (stack[i]) key.push_back(label(stack[i]));
        }
        if (!render_seen) {
            const bool displayed = displayed_serial.load(std::memory_order_relaxed) == serial;
            snapshots_[count++] = {render_, label(displayed
                ? "未覆盖 · display 返回后" : "未覆盖 · 本帧尚未进入 display")};
        }
        // The game may have submitted another frame during a snapshot or
        // while the previous window was being saved. Never backdate a sample.
        if (frame_serial.load(std::memory_order_acquire) != serial) {
            ++missed_;
            return;
        }
        // Keep independent denominators for native waits, pacing and the
        // two uncovered regions. A subcallback may be on top of async_wait.
        std::optional<unsigned> context;
        for (size_t i = 0; i < count; ++i) {
            auto &key = snapshots_[i];
            if (key.size() <= 1 || !add(key)) { key.clear(); continue; }
            if (key.front() != render_) continue;
            if (!render_seen) context = key.back();
            else for (size_t j = 1; j < key.size(); ++j) {
                const auto name = names_[key[j]];
                if (name == phase_name(Phase::RequestWait) || name == phase_name(Phase::PrefetchWait) ||
                    name == phase_name(Phase::PauseWait) ||
                    name == phase_name(Phase::NativeDelay) || name == phase_name(Phase::PacedDelay))
                    context = key[j];
            }
        }
        if (!context) return;
        record(contexts_[*context]);
        for (size_t i = 0; i < count; ++i) {
            const auto &key = snapshots_[i];
            if (!key.empty() && key.front() != render_)
                record(concurrent_[{*context, key.front(), key.back()}]);
        }
    }

    void finish_frame(const Stamp &from, const Stamp &to) {
        // Never turn a lost boundary into a synthetic slow frame.
        if (to.serial != from.serial + 1) {
            for (auto *weight : touched_) weight->pending = 0;
            touched_.clear();
            lost_boundaries_ += to.serial - from.serial - 1;
            return;
        }
        const double ms = Milliseconds(to.at - from.at).count();
        frames_.push_back(ms);
        const bool slow = ms >= threshold_;
        const bool worst = ms > max_;
        if (worst) worst_index_ = spans_.size();
        dropped_slices_ += to.slices.dropped;
        for (unsigned i = 0; i < to.slices.size; ++i) {
            if (slices_.size() < 16384) slices_.push_back({to.slices.entries[i], spans_.size()});
            else ++dropped_slices_;
        }
        spans_.push_back({from.at, to.at, slow});
        budgets_[0].add(from, to);
        if (slow) budgets_[1].add(from, to);
        if (worst) {
            budgets_[2] = {};
            budgets_[2].add(from, to);
        }
        for (size_t i = 0; i < phases_.size(); ++i) {
            auto &p = phases_[i];
            const double elapsed = Milliseconds(to.elapsed[i]).count();
            p.total += elapsed;
            p.peak = std::max(p.peak, elapsed);
            if (slow) {
                p.slow += elapsed;
                p.slow_peak = std::max(p.slow_peak, elapsed);
            }
            if (worst) p.worst = elapsed;
        }
        if (slow) ++slow_;
        if (worst) {
            for (auto *weight : previous_worst_) weight->worst = 0;
            previous_worst_ = touched_;
            max_ = ms;
        }
        for (auto *weight : touched_) {
            weight->all += weight->pending;
            if (slow) weight->slow += weight->pending;
            if (worst) weight->worst = weight->pending;
            weight->pending = 0;
        }
        touched_.clear();
    }

    bool full(const Stamp &last) const {
        return last.at - started_ >= window_length || frames_.size() >= 32768;
    }

    void publish(const Stamp &last, double &peak, double &peak_p95) {
        if (frames_.empty()) return;
        const double seconds = std::chrono::duration<double>(last.at - started_).count();
        const auto now = Clock::now();
        const double render_cpu = render_cpu_start_ >= 0 && last.thread_cpu >= render_cpu_start_ && seconds > 0
            ? 100.0 * (last.thread_cpu - render_cpu_start_) / seconds : -1;
        const double cpu = cpu_start_ >= 0 && last.process_cpu >= cpu_start_ && seconds > 0
            ? 100.0 * (last.process_cpu - cpu_start_) / seconds : -1;
        std::sort(frames_.begin(), frames_.end());
        const auto p95 = frames_[(frames_.size() * 95 - 1) / 100];
        const auto time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now() -
            std::chrono::duration_cast<std::chrono::system_clock::duration>(now - last.at));
        std::tm tm{};
        native_localtime(tm, time);
        std::ostringstream out;
        out.imbue(std::locale::classic());
        out << "<!doctype html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\">"
            << "<script>const profile={\"time\":\"" << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
            << "\",\"seconds\":" << seconds << ",\"cpu\":" << cpu << ",\"renderCpu\":" << render_cpu
            << ",\"frames\":" << frames_.size() << ",\"slow\":" << slow_
            << ",\"threshold\":" << threshold_ << ",\"max\":" << max_ << ",\"p95\":" << p95
            << ",\"interval\":" << interval_ms << ",\"render\":" << render_
            << ",\"missed\":" << missed_ << ",\"lost\":" << lost_boundaries_
            << ",\"overflow\":" << overflows.exchange(0) << ",\"names\":[";
        for (size_t i = 0; i < names_.size(); ++i)
            out << (i ? ",\"" : "\"") << display_label(names_[i]) << '"';
        out << "],\"stacks\":[";
        bool first = true;
        for (const auto &[key, weight] : histogram_) {
            if (!weight.all) continue; // discard incomplete frame at shutdown
            out << (first ? "[" : ",[") << key.front() << ',' << weight.all
                << ',' << weight.slow << ',' << weight.worst;
            for (size_t i = 1; i < key.size(); ++i) out << ',' << key[i];
            out << ']';
            first = false;
        }
        out << "],\"contexts\":[";
        first = true;
        for (const auto &[id, weight] : contexts_) {
            if (!weight.all) continue;
            out << (first ? "[" : ",[") << id << ',' << weight.all
                << ',' << weight.slow << ',' << weight.worst << ']';
            first = false;
        }
        out << "],\"concurrent\":[";
        first = true;
        for (const auto &[key, weight] : concurrent_) {
            if (!weight.all) continue;
            const auto [context, thread, leaf] = key;
            out << (first ? "[" : ",[") << thread << ',' << weight.all
                << ',' << weight.slow << ',' << weight.worst << ',' << leaf << ',' << context << ']';
            first = false;
        }
        out << "],\"budgets\":[";
        for (size_t i = 0; i < budgets_.size(); ++i) {
            const auto &b = budgets_[i];
            out << (i ? ",[" : "[") << b.process << ',' << b.render;
            for (auto value : b.counters) out << ',' << value;
            out << ']';
        }
        out << "],\"phases\":[";
        for (size_t i = 0; i < phases_.size(); ++i) {
            const auto &p = phases_[i];
            out << (i ? ",[\"" : "[\"") << display_label(phase_names[i]) << "\","
                << p.total << ',' << p.slow << ',' << p.worst << ',' << p.peak << ',' << p.slow_peak << ']';
        }
        out << ']';
        write_refresh(out, last.at, spans_, worst_index_);
        out << ",\"slicesDropped\":" << dropped_slices_;
        write_producer(out, last.at, spans_, worst_index_, slices_);
        out << "};</script>"
#include "flamegraph_view.inc"
            ;
        const auto dir = runtime::game_directory() / "dfcn-flamegraphs";
        fs::create_directories(dir);
        const auto html = out.str();
        const auto save = [&](const char *name) {
            const fs::path dest = dir / name;
            auto temp = dest;
            temp += ".tmp";
            std::ofstream file(temp, std::ios::binary | std::ios::trunc);
            file.exceptions(std::ios::failbit | std::ios::badbit);
            file.write(html.data(), static_cast<std::streamsize>(html.size()));
            file.close();
#ifdef _WIN32
            if (!MoveFileExW(temp.c_str(), dest.c_str(), MOVEFILE_REPLACE_EXISTING))
                throw std::system_error(GetLastError(), std::system_category());
#else
            fs::rename(temp, dest);
#endif
        };
        // A short exit tail should not replace a useful full window.
        if (!peak || seconds >= 1) save("latest.html");
        if (max_ > peak) {
            save("worst.html");
            peak = max_;
        }
        // A single long interruption can replace worst.html indefinitely.
        // Keep sustained frame pressure separately. With at least 20 frames
        // nearest-rank P95 excludes the single largest interval.
        if (full(last) && frames_.size() >= 20 && p95 > peak_p95) {
            save("p95.html");
            peak_p95 = p95;
        }
    }
};

class Sampler {
    std::mutex lifecycle_, queue_;
    std::thread worker_;
    std::vector<Stamp> stamps_;
    unsigned threshold_ = 0;
    bool retired_ = false;

    void run() noexcept try {
        std::vector<Stamp> batch;
        batch.reserve(512);
        std::optional<Window> window;
        Stamp previous{};
        double peak = 0, peak_p95 = 0;
        bool warned = false;
        const auto publish = [&](const Stamp &last) {
            try {
                window->publish(last, peak, peak_p95);
                warned = false;
            } catch (const std::system_error &error) {
                // A viewer or scanner may temporarily prevent replacement.
                // Keep sampling, retry next window and avoid flooding the log.
                if (!warned) log_line("WARN", std::string("Cannot publish flame graph: ") + error.what());
                warned = true;
            }
        };
        unsigned tick = 0;
        SampleTimer timer;
        for (;;) {
            // Vary the period slightly to avoid repeatedly hitting the same
            // phase of a fixed-rate render loop. Never spin to catch up.
            timer.wait(interval_ms - 1 + tick++ % 3);
            const bool running = enabled.load(std::memory_order_acquire);
            {
                std::lock_guard lock(queue_);
                stamps_.swap(batch);
            }
            for (const auto &stamp : batch) {
                if (!window || stamp.thread != previous.thread) {
                    window.emplace(stamp, threshold_);
                } else {
                    window->finish_frame(previous, stamp);
                    if (window->full(stamp)) {
                        publish(stamp);
                        window.emplace(stamp, threshold_);
                    }
                }
                previous = stamp;
            }
            batch.clear();
            if (!running) break;
            if (window) window->sample(previous.serial);
        }
        if (window) publish(previous);
    } catch (...) {
        enabled.store(false, std::memory_order_release);
        try { log_line("WARN", "Flame graph capture stopped: cannot collect or publish the window"); }
        catch (...) {}
    }

    void stop() {
        enabled.store(false, std::memory_order_release);
        if (worker_.joinable()) worker_.join();
    }
public:
    void configure(bool on, unsigned threshold, bool initial = false) noexcept try {
        std::lock_guard lock(lifecycle_);
        if (initial) retired_ = false;
        if (retired_ || g_native_process_exiting.load()) return;
        if (on && enabled.load() && threshold_ == threshold) return;
        stop();
        if (!on) return;
        {
            std::lock_guard queue_lock(queue_);
            stamps_.clear();
            stamps_.reserve(512);
        }
        threshold_ = threshold;
        refresh_buffer.reset();
        producer_buffer.reset();
        announcement_buffer.reset();
        overflows.store(0);
        enabled.store(true, std::memory_order_release);
        worker_ = std::thread([this] { run(); });
    } catch (...) {
        enabled.store(false, std::memory_order_release);
        try { log_line("WARN", "Cannot start flame graph capture"); } catch (...) {}
    }

    // The game never waits behind file output or histogram processing.
    void presented() noexcept {
        if (!enabled.load(std::memory_order_relaxed)) return;
        const auto now = Clock::now();
        const auto serial = frame_serial.fetch_add(1, std::memory_order_release) + 1;
        if (timeline.serial) timeline.change(Phase::BeforeDisplay, now);
        const Stamp stamp{now, thread_number(), serial, cpu_seconds(true), cpu_seconds(),
            timeline.elapsed, timeline.counters, timeline.slices};
        timeline = {serial, now};
        try {
            std::unique_lock lock(queue_, std::try_to_lock);
            if (lock.owns_lock() && stamps_.size() < 512) stamps_.push_back(stamp);
        } catch (...) {}
    }

    void shutdown() {
        std::lock_guard lock(lifecycle_);
        retired_ = true;
        stop();
    }
    ~Sampler() { stop(); }
};
static Sampler sampler;
} // namespace flame
