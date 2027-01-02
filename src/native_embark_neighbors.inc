// The two choose-start branches refresh def_candidate and call the same
// renderer after their last metal writer. Follow those native calls, rather
// than treating an RVA in one distribution as a portable text identifier.
static uintptr_t native_embark_site_view() {
    const auto view = native_current_viewscreen();
    return view && native_history_object_is(view, "viewscreen_choose_start_sitest") ? view : 0;
}

struct NativeEmbarkNeighborWriters {
    uintptr_t first = 0, second = 0, heading = 0, name = 0, summary = 0, travel = 0;
};

static NativeEmbarkNeighborWriters native_embark_neighbor_writers() {
    const auto call_target = [](uintptr_t at) -> uintptr_t {
        uint8_t opcode = 0;
        int32_t displacement = 0;
        if (!at || !native_history_copy(at, opcode) || opcode != 0xe8 ||
                !native_history_copy(at + 1, displacement)) return 0;
        return at + 5 + displacement;
    };
    const auto a = native_ui_semantic_address(0x104af98);
    const auto b = native_ui_semantic_address(0x104eb8d);
    const auto addst = native_ui_semantic_address(0xad9960);
    if (!a || !b || !addst) return {};
    const auto first = a + 0x118, second = b + 0x11c;
    const auto render = call_target(first);
    if (!render || render != call_target(second)) return {};
    for (const auto offset : {0x10c, 0x276, 0x6ae, 0x986})
        if (call_target(render + offset) != addst) return {};
    return {first + 5, second + 5, render + 0x111, render + 0x27b,
        render + 0x6b3, render + 0x98b};
}

// The short-label branch has room for finer estimates. Keep the game's
// precision; never disclose an exact headcount in place of an estimate.
static std::string native_embark_population(int32_t count, bool detailed) {
    if (!detailed) return count < 24 ? "few" : count < 200 ? "dozens" :
        count < 2000 ? "hundreds" : "thousands";
    if (count < 10) return "few";
    if (count < 25) return "few dozen";
    if (count < 80) return "some dozens";
    if (count < 120) return "a hundred";
    if (count < 175) return "over a hundred";
    if (count < 250) return "a few hundred";
    if (count < 750) return "hundreds";
    if (count < 1500) return "a thousand";
    if (count < 9500) return std::to_string((count + 500) / 1000) + "k";
    if (count < 95000) return std::to_string((count + 5000) / 10000) + "0k";
    if (count < 150000) return "hundred thousand";
    if (count < 950000) return "hundred thousands";
    if (count < 1500000) return "one million";
    return "millions";
}

// Site governments show the first qualifying linked site's category. This
// is NOT necessarily the site used to calculate the travel bearing.
static std::string native_embark_government_kind(uintptr_t base, uintptr_t entity) {
    NativeBorrowedVector<uintptr_t> links;
    if (!native_history_read_vector(native_history_object_member(entity,
            "historical_entity", "site_links", sizeof(links)), links) || links.size() > 4096)
        return {};
    for (size_t i = 0; i < links.size(); ++i) {
        const auto link = native_history_vector_at(links, i);
        uint32_t flags = 0;
        int32_t id = -1;
        if (!link || !native_history_copy(native_history_object_member(link,
                "entity_site_link", "flags", sizeof(flags)), flags)) return {};
        if (!(flags & 7)) continue;
        if (!native_history_copy(native_history_object_member(link,
                "entity_site_link", "target", sizeof(id)), id)) return {};
        const auto site = native_history_find_subject(base, NativeHistoryObjectKind::Site, id);
        if (!site) continue;
        NativeHistoryEventData data;
        if (!native_history_site_type(site, data, "site")) return {};
        const auto label = data.texts.find("site.label");
        return label == data.texts.end() ? std::string{} : label->second;
    }
    return {};
}

static std::shared_ptr<const NativeEmbarkNeighbor> capture_native_embark_neighbor(
        uintptr_t caller, uintptr_t source) {
    if (!caller || !source) return {};
    static const auto writers = native_embark_neighbor_writers();
    using Field = NativeEmbarkNeighbor::Field;
    Field field;
    if (caller == writers.heading) field = Field::Heading;
    else if (caller == writers.name) field = Field::Name;
    else if (caller == writers.summary) field = Field::Summary;
    else if (caller == writers.travel) field = Field::Travel;
    else return {};

    // The NativeString belongs to this live renderer frame. Its parent
    // return address, saved viewscreen and loop bound must all agree.
    const uintptr_t frame = source + (field == Field::Name || field == Field::Travel ? 0x31 : 0x11);
    uintptr_t parent = 0, view = 0;
    size_t count = 0, index = 0;
    if (source < 0x61 || source > UINTPTR_MAX - 0x90 ||
            !native_history_copy(frame + 0x57, parent) ||
            (parent != writers.first && parent != writers.second) ||
            !native_history_copy(frame - 0x41, view) || !view || view != native_embark_site_view() ||
            (g_native_embark_site_owner && view != g_native_embark_site_owner) ||
            !native_history_copy(frame - 0x49, index) ||
            !native_history_copy(frame - 0x39, count) || index >= count) return {};
    const auto vector = [&](std::string_view member, auto &values) {
        return native_history_copy(native_history_object_member(view,
            "viewscreen_choose_start_sitest", member, sizeof(values)), values) &&
            values.valid() && values.size() == count;
    };
    NativeBorrowedVector<uintptr_t> entities, sites;
    if (!vector("def_candidate", entities) || !vector("def_candidate_near_st", sites)) return {};
    auto fact = std::make_shared<NativeEmbarkNeighbor>();
    fact->field = field;
    fact->view = view;
    fact->index = index;
    fact->entity = native_history_vector_at(entities, index);
    fact->site = native_history_vector_at(sites, index);
    if (!fact->entity || !fact->site || !native_history_copy(frame - 0x5d, fact->left) ||
            !native_history_copy(frame - 0x4d, fact->right) ||
            fact->left < 0 || fact->right < fact->left) return {};
    const auto number = [&](std::string_view member, int32_t &out) {
        NativeBorrowedVector<int32_t> values;
        return vector(member, values) && native_history_copy(
            reinterpret_cast<uintptr_t>(values.begin) + index * sizeof(out), out);
    };
    if (field == Field::Name) {
        const auto base = native_history_profile_base();
        int16_t type = -1, race = -1;
        if (!native_history_copy(native_history_object_member(fact->entity,
                "historical_entity", "type", sizeof(type)), type)) return fact;
        fact->government = type == 1;
        if (fact->government) fact->label = native_embark_government_kind(base, fact->entity);
        else if (native_history_copy(native_history_object_member(fact->entity,
                "historical_entity", "race", sizeof(race)), race))
            capture_native_history_creature_label(base, race, -1, true, fact->label, false);
    } else if (field == Field::Summary) {
        size_t name_length = 0;
        int32_t population = 0;
        // The name NativeString is still alive in the neighboring slot.
        if (native_history_copy(frame - 0x21, name_length) &&
                number("def_candidate_pop", population) &&
                number("def_candidate_state", fact->relation))
            fact->population = native_embark_population(population, name_length < 10);
    } else if (field == Field::Travel) {
        int32_t distance = 0;
        if (number("def_candidate_mindist", distance))
            native_embark_neighbor_travel(view, fact->site, distance,
                fact->direction, fact->duration, fact->days);
    }
    return fact;
}
