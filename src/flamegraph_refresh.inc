// Included inside dfcn::flame. A refresh belongs to the thread executing the
// view/update callback, not to the SDL timeline. Keep only static labels and
// numeric measurements; never retain a screen, host, link or registry object.
struct RefreshRecord {
    struct Stage {
        const char *name;
        unsigned calls;
        double ms, cpu, peak;
    };
    Clock::time_point begin, end;
    double cpu;
    const char *entry;
    unsigned thread;
    std::array<bool, 4> changes{};
    bool maintenance = false, completed = false;
    int links = -1, hosts = -1;
    std::array<Stage, 32> stages{};
    size_t count = 0;

    auto duration() const noexcept { return end - begin; }
    std::string reason() const {
        if (!maintenance) return "未进入全量维护";
        static constexpr const char *labels[]{"注册状态变化", "当前视图变化", "视图宿主变化", "挂钩链变化"};
        std::string result;
        for (size_t i = 0; i < changes.size(); ++i) {
            if (!changes[i]) continue;
            if (!result.empty()) result += "、";
            result += labels[i];
        }
        return result;
    }
};

// Keep long outliers even if many small refreshes precede them. No file I/O,
// allocation or blocking on the sampler in the producer callback.
class RefreshBuffer {
    static constexpr size_t capacity = 64;
    std::mutex mutex_;
    Clock::time_point started_;
    std::vector<RefreshRecord> pending_;
    std::atomic<uint64_t> dropped_{0};
public:
    void reset() {
        std::lock_guard lock(mutex_);
        started_ = Clock::now();
        pending_.clear();
        pending_.reserve(capacity);
        dropped_.store(0);
    }
    void submit(const RefreshRecord &record) noexcept try {
        std::unique_lock lock(mutex_, std::try_to_lock);
        if (!lock.owns_lock()) { ++dropped_; return; }
        if (record.begin < started_ || !enabled.load(std::memory_order_relaxed)) return;
        if (pending_.size() < capacity) {
            pending_.push_back(record);
            return;
        }
        ++dropped_;
        auto shortest = std::min_element(pending_.begin(), pending_.end(),
            [](const auto &a, const auto &b) { return a.duration() < b.duration(); });
        if (record.duration() > shortest->duration()) *shortest = record;
    } catch (...) { ++dropped_; }

    uint64_t take(Clock::time_point end, std::vector<RefreshRecord> &out) {
        out.reserve(capacity);
        std::lock_guard lock(mutex_);
        // The sampler may be several Presents behind the producer.
        std::erase_if(pending_, [&](const RefreshRecord &record) {
            if (record.end > end) return false;
            out.push_back(record);
            return true;
        });
        return dropped_.exchange(0);
    }
};
static RefreshBuffer refresh_buffer;

// The render-chain reentrancy guard permits only one trace per thread.
// Pause the current step at each transition. Peak is per entire invocation
// excluding its children, not the largest fragment between child calls.
class RefreshTrace {
    friend class RefreshStep;
    struct Cost {
        const char *name;
        double ms = 0, cpu = 0;
    };
    static inline thread_local RefreshTrace *active_ = nullptr;
    Scope sample_;
    std::optional<RefreshRecord> record_;
    Cost outer_, *current_ = &outer_;
    Clock::time_point since_;
    double cpu_start_, cpu_since_;

    Cost *change(Cost *next) noexcept {
        const auto now = Clock::now();
        const double cpu = cpu_seconds(true);
        current_->ms += Milliseconds(now - since_).count();
        if (cpu_since_ < 0 || cpu < cpu_since_) current_->cpu = -1;
        else if (current_->cpu >= 0) current_->cpu += (cpu - cpu_since_) * 1000;
        since_ = now;
        cpu_since_ = cpu;
        return std::exchange(current_, next);
    }
    void finish(const Cost &cost) noexcept {
        auto &r = *record_;
        size_t i = 0;
        while (i < r.count && r.stages[i].name != cost.name) ++i;
        if (i == r.count) {
            if (i == r.stages.size()) { ++overflows; return; }
            r.stages[r.count++].name = cost.name;
        }
        auto &stage = r.stages[i];
        ++stage.calls;
        stage.ms += cost.ms;
        stage.peak = std::max(stage.peak, cost.ms);
        if (stage.cpu < 0 || cost.cpu < 0) stage.cpu = -1;
        else stage.cpu += cost.cpu;
    }
public:
    explicit RefreshTrace(const char *entry) noexcept : sample_(entry), outer_{entry} {
        if (!enabled.load(std::memory_order_relaxed)) return;
        auto &r = record_.emplace();
        r.entry = entry;
        r.thread = thread_number();
        r.begin = since_ = Clock::now();
        cpu_start_ = cpu_since_ = cpu_seconds(true);
        active_ = this;
    }
    void maintenance(bool registry, bool screen, bool host, bool links) noexcept {
        if (!record_) return;
        record_->maintenance = true;
        record_->changes = {registry, screen, host, links};
    }
    void links(size_t n) noexcept { if (record_) record_->links = static_cast<int>(n); }
    void hosts(size_t n) noexcept { if (record_) record_->hosts = static_cast<int>(n); }
    void completed() noexcept { if (record_) record_->completed = true; }
    ~RefreshTrace() {
        if (!record_) return;
        active_ = nullptr;
        change(nullptr);
        auto &r = *record_;
        r.end = since_;
        if (!r.maintenance && r.duration() < std::chrono::milliseconds(1)) return;
        r.cpu = cpu_start_ < 0 || cpu_since_ < cpu_start_ ? -1 : (cpu_since_ - cpu_start_) * 1000;
        finish(outer_);
        refresh_buffer.submit(r);
    }
};

class RefreshStep {
    Scope sample_;
    RefreshTrace *trace_ = enabled.load(std::memory_order_relaxed) ? RefreshTrace::active_ : nullptr;
    RefreshTrace::Cost cost_, *parent_;
public:
    explicit RefreshStep(const char *name) noexcept : sample_(name), cost_{name} {
        if (trace_) parent_ = trace_->change(&cost_);
    }
    void next(const char *name) noexcept {
        if (trace_) {
            trace_->change(&cost_);
            trace_->finish(cost_);
            cost_ = {name};
        }
        sample_.rename(name);
    }
    void stop() noexcept {
        if (trace_) {
            trace_->change(parent_);
            trace_->finish(cost_);
            trace_ = nullptr;
        }
        sample_.stop();
    }
    ~RefreshStep() { stop(); }
};

struct FrameSpan {
    Clock::time_point begin, end;
    bool slow;
};

static void write_refresh(std::ostream &out, Clock::time_point end,
        std::span<const FrameSpan> frames, size_t worst) {
    std::vector<RefreshRecord> records;
    const auto dropped = refresh_buffer.take(end, records);
    out << ",\"refreshDropped\":" << dropped << ",\"refresh\":[";
    const auto precision = out.precision(9);
    bool first = true;
    for (const auto &r : records) {
        // Only real, complete frame intervals qualify. Keep CPU and wall time
        // for the same whole call; do not invent a CPU split at Present.
        Clock::duration overlap{}, slow{}, peak{};
        bool cross = false;
        for (size_t i = 0; i < frames.size(); ++i) {
            const auto &f = frames[i];
            if (f.begin >= r.end) break;
            if (f.end <= r.begin) continue;
            const auto part = std::min(f.end, r.end) - std::max(f.begin, r.begin);
            overlap += part;
            if (f.slow) slow += part;
            if (i == worst) peak = part;
            cross |= r.begin < f.begin || r.end > f.end;
        }
        if (overlap <= Clock::duration::zero()) continue;
        out << (first ? "{" : ",{") << "\"thread\":" << r.thread
            << ",\"entry\":\"" << display_label(r.entry) << "\",\"reason\":\"" << r.reason()
            << "\",\"links\":" << r.links << ",\"hosts\":" << r.hosts
            << ",\"ms\":" << Milliseconds(r.duration()).count() << ",\"cpu\":" << r.cpu
            << ",\"completed\":" << r.completed << ",\"cross\":" << cross
            << ",\"overlap\":[" << Milliseconds(overlap).count() << ','
            << Milliseconds(slow).count() << ',' << Milliseconds(peak).count() << "],\"steps\":[";
        for (size_t i = 0; i < r.count; ++i) {
            const auto &s = r.stages[i];
            out << (i ? ",[\"" : "[\"") << display_label(s.name) << "\","
                << s.calls << ',' << s.ms << ',' << s.cpu << ',' << s.peak << ']';
        }
        out << "]}";
        first = false;
    }
    out.precision(precision);
    out << ']';
}
