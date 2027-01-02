// The two loadout tabs share a balance, but each list has its own writers.
// Only join submissions of the same native row, never the contents of a
// screen cell. In particular the selected item temporary is reused for its
// price and every choice can have the same clipped spelling.
void Overlay::append_native_adventure_loadout(uintptr_t owner, int32_t tab,
        const std::vector<const NativeDrawnTextRow *> &draws,
        const NativeAdventureProfileFields &field) const {
    using Row = NativeDrawnTextRow;
    const bool pets = tab == 11;
    const auto complete = [](const Row &row) -> const std::string & {
        return row.complete_source.empty() ? row.source : row.complete_source;
    };
    const auto literal = [&](const Row &row, int width, bool left = false) {
        if (auto target = exact_literal_translation(complete(row)))
            field(row, row.source, std::move(*target), width, left);
    };
    const auto adjacent = [](const Row &a, const Row *b) {
        return b && b->draw_epoch == a.draw_epoch && b->y == a.y &&
            b->x == a.x + static_cast<int>(a.source.size());
    };
    const auto below = [](const Row &a, const Row *b) {
        return b && b->draw_epoch == a.draw_epoch && b->x == a.x && b->y == a.y + 1;
    };
    struct Entry {
        const Row *name = nullptr, *price = nullptr, *unit = nullptr;
    };
    struct Category {
        const Row *label = nullptr, *second = nullptr;
    };
    struct Pet {
        const Row *name = nullptr, *gloss = nullptr, *kind = nullptr;
    };
    std::map<int, Entry> selected, available;
    std::map<int, Category> groups, choices;
    std::map<int, Pet> companions;
    const Row *balance = nullptr, *amount = nullptr, *choice_heading = nullptr;
    for (const auto *draw : draws) {
        const auto site = draw->adventure_setup_writer;
        const int y = draw->y;
        if (site == 0x630dc9) { balance = draw; continue; }
        if (site == 0x630e0c) { amount = draw; continue; }
        if (pets) {
            switch (site) {
            case 0x6332ee: case 0x6333de: literal(*draw, 22); break;
            case 0x6337d5: companions[y].name = draw; break;
            case 0x63388b: companions[y - 1].gloss = draw; break;
            case 0x6339d0: companions[y - 2].kind = draw; break;
            case 0x633f50: available[y].name = draw; break;
            case 0x634017: available[y].price = draw; break;
            }
            continue;
        }
        switch (site) {
        case 0x630eff: literal(*draw, 27); break;
        case 0x631427: choice_heading = draw; [[fallthrough]];
        case 0x630fda: case 0x631091: // quality legend, after the arrow icons
        case 0x6313bb:
            literal(*draw, static_cast<int>(draw->source.size())); break;
        case 0x63169f: case 0x6316df: groups[y].label = draw; break;
        case 0x63171d: groups[y - 1].second = draw; break;
        case 0x631ac6: selected[y].name = draw; break;
        case 0x631ba6: selected[y].price = draw; break;
        case 0x63257b: choices[y].label = draw; break;
        case 0x6325f9: choices[y - 1].second = draw; break;
        case 0x632b81: available[y].name = draw; break;
        case 0x632bf3: available[y].price = draw; break;
        case 0x632c20: available[y].unit = draw; break;
        }
    }
    if (balance) {
        std::string ink = balance->source;
        std::string target = "剩余装备与宠物点数：";
        if (adjacent(*balance, amount)) {
            ink += amount->source;
            target += amount->source;
        }
        field(*balance, ink, std::move(target), static_cast<int>(ink.size()), false);
    }

    const auto category = [&](const Row &row) -> std::optional<std::string> {
        const auto key = trim_view(complete(row));
        if (auto label = exact_literal_translation(key)) return label;
        if (auto label = translate_embark_item_category(key)) return std::string(*label);
        return std::nullopt;
    };
    // Classic submits a single title. Graphics submits two halves, either
    // of which can be outside the selected-items scroll viewport.
    for (const auto &[y, group] : groups) {
        const auto &first = *(group.label ? group.label : group.second);
        const auto target = category(first);
        if (!target) continue;
        const bool split = group.label && below(first, group.second);
        field(first, first.source, *target, std::max(24, int(first.source.size())), true, split ? 2 : 1);
        if (split) field(*group.second, group.second->source, {}, int(group.second->source.size()));
    }
    // A red restriction is a second caption, not the lower half of the
    // category name. Center the pair inside its original three-row button.
    for (const auto &[y, choice] : choices) {
        // The supplier centers its heading seven cells left of the panel
        // midpoint. A scrollbar takes two columns out of the button.
        const int x = (choice.label ? choice.label : choice.second)->x;
        const int category_width = choice_heading && choice_heading->x - x == 5 ? 26 : 24;
        const bool pair = choice.label && below(*choice.label, choice.second);
        for (const auto *draw : {choice.label, choice.second}) {
            if (!draw) continue;
            auto target = draw == choice.label ? category(*draw) : exact_literal_translation(complete(*draw));
            if (!target) continue;
            auto *m = field(*draw, draw->source, std::move(*target), category_width, false);
            if (!m || !pair || y < 1 || draw->x < 2) continue;
            const SDL_Rect box{draw->x - 2, y - 1, category_width + 4, 3};
            m->native_picture_caption_box = box;
            m->layout_native_clip = native_setup_layer_pixels(*gps_, box);
            --m->layout_y;
            m->layout_pixel_y = gps_->tile_pixel_y / 2;
        }
    }

    const auto animal = [&](const Row &row) -> std::optional<std::string> {
        std::string_view label = complete(row);
        const auto sex = take_unit_sex_suffix(label);
        auto name = translate_creature_descriptor(label, true);
        if (!name) name = legends_raw_field(label, "::creatures::name::the_long_night::singular");
        if (!name) return std::nullopt;
        return *name + sex;
    };
    const auto item = [&](const Row &row) {
        const auto &source = complete(row);
        return memoize_item_translation("setup-equipment|" + source, [&]() -> std::optional<std::string> {
            // Keep the original spelling for mod IDs, quality marks and
            // quantities. All fallbacks consume the same complete object.
            if (auto target = translate_inventory_item_name(source, -1, -1)) return target;
            if (auto target = translate_embark_food_item({source})) return target;
            return translate_embark_equipment_fields({source}, -1, true);
        });
    };
    const auto entries = [&](const std::map<int, Entry> &list) {
        for (const auto &[y, entry] : list) {
            const auto *price = entry.price;
            if (const auto *name = entry.name) {
                // The two native loops reserve different amounts of room
                // for controls. Both end the name one cell before the cost.
                const int width = price && price->draw_epoch == name->draw_epoch && price->x > name->x
                    ? price->x - name->x - 1 : static_cast<int>(name->source.size());
                if (auto target = pets ? animal(*name) : item(*name))
                    field(*name, name->source, std::move(*target), width);
            }
            if (!price) continue;
            std::string ink = price->source;
            if (adjacent(*price, entry.unit)) ink += entry.unit->source;
            if (!is_embark_point_cost(ink)) continue;
            const auto number = trim_view(ink);
            field(*price, ink, std::string(number.substr(0, number.find(' '))) + " 点", 9, false);
        }
    };
    entries(selected);
    entries(available);
    if (companions.empty()) return;

    // A selected pet begins with its language_name. Use the same native
    // spelling and meaning as the character header, indexed by the game's
    // clamped three-row scroll offset, never by a visible English name.
    const auto member = [&](std::string_view name, size_t size) {
        return native_history_object_member(owner, "setup_character_info", name, size);
    };
    NativeBorrowedVector<uintptr_t> animals;
    int32_t scroll = 0;
    const bool known = native_history_read_vector(member("pet", sizeof(animals)), animals) &&
        animals.valid(4096) && native_history_copy(member("selected_pet_l", sizeof(scroll)), scroll);
    const int capacity = std::max(0, (static_cast<int>(gps_->dimy) - 21) / 3);
    const int count = known ? static_cast<int>(animals.size()) : 0;
    const int first = std::clamp<int>(scroll, 0, std::max(0, count - capacity));
    const int right = (static_cast<int>(gps_->dimx) - 1) / 2 - (count > capacity ? 4 : 2) - 5;
    for (const auto &[y, pet] : companions) {
        if (pet.name && below(*pet.name, pet.gloss)) {
            const auto &quoted = complete(*pet.gloss);
            if (quoted.size() >= 2 && quoted.front() == '"' && quoted.back() == '"') {
                const int index = first + (y - 16) / 3;
                const auto identity = known && y >= 16 && index < count
                    ? native_history_vector_at(animals, index) : uintptr_t{};
                auto [name, gloss] = native_adventure_name_pair(identity, complete(*pet.name),
                    quoted.substr(1, quoted.size() - 2));
                field(*pet.name, pet.name->source, std::move(name), right - pet.name->x);
                field(*pet.gloss, pet.gloss->source, std::move(gloss), right - pet.gloss->x);
            }
        }
        if (pet.kind) {
            if (auto target = animal(*pet.kind))
                field(*pet.kind, pet.kind->source, std::move(*target), right - pet.kind->x);
        }
    }
}
