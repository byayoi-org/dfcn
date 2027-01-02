// Classic terrain has no text ownership. Only the live chooser and its
// captured NativeString submissions authorize cells, not map glyphs, frame
// borders or a search for captions that happen to be visible.
std::vector<uint8_t> Overlay::capture_embark_map_text_cells() const {
    if (!gps_ || !gps_->screen || gps_->dimx <= 0 || gps_->dimx > 1000 ||
        gps_->dimy <= 0 || gps_->dimy > 1000) return {};
    const auto settings = native_ui_settings();
    if (!settings || !settings->classic) return {};
    const auto view = native_current_viewscreen();
    if (!view || !native_history_object_is(view, "viewscreen_choose_start_sitest")) return {};
    std::vector<uint8_t> mask(static_cast<size_t>(gps_->dimx) * gps_->dimy, 0);
    for (bool top : {false, true}) {
        const auto *grid = top ? gps_->screen_top : gps_->screen;
        if (!grid || (top && !gps_->top_in_use)) continue;
        for (const auto &draw : captured_native_drawn_text_view(top)) {
#ifdef _WIN32
            if (draw.embark_site_owner != view) continue;
#endif
            if (!draw.address || draw.draw_grid != grid || draw.draw_dimx != gps_->dimx ||
                    draw.draw_dimy != gps_->dimy || draw.x < 0 || draw.y < 0 ||
                    draw.x >= gps_->dimx || draw.y >= gps_->dimy) continue;
            const int end = std::min<int>(gps_->dimx, draw.x + int(draw.source.size()));
            for (int x = draw.x; x < end; ++x)
                mask[static_cast<size_t>(x) * gps_->dimy + draw.y] = 1;
        }
    }
    return mask;
}

static void retain_native_text_cells(std::vector<std::string> &rows,
        const std::vector<uint8_t> &text_cells) {
    if (text_cells.empty() || rows.empty()) return;
    for (size_t y = 0; y < rows.size(); ++y)
        for (size_t x = 0; x < rows[y].size(); ++x)
            if (!text_cells[x * rows.size() + y]) rows[y][x] = ' ';
}
