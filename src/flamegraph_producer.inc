// Coarse simulation / picture-production boundaries, independent of the SDL
// thread. A segment ends when a timed child starts, not when SDL presents.
struct ProducerSegment {
    Clock::time_point begin, end;
    const char *name;
    double cpu;
    unsigned thread;
};

class ProducerBuffer {
    static constexpr size_t capacity = 16384;
    std::mutex mutex_;
    Clock::time_point started_;
    std::vector<ProducerSegment> pending_;
    std::atomic<uint64_t> dropped_{0};
public:
    void reset() {
        std::lock_guard lock(mutex_);
        started_ = Clock::now();
        pending_.clear();
        pending_.reserve(capacity);
        dropped_.store(0);
    }
    void submit(const ProducerSegment &segment) noexcept try {
        std::unique_lock lock(mutex_, std::try_to_lock);
        if (!lock.owns_lock()) { ++dropped_; return; }
        if (segment.begin < started_ || !enabled.load(std::memory_order_relaxed)) return;
        if (pending_.size() == capacity) { ++dropped_; return; }
        pending_.push_back(segment);
    } catch (...) { ++dropped_; }

    uint64_t take(Clock::time_point end, std::vector<ProducerSegment> &out) {
        // Reserve off the game thread, outside the lock. Only put back the
        // small tail that finished after the sampler's last Present.
        out.reserve(capacity);
        std::lock_guard lock(mutex_);
        pending_.swap(out);
        std::erase_if(out, [&](const ProducerSegment &segment) {
            if (segment.end <= end) return false;
            pending_.push_back(segment);
            return true;
        });
        return dropped_.exchange(0);
    }
};
// A burst of short background parses must not crowd out simulation records.
static ProducerBuffer producer_buffer, announcement_buffer;

class ProducerScope {
    static inline thread_local ProducerScope *active_ = nullptr;
    Scope sample_;
    ProducerBuffer &buffer_;
    ProducerScope *parent_ = nullptr;
    const char *name_ = nullptr;
    Clock::time_point since_;
    double cpu_since_;

    void finish(Clock::time_point now, double cpu) const noexcept {
        if (now <= since_) return;
        buffer_.submit({since_, now, name_,
            cpu_since_ < 0 || cpu < cpu_since_ ? -1 : (cpu - cpu_since_) * 1000, thread_number()});
    }
public:
    static constexpr char native_view[] = "原版渲染 · viewscreen";
    static constexpr char chain[] = "共用 · 插件与父视图链 · 尚未进入原版视图";
    static constexpr char on_update[] = "DFHack · onUpdate · 插件更新前或未进入";
    static constexpr char plugins[] = "DFHack · PluginManager::OnUpdate";
    explicit ProducerScope(const char *name, ProducerBuffer &buffer = producer_buffer) noexcept
        : sample_(name), buffer_(buffer) {
        if (!enabled.load(std::memory_order_relaxed)) return;
        name_ = name;
        since_ = Clock::now();
        cpu_since_ = cpu_seconds(true);
        parent_ = std::exchange(active_, this);
        if (parent_) parent_->finish(since_, cpu_since_);
    }
    void stop() noexcept {
        if (!name_) return;
        const auto now = Clock::now();
        const auto cpu = cpu_seconds(true);
        finish(now, cpu);
        active_ = parent_;
        sample_.stop();
        const auto name = std::exchange(name_, nullptr);
        if (!parent_) return;
        parent_->since_ = now;
        parent_->cpu_since_ = cpu;
        if (name == plugins && parent_->name_ == on_update) {
            parent_->name_ = "DFHack · onUpdate · 插件更新返回后";
            parent_->sample_.rename(parent_->name_);
        }
        // A parent can forward through more than one relay. Mark only
        // chains that actually called a native view, never infer a plugin.
        if (name == native_view) {
            for (auto *p = parent_; p; p = p->parent_) {
                if (p->name_ != chain) continue;
                p->name_ = "共用 · 插件与父视图链 · 原版视图返回后";
                p->sample_.rename(p->name_);
            }
        }
    }
    ~ProducerScope() { stop(); }
};

static void write_producer(std::ostream &out, Clock::time_point end,
        std::span<const FrameSpan> frames, size_t worst, std::span<const TimedSlice> slices) {
    std::vector<ProducerSegment> segments, jobs;
    const auto dropped = producer_buffer.take(end, segments);
    const auto jobs_dropped = announcement_buffer.take(end, jobs);
    struct Cost {
        double overlap = 0, peak = 0, whole = 0, cpu = 0;
        unsigned complete = 0;
    };
    struct Group {
        std::array<Cost, 3> ranges{};
        size_t index = 0;
    };
    std::map<std::pair<unsigned, std::string_view>, Group> totals;
    // The sampler owns both timelines. Join the exclusive render slices to
    // the exclusive producer segments, not to their enclosing frame totals.
    std::vector<std::map<const Group *, Clock::duration>> peers(slices.size());
    const auto accumulate = [&](const ProducerSegment &s) {
        std::array<Clock::duration, 3> parts{};
        auto f = std::lower_bound(frames.begin(), frames.end(), s.begin,
            [](const FrameSpan &frame, auto start) { return frame.end <= start; });
        for (; f != frames.end() && f->begin < s.end; ++f) {
            const auto part = std::min(f->end, s.end) - std::max(f->begin, s.begin);
            parts[0] += part;
            if (f->slow) parts[1] += part;
            if (&*f == &frames[worst]) parts[2] = part;
        }
        if (parts[0] == Clock::duration::zero()) return;
        auto &group = totals[{s.thread, s.name}];
        auto it = std::lower_bound(slices.begin(), slices.end(), s.begin,
            [](const TimedSlice &r, auto start) { return r.slice.end <= start; });
        for (; it != slices.end() && it->slice.begin < s.end; ++it) {
            const auto &r = it->slice;
            peers[it - slices.begin()][&group] += std::min(r.end, s.end) - std::max(r.begin, s.begin);
        }
        auto &ranges = group.ranges;
        for (size_t i = 0; i < ranges.size(); ++i) {
            auto &r = ranges[i];
            const double ms = Milliseconds(parts[i]).count();
            r.overlap += ms;
            r.peak = std::max(r.peak, ms);
            // Never apportion CPU by wall time across Present or a missing
            // boundary. Show the matching whole-segment wall denominator.
            if (parts[i] != s.end - s.begin) continue;
            ++r.complete;
            r.whole += ms;
            if (s.cpu < 0) r.cpu = -1;
            else if (r.cpu >= 0) r.cpu += s.cpu;
        }
    };
    for (const auto &s : segments) accumulate(s);
    for (const auto &s : jobs) accumulate(s);
    out << ",\"producerDropped\":" << dropped << ",\"jobsDropped\":" << jobs_dropped << ",\"producer\":[";
    size_t index = 0;
    for (auto &[key, group] : totals) {
        group.index = index++;
        out << (group.index ? ",[" : "[") << key.first << ",\"" << display_label(key.second) << '"';
        for (const auto &r : group.ranges)
            out << ",[" << r.overlap << ',' << r.peak << ',' << r.complete << ','
                << r.whole << ',' << r.cpu << ']';
        out << ']';
    }
    out << "],\"slices\":[";
    for (size_t i = 0; i < slices.size(); ++i) {
        const auto &[r, frame] = slices[i];
        out << (i ? ",[" : "[") << static_cast<unsigned>(r.phase) << ',' << frame + 1 << ','
            << frames[frame].slow << ',' << (frame == worst) << ','
            << Milliseconds(r.begin - frames.front().begin).count() << ','
            << Milliseconds(r.end - r.begin).count() << ',' << r.cpu;
        for (const auto &[group, overlap] : peers[i])
            out << ",[" << group->index << ',' << Milliseconds(overlap).count() << ']';
        out << ']';
    }
    out << ']';
}
