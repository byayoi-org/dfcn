// distance and site are the same neighbor's def_candidate_mindist and
// def_candidate_near_st. The site bounds determine bearing, not travel time.
static bool native_embark_neighbor_travel(uintptr_t view, uintptr_t site, int32_t distance,
        std::string &direction, std::string &duration, int &days) {
    direction.clear();
    duration.clear();
    days = 0;
    if (distance < 0) return true;

    const auto view_field = [&](std::string_view member, auto &value) {
        return native_history_copy(native_history_object_member(view,
            "viewscreen_choose_start_sitest", member, sizeof(value)), value);
    };
    const auto site_field = [&](std::string_view member, int32_t &value) {
        return native_history_copy(native_history_object_member(site,
            "world_site", member, sizeof(value)), value);
    };
    uint8_t choosing = 0;
    if (!view_field("choosing_embark", choosing)) return false;
    if (!choosing && distance == 0) {
        duration = "here";
        return true;
    }

    int32_t min_x, min_y, max_x, max_y;
    if (!site_field("global_min_x", min_x) || !site_field("global_min_y", min_y) ||
            !site_field("global_max_x", max_x) || !site_field("global_max_y", max_y))
        return false;
    // Both rectangles use inclusive embark-tile bounds. Scale before
    // dividing so a center between two tiles keeps its native rounding.
    const auto center = [](int32_t lo, int32_t hi) {
        return (int64_t{lo} + hi) * 3 / 2;
    };
    int64_t origin_x, origin_y;
    if (choosing) {
        int32_t sx, sy, ex, ey;
        if (!view_field("neighbor_hover_mm_sx", sx) || !view_field("neighbor_hover_mm_sy", sy) ||
                !view_field("neighbor_hover_mm_ex", ex) || !view_field("neighbor_hover_mm_ey", ey))
            return false;
        // Zero region distance need not mean the selected footprint
        // reaches this site. Disjoint footprints still require a short trip.
        if (distance == 0) {
            if (sx <= max_x && min_x <= ex && sy <= max_y && min_y <= ey) {
                duration = "here";
                return true;
            }
            distance = 1;
        }
        origin_x = center(sx, ex);
        origin_y = center(sy, ey);
    } else {
        int32_t ax, ay;
        if (!view_field("neighbor_hover_ax", ax) || !view_field("neighbor_hover_ay", ay))
            return false;
        origin_x = int64_t{ax} * 48 + 24;
        origin_y = int64_t{ay} * 48 + 24;
    }

    if (distance >= 18) {
        duration = "many";
        days = distance / 9;
    } else if (distance >= 8) duration = "one";
    else if (distance >= 3) duration = "half";
    else duration = "short";

    const int64_t dx = center(min_x, max_x) - origin_x;
    const int64_t dy = center(min_y, max_y) - origin_y;
    if (dx == 0 && dy == 0) return true;
    if (std::abs(dx) <= 2 * std::abs(dy)) direction += dy < 0 ? 'N' : 'S';
    if (std::abs(dy) <= 2 * std::abs(dx)) direction += dx < 0 ? 'W' : 'E';
    return true;
}
