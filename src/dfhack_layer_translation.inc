// A completed submission keeps its owned source and matches together. Only
// an exact input match permits reusing its ink for a new submission.

struct NativeDfhackTranslationGraphicsScope {
    graphicst *&overlay_graphics;
    graphicst *previous_overlay, *previous_present;
    NativeDfhackTranslationGraphicsScope(graphicst *&overlay, graphicst *layer)
        : overlay_graphics(overlay), previous_overlay(overlay),
          previous_present(g_native_dfhack_present_graphics) {
        overlay_graphics = layer;
        g_native_dfhack_present_graphics = layer;
    }
    ~NativeDfhackTranslationGraphicsScope() {
        g_native_dfhack_present_graphics = previous_present;
        overlay_graphics = previous_overlay;
    }
};

static bool native_dfhack_translation_input_matches(
        const NativeDfhackLayerStorage &source, const NativeDfhackLayerStorage &latest) noexcept {
    if (!source.ready || !latest.ready || !source.graphics || !latest.graphics ||
            source.page_revision != latest.page_revision) return false;
    const auto &a = *source.graphics;
    const auto &b = *latest.graphics;
    if (&source == &latest) return true;
    if (!source.translation_content_ready || !latest.translation_content_ready ||
            source.translation_fingerprint != latest.translation_fingerprint ||
            source.translation_has_content != latest.translation_has_content ||
            source.stocks_palette != latest.stocks_palette ||
            source.command_bytes != latest.command_bytes ||
            source.realms_popups.size() != latest.realms_popups.size()) return false;
    for (size_t i = 0; i < source.realms_popups.size(); ++i) {
        const auto &old = *source.realms_popups[i], &now = *latest.realms_popups[i];
        if (old.id != now.id || !SDL_RectEquals(&old.bounds, &now.bounds)) return false;
    }
    if (a.dimx != b.dimx || a.dimy != b.dimy ||
            a.screen_pixel_x != b.screen_pixel_x || a.screen_pixel_y != b.screen_pixel_y ||
            a.tile_pixel_x != b.tile_pixel_x || a.tile_pixel_y != b.tile_pixel_y ||
            a.top_in_use != b.top_in_use ||
            std::memcmp(a.uccolor, b.uccolor, sizeof(a.uccolor))) return false;
    return true;
}

void Overlay::start_dfhack_translation_worker() {
    std::lock_guard<std::mutex> lock(dfhack_translation_mutex_);
    if (dfhack_translation_running_ || dfhack_translation_worker_.joinable()) return;
    dfhack_translation_stop_ = false;
    dfhack_translation_pending_.store(false, std::memory_order_release);
    dfhack_translation_requested_frame_.store({}, std::memory_order_release);
    dfhack_translation_consumed_frame_.store({}, std::memory_order_release);
    dfhack_translation_consumed_catalog_revision_.store(0, std::memory_order_release);
    dfhack_translation_consumed_identity_context_.store(0, std::memory_order_release);
    dfhack_translation_consumed_catalog_.store(0, std::memory_order_release);
    dfhack_translation_completed_frame_.store({}, std::memory_order_release);
    dfhack_extension_prose_pending_.store(false, std::memory_order_release);
    dfhack_translation_cache_.clear();
    dfhack_translation_blocked_keys_.clear();
    try {
        dfhack_translation_cache_.reserve(8);
        dfhack_translation_blocked_keys_.reserve(8);
        dfhack_translation_worker_ = std::thread([this] { dfhack_translation_worker_loop(); });
        dfhack_translation_running_.store(true, std::memory_order_release);
    } catch (const std::exception &error) {
        dfhack_translation_stop_ = true;
        log_line("ERROR", std::string("Cannot start DFHack translation worker: ") + error.what());
    } catch (...) {
        dfhack_translation_stop_ = true;
        log_line("ERROR", "Cannot start DFHack translation worker: unknown exception");
    }
}

void Overlay::request_dfhack_translation_stop() {
    {
        std::lock_guard<std::mutex> lock(dfhack_translation_mutex_);
        dfhack_translation_running_.store(false, std::memory_order_release);
        dfhack_translation_stop_ = true;
        dfhack_translation_pending_.store(true, std::memory_order_release);
    }
    dfhack_translation_pending_.notify_all();
}

void Overlay::stop_dfhack_translation_worker() {
    request_dfhack_translation_stop();
    // Call before acquiring T: a worker already waiting for it must exit.
    if (dfhack_translation_worker_.joinable()) dfhack_translation_worker_.join();
    std::lock_guard<std::mutex> lock(dfhack_translation_mutex_);
    dfhack_translation_requested_frame_.store({}, std::memory_order_release);
    dfhack_translation_consumed_frame_.store({}, std::memory_order_release);
    dfhack_translation_completed_frame_.store({}, std::memory_order_release);
    dfhack_translation_pending_.store(false, std::memory_order_release);
    dfhack_translation_cache_.clear();
    dfhack_translation_blocked_keys_.clear();
}

// Cache complete submissions, never a match list to apply to another input.
// Call with dfhack_translation_mutex_ held.
void Overlay::remember_dfhack_layer_frame(std::shared_ptr<const NativeDfhackTranslatedFrame> frame) {
    if (!frame || !frame->key) return;
    const auto previous = std::find_if(dfhack_translation_cache_.begin(),
        dfhack_translation_cache_.end(), [&](const auto &entry) { return entry->key == frame->key; });
    if (previous != dfhack_translation_cache_.end()) dfhack_translation_cache_.erase(previous);
    if (dfhack_translation_cache_.size() >= 8)
        dfhack_translation_cache_.erase(dfhack_translation_cache_.begin());
    dfhack_translation_cache_.push_back(std::move(frame));
}
void Overlay::block_dfhack_layer_frame(uint64_t key) {
    if (!key || std::find(dfhack_translation_blocked_keys_.begin(),
            dfhack_translation_blocked_keys_.end(), key) != dfhack_translation_blocked_keys_.end()) return;
    if (dfhack_translation_blocked_keys_.size() >= 8)
        dfhack_translation_blocked_keys_.erase(dfhack_translation_blocked_keys_.begin());
    dfhack_translation_blocked_keys_.push_back(key);
}

void Overlay::queue_dfhack_layer_frame(
        std::shared_ptr<const NativeDfhackLayerStorage> source) noexcept {
    if (!source || !source->ready || !source->graphics || !translation_enabled() ||
            !dfhack_translation_running_.load(std::memory_order_acquire)) return;
    try {
        const auto catalog = g_dfhack_output_snapshot.load(std::memory_order_acquire);
        const auto revision = dfhack_translation_catalog_revision_.load(std::memory_order_acquire);
        const auto context = native_identity_translation_context();
        const auto catalog_identity = reinterpret_cast<uintptr_t>(catalog.get());
        dfhack_translation_requested_frame_.store(source, std::memory_order_release);
        if (dfhack_translation_consumed_frame_.load(std::memory_order_acquire) == source &&
                dfhack_translation_consumed_catalog_revision_.load(std::memory_order_acquire) == revision &&
                dfhack_translation_consumed_identity_context_.load(std::memory_order_acquire) == context &&
                dfhack_translation_consumed_catalog_.load(std::memory_order_acquire) == catalog_identity &&
                !dfhack_extension_prose_pending_.load(std::memory_order_acquire)) return;
        // Producers do not wait for the result-cache mutex or the translator.
        dfhack_translation_pending_.store(true, std::memory_order_release);
        dfhack_translation_pending_.notify_one();
    } catch (...) {}
}
void Overlay::queue_dfhack_layer_translation() {
    queue_dfhack_layer_frame(native_dfhack_published_frame());
}

// The worker is a prefetcher, not a visibility gate. Both callers already
// own the translation domain. The SDL caller is still before any speculative
// render send, so a miss (including a world-dependent field) can be finished
// from this exact source without waiting for the worker or borrowing another
// window's pixels. Never hold the result-cache mutex while matching.
std::shared_ptr<const NativeDfhackTranslatedFrame> Overlay::resolve_dfhack_layer_frame(
        const std::shared_ptr<const NativeDfhackLayerStorage> &source, bool prefetch,
        const std::shared_ptr<const NativeDfhackTranslatedFrame> &painted) {
    if (!source || !source->ready || !source->graphics ||
            source->page_revision != native_dfhack_layer_page_revision()) return {};
    auto *graphics = source->graphics.get();
    if (!graphics->screen || !config_.enabled || !face_ || rules_.empty() ||
            graphics->dimx <= 0 || graphics->dimx > 1000 ||
            graphics->dimy <= 0 || graphics->dimy > 1000) return {};

    const auto catalog = g_dfhack_output_snapshot.load(std::memory_order_acquire);
    const auto revision = dfhack_translation_catalog_revision_.load(std::memory_order_acquire);
    const auto context = native_identity_translation_context();
    if (prefetch) {
        dfhack_translation_consumed_catalog_revision_.store(revision, std::memory_order_release);
        dfhack_translation_consumed_identity_context_.store(context, std::memory_order_release);
        dfhack_translation_consumed_catalog_.store(reinterpret_cast<uintptr_t>(catalog.get()),
            std::memory_order_release);
    }
    const auto current = [&] {
        return source->page_revision == native_dfhack_layer_page_revision() &&
            revision == dfhack_translation_catalog_revision_.load(std::memory_order_acquire) &&
            context == native_identity_translation_context() &&
            catalog == g_dfhack_output_snapshot.load(std::memory_order_acquire);
    };
    const auto compatible = [&](const auto &frame) {
        return frame && frame->key && frame->source && frame->matches &&
            frame->catalog_revision == revision && frame->identity_context == context &&
            frame->catalog == catalog &&
            native_dfhack_translation_input_matches(*frame->source, *source);
    };
    const bool pending = dfhack_extension_prose_pending_.load(std::memory_order_acquire);
    const auto last = dfhack_translation_completed_frame_.load(std::memory_order_acquire);
    if ((!pending || (!prefetch && last && last->source == source)) && compatible(last))
        return last;
    if (!pending && compatible(painted)) return painted;

    NativeDfhackLayerFrameReadScope frame_scope(source);
    NativeDfhackTranslationGraphicsScope layer_graphics(gps_, graphics);
    const auto key = dfhack_layer_translation_key();
    if (!key || !current()) return {};
    {
        std::lock_guard<std::mutex> lock(dfhack_translation_mutex_);
        if (std::find(dfhack_translation_blocked_keys_.begin(),
                dfhack_translation_blocked_keys_.end(), key) != dfhack_translation_blocked_keys_.end())
            return {};
        if (!pending) {
            const auto cached = std::find_if(dfhack_translation_cache_.begin(),
                dfhack_translation_cache_.end(), [&](const auto &entry) {
                    return entry->key == key && compatible(entry);
                });
            if (cached != dfhack_translation_cache_.end()) {
                auto hit = *cached;
                remember_dfhack_layer_frame(hit);
                dfhack_translation_completed_frame_.store(hit, std::memory_order_release);
                return hit;
            }
        }
    }

    auto result = std::make_shared<NativeDfhackTranslatedFrame>();
    result->source = source;
    result->key = key;
    result->catalog_revision = revision;
    result->identity_context = context;
    result->catalog = catalog;
    try {
        NativeDfhackForegroundScope foreground;
        NativePanelReadScope layer_reads(gps_);
        CellReadCacheScope layer_cells(*this);
        std::optional<DfhackTranslationThreadScope> worker_scope;
        if (prefetch) worker_scope.emplace();
        result->matches = std::make_shared<const std::vector<Match>>(
            source->translation_content_ready && !source->translation_has_content
                ? std::vector<Match>{} : find_dfhack_matches(-1));
    } catch (const DfhackTranslationNeedsWorld &) {
        // No result is published. SDL resolves its own pinned input on miss,
        // not a separately queued world frame which might already be stale.
        return {};
    } catch (const TranslationWorkCancelled &) {
        return {};
    } catch (...) {
        std::lock_guard<std::mutex> lock(dfhack_translation_mutex_);
        if (!dfhack_translation_stop_) block_dfhack_layer_frame(key);
        throw;
    }
    if (!current()) {
        dfhack_translation_consumed_identity_context_.store(~context, std::memory_order_release);
        queue_dfhack_layer_translation();
        return {};
    }
    {
        std::lock_guard<std::mutex> lock(dfhack_translation_mutex_);
        if (!dfhack_translation_stop_) {
            if (!dfhack_extension_prose_pending_.load(std::memory_order_acquire))
                remember_dfhack_layer_frame(result);
            dfhack_translation_completed_frame_.store(result, std::memory_order_release);
        }
    }
    return result;
}

std::shared_ptr<const NativeDfhackTranslatedFrame> Overlay::completed_dfhack_layer_frame(
        const std::shared_ptr<const NativeDfhackLayerStorage> &latest,
        const std::shared_ptr<const NativeDfhackTranslatedFrame> &painted) noexcept {
    if (!latest || !latest->ready || !latest->graphics ||
            latest->page_revision != native_dfhack_layer_page_revision()) return {};
    // An explicit empty publication closes the CPU window immediately.
    // A separately captured GPU layer can still be composed by the caller.
    if (latest->translation_content_ready && !latest->translation_has_content) return {};
    if (translation_enabled()) {
        queue_dfhack_layer_frame(latest);
        try {
            if (auto result = resolve_dfhack_layer_frame(latest, false, painted)) return result;
        } catch (const std::exception &error) {
            log_line("ERROR", std::string("DFHack foreground translation failed: ") + error.what());
        } catch (...) {
            log_line("ERROR", "DFHack foreground translation failed: unknown exception");
        }
    }
    // English mode or an unavailable translation must not erase an entire
    // CPU window. Draw only the current source, without any old glyph masks.
    if (latest->page_revision != native_dfhack_layer_page_revision()) return {};
    try {
        static const auto empty_matches = std::make_shared<const std::vector<Match>>();
        auto original = std::make_shared<NativeDfhackTranslatedFrame>();
        original->source = latest;
        original->matches = empty_matches;
        return original;
    } catch (...) { return {}; }
}

void Overlay::dfhack_translation_worker_loop() {
    for (;;) {
        std::shared_ptr<const NativeDfhackLayerStorage> source;
        dfhack_translation_pending_.wait(false, std::memory_order_acquire);
        {
            std::unique_lock<std::mutex> lock(dfhack_translation_mutex_);
            if (dfhack_translation_stop_) break;
            dfhack_translation_pending_.exchange(false, std::memory_order_acq_rel);
            source = dfhack_translation_requested_frame_.load(std::memory_order_acquire);
            dfhack_translation_consumed_frame_.store(source, std::memory_order_release);
        }
        try {
            TranslationWorkCancellationScope cancellation(&dfhack_translation_stop_);
            TranslationStateScope translation_scope;
            if (dfhack_translation_stop_.load(std::memory_order_acquire)) break;
            resolve_dfhack_layer_frame(source, true);
        } catch (const std::exception &error) {
            log_line("ERROR", std::string("DFHack layer translation failed: ") + error.what());
        } catch (...) {
            log_line("ERROR", "DFHack layer translation failed: unknown exception");
        }
    }
}
