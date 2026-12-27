#ifdef _WIN32
// Owned CPU inputs for one completed native render. The pool never moves
// slots: the MSVC vector views and viewport aliases below point into them.
// No game STL object is constructed, resized or destroyed by the core.
struct NativePipelineFrame {
    NativePipelineFrame() = default;
    NativePipelineFrame(const NativePipelineFrame &) = delete;
    NativePipelineFrame &operator=(const NativePipelineFrame &) = delete;

    bool classic = false;
    NativeUiLayerStorage classic_layer;

private:
    // The PE display loop compares 25 viewport planes (0x28 against 0xf0)
    // or 34 map-port planes (0x38 against 0x148), respectively. The two
    // species arrays and 17 edge-construction arrays following them are
    // producer scratch, not display inputs; leave those aliases detached.
    template<bool Port>
    struct Map {
        static constexpr size_t planes = Port ? 34 : 25;
        struct Header {
            std::array<int32_t, Port ? 13 : 9> layout{}; // flags, size, clip, origin, port scale
            std::array<const void *, planes> current{}, old{};
            std::array<const void *, Port ? 17 : 2> scratch{};
        } view;
        uintptr_t identity = 0; // opaque for layout comparisons, never dereferenced by SDL
        std::vector<uint64_t> storage;

        static constexpr size_t width(size_t i) noexcept {
            // cloud_bits on a port; floor_flag and ramp_flag on a viewport.
            return (Port ? i == 33 : i == 1 || i == 6) ? 8 : 4;
        }
        bool active() const noexcept { return (view.layout[0] & 1) != 0; }
        void *input() noexcept { return active() ? &view : nullptr; }
        bool compatible(const Map &other) const noexcept {
            return identity == other.identity && view.layout == other.view.layout;
        }
        bool capture(const void *source, size_t &remaining) {
            identity = reinterpret_cast<uintptr_t>(source);
            view = {};
            if (!source) return true;
            // Only the scalar layout and current pointers are needed. Never
            // carry a native history pointer into a slot, even transiently.
            if (!native_history_copy_bytes(identity, &view, offsetof(Header, old))) return false;
            if (!active()) {
                view.current = {};
                return true;
            }
            const int x = view.layout[1], y = view.layout[2];
            if (x <= 0 || y <= 0 || x > 8192 || y > 8192) return false;
            const size_t cells = size_t(x) * y;
            size_t words = 0;
            for (size_t i = 0; i < planes; ++i) {
                if (!view.current[i]) return false;
                words += (cells * width(i) + 7) / 8;
            }
            if (words > remaining / sizeof(uint64_t)) return false;
            remaining -= words * sizeof(uint64_t);
            storage.resize(words);
            auto *next = storage.data();
            for (size_t i = 0; i < planes; ++i) {
                const size_t bytes = cells * width(i);
                if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(view.current[i]),
                        next, bytes)) return false;
                view.current[i] = next;
                next += (bytes + 7) / 8;
            }
            view.old = view.current;
            return true;
        }
    };

    struct VectorView {
        uintptr_t begin, end, limit;
        bool valid(size_t stride, size_t maximum) const noexcept {
            return end >= begin && limit >= end && (begin || !limit) &&
                (end - begin) % stride == 0 && (end - begin) / stride <= maximum;
        }
    };
    static void bind_vector(void *field, const void *data, size_t bytes) noexcept {
        const auto start = bytes ? reinterpret_cast<uintptr_t>(data) : 0;
        const VectorView bounds{start, start + bytes, start + bytes};
        std::memcpy(field, &bounds, sizeof(bounds));
    }
    // Preserve the order of the native object vectors as well as each
    // named alias. An unknown port is not evidence of a plain fortress map.
    template<bool Port, size_t Count>
    struct Maps {
        std::array<Map<Port>, Count> images;
        std::array<void *, Count> ordered{};
        bool capture(const std::array<const void *, Count> &objects,
                const void *source, void *destination, size_t &remaining) {
            VectorView bounds{};
            std::memcpy(&bounds, source, sizeof(bounds));
            if (!bounds.valid(sizeof(void *), Count)) return false;
            const size_t bytes = bounds.end - bounds.begin;
            if (bytes && !native_history_copy_bytes(bounds.begin, ordered.data(), bytes)) return false;
            for (size_t i = 0; i < bytes / sizeof(void *); ++i) {
                if (!ordered[i]) continue;
                const auto found = std::find(objects.begin(), objects.end(), ordered[i]);
                if (found == objects.end()) return false;
                ordered[i] = &images[found - objects.begin()].view;
            }
            for (size_t i = 0; i < Count; ++i)
                if (!images[i].capture(objects[i], remaining)) return false;
            bind_vector(destination, ordered.data(), bytes);
            return true;
        }
        bool compatible(const Maps &other) const noexcept {
            for (size_t i = 0; i < Count; ++i)
                if (!images[i].compatible(other.images[i])) return false;
            return true;
        }
        void history(const Maps &baseline) noexcept {
            for (size_t i = 0; i < Count; ++i)
                images[i].view.old = baseline.images[i].view.current;
        }
    };

    NativeUiLayerGrid ui_;
    Maps<false, 9> viewports_;
    Maps<true, 1> ports_;
    std::vector<unsigned char> commands_;
    std::array<int16_t, 3> camera_{};
    uintptr_t world_ = 0;
    bool full_map_ = false;

    bool capture_maps(const graphicst &source) {
        auto &gps = *graphics();
        std::array<const void *, 9> views{source.main_viewport};
        std::copy_n(source.lower_viewport, 8, views.begin() + 1);
        size_t budget = size_t{256} * 1024 * 1024;
        if (!viewports_.capture(views, source.viewport, gps.viewport, budget) ||
                !ports_.capture({source.main_map_port}, source.map_port, gps.map_port, budget))
            return false;
        auto &main = viewports_.images[0];
        gps.main_viewport = main.input();
        gps.main_map_port = ports_.images[0].input();
        if (!classic && !gps.main_viewport && !gps.main_map_port) return false;
        bool gap = !main.active();
        full_map_ = false;
        for (size_t i = 0; i < 8; ++i) {
            auto &lower = viewports_.images[i + 1];
            // Dirty tiles are sent to *every non-null* lower alias, even
            // inactive ones. Exclude inactive aliases. The comparison loop
            // stops at a hole and uses the main viewport's stride; use the
            // native full pass for any non-contiguous or non-uniform stack.
            gps.lower_viewport[i] = lower.input();
            if (!lower.active()) gap = true;
            else if (gap || lower.view.layout[1] != main.view.layout[1] ||
                    lower.view.layout[2] != main.view.layout[2]) full_map_ = true;
        }
        return true;
    }

    static bool copy_grid(NativeUiLayerGrid &grid, const graphicst &source) {
        const auto binding = NativeDfhackOutputBinding::capture(source);
        const size_t required = source.top_in_use ? 14 : 7;
        for (size_t i = 0; i < required; ++i)
            if (!binding.pointers[i]) return false;
        const size_t bytes = size_t(source.dimx) * source.dimy * 8;
        if (source.screen_limit != source.screen + bytes ||
                (source.top_in_use && source.screen_top_limit != source.screen_top + bytes))
            return false;
        grid.copy_native_input(source);
        auto &gps = *grid.graphics();
        if (!source.top_in_use) {
            // update_all skips an inactive top plane; viewport dirtiness
            // nevertheless consults both sets of anchors before update_all.
            auto &top = grid.planes[1];
            std::fill(top.screen.begin(), top.screen.end(), 0);
            std::fill(top.flags.begin(), top.flags.end(), 0);
            for (auto &texture : top.textures) std::fill(texture.begin(), texture.end(), 0);
        }
        // Unlike a synchronous masked raster input, the completed frame
        // has no reason to alias the producer's stamp array. Masked inputs
        // derived from this grid will inherit these same SDL-owned stamps.
        gps.screentexpos_refresh_buffer = grid.refresh.data();
        std::fill(grid.refresh.begin(), grid.refresh.end(), 0);
        gps.refresh_buffer_val = 0;
        std::memset(gps.texblits, 0, sizeof(gps.texblits));
        // The native display selector routes tex[] to the real cache. The
        // other vector groups within the PE header are producer-only atlas
        // lookup tables (see graphicst initialization and df.g_src.graphics).
        // Their *resolved* texture IDs, not those tables, go to the painter.
        auto *data = grid.view.data();
        std::memset(data + 0x940, 0, sizeof(VectorView)); // custom symbols
        const size_t shift = native_pe_expanded_ui() ? native_pe_skins::aligned_growth : 0;
        std::memset(data + 0x36050 + shift, 0, sizeof(VectorView));      // boulders
        std::memset(data + 0x3a6d8 + shift, 0, 4 * sizeof(VectorView));  // door debris
        std::memset(data + 0x3a828 + shift, 0, 7 * sizeof(VectorView));  // barrel tops
        std::memset(data + 0x3aad0 + shift, 0, 21 * sizeof(VectorView)); // bin tops
        std::memset(data + 0x3b3f0 + shift, 0, sizeof(VectorView));      // statue artifacts
        return true;
    }

    bool capture_commands(const graphicst &source) {
        VectorView bounds{};
        std::memcpy(&bounds, source.texblits, sizeof(bounds));
        // texblitst: two int32 coordinates and a padded signed texture ID.
        if (!bounds.valid(12, 1024 * 1024)) return false;
        commands_.resize(bounds.end - bounds.begin);
        if (!commands_.empty() && !native_history_copy_bytes(bounds.begin,
                commands_.data(), commands_.size())) return false;
        for (size_t i = 8; i < commands_.size(); i += 12)
            if (commands_[i] >= std::size(source.tex)) return false;
        bind_vector(graphics()->texblits, commands_.data(), commands_.size());
        return true;
    }

public:
    graphicst *graphics() noexcept { return ui_.graphics(); }
    const graphicst *graphics() const noexcept {
        return reinterpret_cast<const graphicst *>(ui_.view.data());
    }
    // Called only by the producer, after the last HUD/modal writer has
    // restored the native output. A false result leaves the slot unpublished.
    bool capture(const graphicst &source) noexcept {
        try {
            classic_layer.ready = false;
            classic_layer.native_renderer = nullptr;
            classic_layer.renderer = nullptr;
            classic = g_native_map_classic;
            if (source.dimx <= 0 || source.dimx > 1000 || source.dimy <= 0 || source.dimy > 1000 ||
                    source.screen_pixel_x <= 0 || source.screen_pixel_y <= 0 ||
                    source.tile_pixel_x <= 0 || source.tile_pixel_y <= 0 ||
                    source.main_thread_requesting_reshape || source.do_clean_tile_cache ||
                    source.do_post_init_texture_clear || !g_native_map_layer.ready ||
                    g_native_map_layer.foreground.dimx != source.dimx ||
                    g_native_map_layer.foreground.dimy != source.dimy ||
                    !native_history_copy(native_history_global(0x24ebb58), world_) || !world_ ||
                    !native_history_copy(native_history_global(0x23d14f0 + 0x134b9c), camera_))
                return false;
            if (!copy_grid(ui_, source) || !capture_commands(source) || !capture_maps(source))
                return false;
            // The graphical path only needs the private layer's geometry.
            // Classic terrain is a distinct glyph grid, not part of the HUD.
            auto &glyphs = classic_layer.foreground;
            if (classic && !copy_grid(glyphs, *g_native_map_layer.foreground.graphics())) return false;
            glyphs.dimx = source.dimx;
            glyphs.dimy = source.dimy;
            classic_layer.frames = g_native_map_layer.frames;
            classic_layer.ready = true;
            return true;
        } catch (...) {
            return false;
        }
    }
    bool compatible(const NativePipelineFrame &baseline) const noexcept {
        const auto &a = *graphics(), &b = *baseline.graphics();
        return world_ == baseline.world_ && camera_ == baseline.camera_ && classic == baseline.classic &&
            a.dimx == b.dimx && a.dimy == b.dimy &&
            a.screen_pixel_x == b.screen_pixel_x && a.screen_pixel_y == b.screen_pixel_y &&
            a.tile_pixel_x == b.tile_pixel_x && a.tile_pixel_y == b.tile_pixel_y &&
            a.viewport_zoom_factor == b.viewport_zoom_factor &&
            a.use_old_16_colors == b.use_old_16_colors &&
            a.display_title == b.display_title && a.display_background == b.display_background &&
            !std::memcmp(a.clipx, b.clipx, sizeof(a.clipx)) &&
            !std::memcmp(a.clipy, b.clipy, sizeof(a.clipy)) &&
            viewports_.compatible(baseline.viewports_) && ports_.compatible(baseline.ports_);
    }
    // SDL owns the displayed slot until Present returns. No other slot can
    // be recycled as the baseline until the temporary history aliases drop.
    void bind_history(const NativePipelineFrame *baseline) noexcept {
        if (full_map_ || !baseline || !compatible(*baseline)) {
            release_history();
            auto &force = graphics()->force_full_display_count;
            force = std::max<int16_t>(force, 2);
            return;
        }
        viewports_.history(baseline->viewports_);
        ports_.history(baseline->ports_);
    }
    void release_history() noexcept {
        viewports_.history(viewports_);
        ports_.history(ports_);
    }
};
#endif
