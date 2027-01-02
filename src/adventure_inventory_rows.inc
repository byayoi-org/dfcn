// Mode zero has its own heading but shares option writers with Put, Eat
// and the other selectors. Pair the two native writes by the button that
// produced them, not by their spelling, source address (reused) or color.
bool Overlay::append_native_adventure_inventory(std::vector<Match> &out, int only_y,
        const unsigned char *screen_override) const {
    using Role = NativeAdventureInventoryRole;
    using Draw = NativeDrawnTextRow;
    if (screen_override && screen_override != gps_->screen) return false;
    const auto draws = captured_native_drawn_text_view();
    const auto current = [&](const Draw &draw) {
        return draw.adventure_inventory_role != Role::None && draw.address &&
            !draw.top_layer && draw.draw_grid == gps_->screen &&
            draw.draw_dimx == gps_->dimx && draw.draw_dimy == gps_->dimy &&
            draw.x >= 0 && draw.x < gps_->dimx && draw.y >= 0 && draw.y < gps_->dimy &&
            !draw.source.empty() && draw.source.size() <= size_t(gps_->dimx - draw.x);
    };
    const auto title = std::find_if(draws.begin(), draws.end(), [&](const Draw &draw) {
        return draw.adventure_inventory_role == Role::Heading && current(draw);
    });
    if (title == draws.end()) return false;

    const auto cover = native_toolbar_tooltip_frame();
    struct Record { const Draw *name = nullptr, *location = nullptr; };
    std::map<std::pair<int, int>, Record> records;
    const auto emit = [&](const Draw &draw, const SDL_Rect *button, int left, bool pair) {
        if (only_y >= 0 && only_y != draw.y) return;
        const auto role = draw.adventure_inventory_role;
        const auto &source = draw.complete_source.empty() ? draw.source : draw.complete_source;
        int length = static_cast<int>(draw.source.size());
        // Leave the actual numbers, '<' and CP437 weight symbols untouched.
        if (role == Role::Burden) {
            constexpr std::string_view label = "Burden:";
            if (!draw.source.starts_with(label)) return;
            length = static_cast<int>(label.size());
        }
        // In inventory mode the selector reserves 25 columns before its
        // right edge for Inspect, item actions and the quality controls.
        int right = button ? button->x + button->w - 26 : draw.x + length;
        right = std::min(right, int(gps_->dimx));
        if (draw.draw_clip)
            right = std::min(right, draw.draw_clip->x + draw.draw_clip->w);
        if (cover && draw.y >= cover->y && draw.y < cover->y + cover->h &&
                draw.x < cover->x + cover->w)
            right = std::min(right, cover->x);
        if (right <= left || right <= draw.x) return;
        length = std::min(length, right - draw.x);

        std::optional<std::string> target;
        switch (role) {
        case Role::Heading: target = exact_literal_translation(source).value_or("你的物品栏"); break;
        case Role::Burden: target = exact_literal_translation("Burden:").value_or("负重："); break;
        case Role::Done: target = exact_literal_translation(source).value_or("完成"); break;
        case Role::Item: target = translate_inventory_item_name(source, draw.y, draw.x); break;
        case Role::Location: target = translate_inventory_location(source, draw.y, draw.x); break;
        case Role::Deposit: target = translate_adventure_deposit_caption(source, draw.y, draw.x); break;
        case Role::Action: target = translate_adventure_item_action(source, draw.y, draw.x); break;
        default: return;
        }
        // An unknown name is still a single field. Keep it together rather
        // than allowing a material or a title fragment to move to another row.
        Match m{draw.x, draw.y, length, kNativeAdventureInventoryRule,
            target ? std::move(*target) : native_text_to_utf8(source), draw.source.substr(0, length)};
        m.native_map_text_top = false;
        m.native_adventure_choice_row = true;
        m.layout_prepared = m.layout_reflowed_control = m.layout_fixed_baseline = true;
        m.layout_ellipsize = true;
        m.layout_left = role != Role::Done;
        m.layout_x = left;
        m.layout_y = draw.y;
        m.layout_foreground_rgb = draw.foreground_rgb;
        m.layout_length = right - left;
        m.layout_clip_right = right;
        if (button) {
            m.native_picture_caption_box = *button;
            // Suppression stays on the original rows. Only the two text
            // baselines move up half a tile, clear of the lower border.
            if (pair || role == Role::Location) {
                m.layout_y = draw.y - 1;
                m.layout_pixel_y = gps_->tile_pixel_y / 2;
            }
            SDL_Rect clip{left, button->y, right - left, button->h};
            if (draw.draw_clip && !SDL_IntersectRect(&clip, &*draw.draw_clip, &clip)) return;
            m.layout_native_clip = native_setup_layer_pixels(*gps_, clip);
        } else {
            m.layout_native_clip = native_setup_layer_pixels(*gps_, {left, draw.y, right - left, 1});
        }
        out.push_back(std::move(m));
    };
    for (const auto &draw : draws) {
        if (!current(draw)) continue;
        const auto role = draw.adventure_inventory_role;
        if (role == Role::Heading || role == Role::Burden || role == Role::Done) {
            if (draw.y == title->y) emit(draw, nullptr, draw.x, false);
            continue;
        }
        const auto &box = draw.adventure_inventory_box;
        if (!box || box->y <= title->y || draw.x <= box->x ||
                draw.y != box->y + (role == Role::Location ? 2 : 1)) continue;
        auto &record = records[{box->y, box->x}];
        (role == Role::Location ? record.location : record.name) = &draw;
    }
    for (const auto &[key, record] : records) {
        const auto *name = record.name, *location = record.location;
        if (name) emit(*name, &*name->adventure_inventory_box, name->x, location != nullptr);
        if (location) emit(*location, &*location->adventure_inventory_box,
            name ? name->x : location->x, true);
    }
    return true;
}
