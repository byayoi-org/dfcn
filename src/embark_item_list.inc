// The first switch in the native description supplier is indexed by
// item_type (BAR through BOLT_THROWER_PARTS). Each entry selects its own
// existing item grammar, even for identical English material/noun forms.
static constexpr std::string_view embark_item_families[] = {
    "bar", "smallgem", "blocks", "rough", "boulder", "wood", "door", "floodgate",
    "bed", "chair", "chain", "flask", "goblet", "instrument", "toy", "window",
    "cage", "barrel", "bucket", "animaltrap", "table", "coffin", "statue", "corpse",
    "weapon", "armor", "shoes", "shield", "helm", "gloves", "box", "bag", "bin",
    "armorstand", "weaponrack", "cabinet", "figurine", "amulet", "scepter", "ammo",
    "crown", "ring", "earring", "bracelet", "gem", "anvil", "corpsepiece", "remains",
    "meat", "fish", "fish_raw", "vermin", "pet", "seeds", "plant", "skin_tanned",
    "plant_growth", "thread", "cloth", "totem", "pants", "backpack", "quiver",
    "catapultparts", "ballistaparts", "siegeammo", "ballistaarrowhead", "trapparts",
    "trapcomp", "drink", "powder_misc", "cheese", "food", "liquid_misc", "coin",
    "glob", "rock", "pipe_section", "hatch_cover", "grate", "quern", "millstone",
    "splint", "crutch", "traction_bench", "orthopedic_cast", "tool", "slab", "egg",
    "book", "sheet", "branch", "boltthrowerparts"
};

std::optional<std::string> Overlay::translate_embark_list_item(const NativeEmbarkListItem &item) const {
    if (item.name.empty() || item.count < 1) return std::nullopt;
    const auto original = native_text_to_utf8(item.name);
    const std::string name = lower(original);
    const std::string key = "embark-list|" + std::to_string(item.type) + "|" +
        std::to_string(item.subtype) + "|" + std::to_string(item.material) + "|" +
        std::to_string(item.material_index) + "|" + item.builtin_solid_id + "|" +
        item.material_adjective + "|" + original;
    auto label = memoize_item_translation(key, [&]() -> std::optional<std::string> {
        // The native default case supplies an optional material followed by
        // "item", even when no concrete type is specified in the choice.
        if (item.type < 0 || size_t(item.type) >= std::size(embark_item_families)) {
            const std::string_view noun = name.ends_with("items") ? "items" : "item";
            if (name == noun) return "物品";
            if (name.size() > noun.size() && name.ends_with(noun) &&
                    name[name.size() - noun.size() - 1] == ' ') {
                const auto material = std::string_view(name).substr(0, name.size() - noun.size() - 1);
                if (auto target = translate_material_name(material, true)) return *target + "物品";
                return std::string(material) + "物品";
            }
            return std::nullopt;
        }
        if (!item.builtin_solid_id.empty())
            if (auto solid = RULESETS.translate_builtin_material_solid(item.builtin_solid_id)) return solid;
        const std::string scope = "::items::" + std::string(embark_item_families[item.type]);
        if ((item.type >= 36 && item.type <= 43 && item.type != 39) ||
                item.type == 11 || item.type == 12 || item.type == 14 || item.type == 22 ||
                item.type == 86) {
            // The renderer supplies an item_type and a material, even when
            // multiple choices have exactly the same abbreviated caption.
            if (!item.material_adjective.empty() && item.type >= 36 && item.type <= 43) {
                if (auto material = legends_raw_field(item.material_adjective,
                        "::materials::the_long_night::megastructure")) {
                    const auto noun = legends_raw_field(embark_item_families[item.type], scope + "::main");
                    if (noun) return *material + " " + *noun;
                }
            }
            if (auto craft = legends_raw_field(item.name, "::items::the_long_night::craft"))
                return craft;
        }
        if (item.type == 4 && item.material == 0 && item.material_index >= 0) {
            if (auto ore = translate_named_stone_material(name)) return ore;
            if (auto stone = RULESETS.translate_material_state(name, false)) return stone;
        }
        if (item.type == 5)
            if (auto wood = translate_wood_item_caption(item.name, false, true, true)) return wood;
        if (item.type == 13)
            if (auto instrument = translate_embark_instrument_item(item.name)) return instrument;
        if (item.type == 53)
            if (auto seed = translate_plant_seed_item_name(name)) return seed;
        if (item.type == 48)
            if (auto meat = legends_raw_field(item.name, scope)) return meat;
        if (item.type == 48 || item.type == 49 || item.type == 50 ||
                item.type == 54 || item.type == 56 || (item.type >= 69 && item.type <= 73))
            if (auto food = translate_embark_food_item({item.name})) return food;
        std::vector<size_t> origins;
        if (auto target = RULESETS.translate_with_origins(original, scope, origins);
                target && !target->empty() && *target != original) return target;
        // World-defined instrument parts, RAW names and project vocabulary
        // can extend the fixed item grammar. Use the one complete native noun.
        return translate_embark_equipment_item(item.name, -1, -1, item.name);
    });
    if (!label || label->empty() || item.count == 1) return label;
    std::string_view classifier = "件";
    switch (item.type) {
    case 0: case 2: case 4: case 58: classifier = "块"; break;
    case 1: case 3: case 37: case 41: case 42: case 44: case 74: case 88: classifier = "枚"; break;
    case 5: case 39: case 83: case 91: classifier = "根"; break;
    case 10: classifier = "条"; break;
    case 11: case 12: case 16: case 17: case 18: case 30: case 31:
    case 32: case 45: case 61: case 62: classifier = "个"; break;
    case 24: classifier = "把"; break;
    case 26: case 29: classifier = "双"; break;
    case 27: classifier = "面"; break;
    case 48: case 49: case 50: case 53: case 54: case 56:
    case 69: case 70: case 71: case 72: case 73: classifier = "份"; break;
    case 57: classifier = "卷"; break;
    case 82: classifier = "副"; break;
    case 90: classifier = "张"; break;
    default: break;
    }
    return std::to_string(item.count) + " " + std::string(classifier) + *label;
}

struct NativeEmbarkItemFrame {
    struct Row {
        int x, y, color;
        uintptr_t text;
        std::string source;
        std::shared_ptr<const NativeEmbarkListField> field;
        std::optional<NativeEmbarkListItem> item;
    };
    const unsigned char *grid = nullptr;
    int width = 0, height = 0;
    uintptr_t view = 0;
    int32_t page = -1;
    std::vector<Row> rows;
};

// A repeated Present must keep the same object identities as the original
// render, even when both visible labels ended with exactly the same dots.
static std::array<NativeEmbarkItemFrame, 2> g_native_embark_item_frames;

static const NativeEmbarkItemFrame *native_embark_list_frame(const graphicst *graphics) {
    if (!graphics || !graphics->screen) return nullptr;
    const auto *grid = graphics->screen;
    if (NativeTooltipPageScope::grid_origin(*graphics, 0)) {
        const auto *page = native_graphics();
        if (page) grid = page->screen;
    }
    for (const auto &frame : g_native_embark_item_frames)
        if (frame.grid == grid && frame.width == graphics->dimx &&
                frame.height == graphics->dimy) return &frame;
    // A resize can precede the first complete render. An identified list
    // with no captured writes must remain native, not enter grid discovery.
    if (graphics == native_graphics()) {
        int32_t page = -1;
        static const NativeEmbarkItemFrame empty{};
        if (native_embark_prepare_view(page) && page > 0) return &empty;
    }
    return nullptr;
}

bool Overlay::uses_native_embark_item_text() const {
    return native_embark_list_frame(gps_) && !embark_pause_menu_active_ && !embark_pause_snapshot_active_;
}

void Overlay::replace_native_embark_tab_glyphs(NativeUiLayerGrid &input) {
    if (embark_pause_menu_active_ || embark_pause_snapshot_active_ ||
            !gps_ || gps_->dimy < 4 || !gps_->screentexpos_anchored) return;
    int32_t page = -1;
    const auto view = native_embark_prepare_view(page);
    if (!view) return;
    auto &anchors = input.planes[0].textures[2];
    // Each native tab caption consists of one 1x2 anchored tile per byte.
    // The renderer captured its bounds and RAW label before the page body;
    // no letter recognition, atlas search or text-based panel selection.
    for (const auto &draw : captured_native_drawn_text_view(false)) {
        if (!draw.embark_skill || draw.embark_skill->view != view ||
                draw.embark_skill->page != page || draw.draw_grid != gps_->screen ||
                draw.draw_dimx != gps_->dimx || draw.draw_dimy != gps_->dimy) continue;
        for (const auto &tab : draw.embark_skill->tabs) {
            const int width = int(tab.label.size());
            if (tab.x < 0 || tab.x + width > gps_->dimx) continue;
            auto target = exact_literal_translation(tab.label);
            if (!target) target = translate_creature_descriptor(tab.label, true);
            if (!target || target->empty()) continue;
            for (int i = 0; i < width; ++i) {
                const size_t tile = size_t(tab.x + i) * gps_->dimy + 2;
                anchors[tile] = anchors[tile + 1] = 0;
            }
            Match caption{tab.x, 2, width, kNativeEmbarkResidentFieldRule, *target, tab.label};
            caption.layout_foreground_rgb = tab.color;
            caption.layout_x = tab.x;
            caption.layout_length = width;
            caption.layout_y = 2;
            caption.layout_pixel_y = std::max(1, gps_->tile_pixel_y / 4);
            caption.layout_prepared = true;
            prepared_matches_.push_back(std::move(caption));
        }
    }
}

static void capture_native_embark_item_frame(const graphicst *graphics) {
    auto &frames = g_native_embark_item_frames;
    if (!graphics || !graphics->screen) { frames = {}; return; }
    if (frames[0].grid != graphics->screen && (frames[0].grid || frames[1].grid == graphics->screen))
        std::swap(frames[0], frames[1]);
    frames[0] = {};
    NativeEmbarkItemFrame captured;
    captured.view = native_embark_prepare_view(captured.page);
    if (!captured.view || captured.page == 0) return;
    captured.grid = graphics->screen;
    captured.width = graphics->dimx;
    captured.height = graphics->dimy;
    std::lock_guard<std::mutex> lock(g_native_drawn_text_mutex);
    const auto epoch = g_embark_item_capture_epoch.load(std::memory_order_acquire);
    for (const auto &draw : g_native_drawn_text_rows) {
        if (!draw.embark_field || !draw.address || draw.editable_text || draw.squad_alias_target ||
                draw.embark_field->view != captured.view || draw.embark_field->page != captured.page ||
                draw.draw_epoch != epoch || draw.draw_grid != captured.grid ||
                draw.draw_dimx != captured.width || draw.draw_dimy != captured.height ||
                draw.x < 0 || draw.x >= captured.width || draw.y < 0 || draw.y >= captured.height ||
                draw.source.empty()) continue;
        captured.rows.push_back({draw.x, draw.y, draw.foreground_rgb, draw.address,
            draw.source, draw.embark_field, draw.embark_list_item});
    }
    frames[0] = std::move(captured);
}

std::optional<std::string> Overlay::translate_embark_animal(
        const NativeEmbarkAnimalChoice &animal) const {
    if (animal.label.empty()) return std::nullopt;
    auto name = translate_caste_juvenile(animal.label, animal.race, animal.caste, animal.profession);
    if (!name) name = legends_raw_field(animal.label, animal.count == 1
        ? "::creatures::name::the_long_night::singular" : "::creatures::name::the_long_night::plural");
    if (!name) name = translate_creature_descriptor(animal.label, true);
    if (!name || name->empty()) return std::nullopt;
    if (animal.profession == 98 || animal.profession == 99) {
        const auto purpose = RULESETS.compose_bound_rule("::creatures::caste::name::purpose",
            animal.profession == 98 ? "hunting " : "war ");
        if (!purpose) return std::nullopt;
        *name = *purpose + *name;
    }
    if (animal.sex == 0) *name += "，♀";
    else if (animal.sex == 1) *name += "，♂";
    return name;
}

std::vector<Match> Overlay::native_embark_list_matches(const NativeEmbarkItemFrame &frame,
        int only_y, const unsigned char *screen_override) const {
    using Kind = EmbarkItemField;
    using Part = NativeEmbarkAnimalChoice::Field;
    using Row = NativeEmbarkItemFrame::Row;
    std::vector<Match> result;
    if (!gps_ || !gps_->screen || (screen_override && screen_override != gps_->screen)) return result;

    // Pair only writes belonging to the same slot of the same producer.
    // Positions describe their original ink and clip, never their meaning.
    std::map<std::tuple<bool,int,int>,const Row *> counts;
    std::map<uintptr_t,const Row *> suffixes;
    const Row *points = nullptr;
    for (const auto &row : frame.rows) {
        const auto &f = *row.field;
        if (f.kind == Kind::Points) points = &row;
        if (f.kind == Kind::CostSuffix) suffixes[f.record] = &row;
        if (f.animal && f.animal->field == Part::Count) {
            const auto &a = *f.animal;
            counts[{a.available, a.index, a.choice}] = &row;
        }
    }
    for (const auto &row : frame.rows) {
        if (only_y >= 0 && only_y != row.y) continue;
        const auto &f = *row.field;
        std::optional<std::string> target;
        int x = row.x, end = x + int(row.source.size());
        int left = x, right = end;
        bool align_left = false;
        std::string source = row.source;
        const auto join = [&](const Row *next) {
            if (!next || next->y != row.y || next->x < end || next->x >= gps_->dimx) return false;
            source.resize(next->x - x, ' ');
            source += next->source;
            right = end = x + int(source.size());
            return true;
        };
        switch (f.kind) {
        case Kind::Item:
            if (!row.item || !row.item->record || row.item->record != f.record) continue;
            target = translate_embark_list_item(*row.item);
            left = f.left;
            right = f.right - 1;
            end = std::min(end, f.right);
            align_left = true;
            break;
        case Kind::Animal: {
            const auto &a = *f.animal;
            if (a.field != Part::Name) continue;
            target = translate_embark_animal(a);
            if (!target) continue;
            if (const auto it = counts.find({a.available, a.index, a.choice}); it != counts.end()) {
                const auto &count = *it->second;
                if (count.y != row.y || count.x > x || count.x + int(count.source.size()) > x) continue;
                *target = std::to_string(a.count) + " 只" + *target;
                source = count.source;
                source.resize(x - count.x, ' ');
                source += row.source;
                x = count.x;
            }
            left = x;
            right = a.right - 1;
            end = std::min(end, a.right);
            align_left = true;
            break;
        }
        case Kind::Category:
            if (const auto label = translate_embark_item_category(row.source)) target = std::string(*label);
            if (f.left >= 0 && f.right >= end && f.right < gps_->dimx) {
                left = f.left + 1;
                right = f.right;
            }
            break;
        case Kind::Cost:
        case Kind::CostNumber: {
            if (f.kind == Kind::CostNumber) {
                const auto it = suffixes.find(f.record);
                if (it == suffixes.end() || !join(it->second)) continue;
            }
            // DF has already evaluated the civilization's price. Preserve
            // the producer's decimal exactly, including discounts.
            const auto n = row.source.find_first_not_of("0123456789");
            if (!n) continue;
            target = row.source.substr(0, n) + " 点";
            right = x + 9;
            break;
        }
        case Kind::PointsLabel:
            if (points && points->field->number == f.number && join(points))
                target = "剩余点数：" + std::to_string(f.number);
            break;
        case Kind::Points:
        case Kind::CostSuffix:
            continue;
        case Kind::Title: {
            const auto text = trim_view(row.source);
            for (const std::string_view prefix : {"Prepare for the Journey to ", "Prepare for the Expedition to "}) {
                if (!text.starts_with(prefix)) continue;
                const auto place = trim_view(text.substr(prefix.size()));
                auto name = contains_cjk_utf8(place) ? std::optional<std::string>(native_text_to_utf8(place))
                    : translate_procedural_fragment(std::string(place), true);
                if (name) target = "准备前往" + *name;
                break;
            }
            break;
        }
        case Kind::Header:
        case Kind::Control:
        case Kind::Tab:
            target = exact_literal_translation(trim_view(row.source));
            if (!target && f.kind == Kind::Tab) target = translate_creature_descriptor(row.source, true);
            break;
        }
        end = std::min(end, gps_->dimx);
        right = std::min(right, gps_->dimx);
        if (!target || target->empty() || x >= end || left < 0 || left >= right) continue;
        source.resize(end - x);
        Match m{x, row.y, end - x, kNativeEmbarkItemRule, std::move(*target), std::move(source)};
        m.native_embark_top = false;
        m.layout_left = align_left;
        m.layout_x = left;
        m.layout_y = row.y;
        m.layout_length = right - left;
        m.layout_clip_right = right;
        m.layout_foreground_rgb = row.color;
        m.layout_line_height_pixels = gps_->tile_pixel_y;
        m.layout_prepared = m.layout_fixed_baseline = true;
        if (f.kind == Kind::Category && f.number != 0) {
            const int top = row.y - (f.number == 2);
            const auto other = std::find_if(frame.rows.begin(), frame.rows.end(), [&](const Row &r) {
                return r.field->kind == Kind::Category && r.field->number == 3 - f.number &&
                    r.text == row.text && r.y == top + (f.number == 1);
            });
            if (other != frame.rows.end()) {
                m.native_split_top_y = top;
                m.native_split_text = true;
                m.native_split_duplicate = f.number == 2;
                m.layout_fixed_baseline = false;
            }
        }
        result.push_back(std::move(m));
    }
    return result;
}
