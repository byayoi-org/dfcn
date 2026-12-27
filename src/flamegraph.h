#pragma once

#include <array>
#include <atomic>
#include <cstdint>

namespace dfcn::flame {

// Only static labels cross the thread boundary. No game pointers, text,
// clocks, allocation or locks on scope entry/exit. A thread borrows a slot
// only while it has live scopes; short-lived workers do not exhaust the pool.
inline std::atomic_bool enabled{false};
inline std::atomic<unsigned> next_thread{1};
inline unsigned thread_number() noexcept {
    static thread_local const unsigned id = next_thread.fetch_add(1, std::memory_order_relaxed);
    return id;
}

struct alignas(64) Slot {
    std::atomic<unsigned> owner{0};
    std::atomic<uint64_t> sequence{0};
    static constexpr unsigned capacity = 48;
    std::array<std::atomic<const char *>, capacity> labels{};
    std::atomic<unsigned> depth{0};

    // Single writer. A sampler racing a transition discards the snapshot
    // rather than blocking the game or combining parts of two stacks.
    void set(unsigned level, const char *label) noexcept {
        const auto seq = sequence.load(std::memory_order_relaxed);
        sequence.store(seq + 1, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);
        labels[level].store(label, std::memory_order_relaxed);
        auto end = depth.load(std::memory_order_relaxed);
        if (label && level == end) ++end;
        // TranslationStateScope also permits non-LIFO releases.
        while (end && !labels[end - 1].load(std::memory_order_relaxed)) --end;
        depth.store(end, std::memory_order_relaxed);
        sequence.store(seq + 2, std::memory_order_release);
    }
};

inline std::array<Slot, 64> slots;
inline thread_local Slot *active_slot = nullptr;
inline std::atomic<uint64_t> overflows{0};

class Scope {
    Slot *slot_ = nullptr;
    unsigned level_;

    static Slot *borrow() noexcept {
        const auto id = thread_number();
        for (unsigned i = 0; i < slots.size(); ++i) {
            auto &candidate = slots[(id + i) % slots.size()];
            unsigned empty = 0;
            if (candidate.owner.compare_exchange_strong(empty, id, std::memory_order_acq_rel))
                return &candidate;
        }
        return nullptr;
    }
    void enter(const char *label) noexcept {
        if (!active_slot) active_slot = borrow();
        if (!active_slot || active_slot->depth.load(std::memory_order_relaxed) ==
                            active_slot->labels.size()) {
            overflows.fetch_add(1, std::memory_order_relaxed);
            return;
        }
        slot_ = active_slot;
        level_ = slot_->depth.load(std::memory_order_relaxed);
        slot_->set(level_, label);
    }
public:
    explicit Scope(const char *label) noexcept {
        if (enabled.load(std::memory_order_relaxed)) [[unlikely]] enter(label);
    }
    void rename(const char *label) noexcept {
        if (slot_) slot_->set(level_, label);
    }
    void stop() noexcept {
        if (!slot_) [[likely]] return;
        slot_->set(level_, nullptr);
        if (!slot_->depth.load(std::memory_order_relaxed)) {
            active_slot = nullptr;
            slot_->owner.store(0, std::memory_order_release);
        }
        slot_ = nullptr;
    }
    ~Scope() { stop(); }
    Scope(const Scope &) = delete;
    Scope &operator=(const Scope &) = delete;
};

} // namespace dfcn::flame
