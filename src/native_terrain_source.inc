// PE terrain formatter: the look list and ViewSheets pass different
// coordinates to the same tile formatter. Follow its block/column indices
// while the caption is live. Only owned names survive this call.
namespace native_terrain {
struct Part {
    const char *member;
    const char *standard;
};

static Part tree_part(unsigned t) {
    const auto in = [t](unsigned a, unsigned b) { return a <= t && t <= b; };
    if (in(91,92) || in(131,132)) return {"root_name", "roots"};
    if (in(93,106) || in(133,146) || in(185,214) || in(216,217))
        return {"trunk_name", "trunk"};
    if (in(107,108) || in(111,114) || in(147,154) || in(175,184) || in(218,225))
        return {"heavy_branch_name", "thick branches"};
    if (in(109,110)) return {"light_branch_name", "smooth branches"};
    if (t == 115 || t == 155) return {"light_branch_name", "branches"};
    if (t == 116 || t == 156) return {"twig_name", "twigs"};
    if (in(7,18) || in(20,23) || t == 31 || t == 33 || t == 48 || t == 64 ||
            t == 66 || in(68,69) || in(77,78) || in(84,88) || in(117,130) ||
            in(157,171) || t == 226) return {"cap_name", "cap"};
    return {};
}

static uintptr_t pointer(uintptr_t table, int index = 0) {
    uintptr_t result = 0;
    if (!table || index < 0 || size_t(index) > (UINTPTR_MAX - table) / sizeof(result) ||
            !native_history_copy(table + index * sizeof(result), result)) return 0;
    return result;
}

static bool occupies(uintptr_t tree, int dx, int dy, int dz) {
    std::array<int32_t, 3> dims{};
    if (!tree || !native_history_copy(tree + 0x28, dims)) return false;
    const auto [height, width, depth] = dims;
    if (width <= 0 || width > 256 || depth <= 0 || depth > 256 || dz >= height) return false;
    const int u = dx + width / 2, v = dy + depth / 2;
    if (u < 0 || u >= width || v < 0 || v >= depth) return false;
    const int index = v * width + u;
    // The upper body has word tiles; the underground layers are byte
    // tiles in reverse Z order. A blocked cell (bit 7 alone) isn't a part.
    if (dz < 0) {
        int32_t roots = 0;
        if (!native_history_copy(tree + 0x40, roots) || -dz > roots) return false;
        const auto layer = pointer(pointer(tree + 0x38), -dz - 1);
        uint8_t flags = 0;
        return layer && native_history_copy(layer + index, flags) && (flags & 0x7f);
    }
    const auto layer = pointer(pointer(tree), dz);
    uint16_t flags = 0;
    return layer && native_history_copy(layer + 2 * index, flags) && (flags & 0xff7f);
}

static int plant_at(int x, int y, int z, bool tree_part) {
    // Each 48x48 region owns one plant vector at its first block column.
    const auto columns = pointer(native_history_global(0x23d14f0 + 0x116bd8));
    const auto column = pointer(pointer(columns, x / 48 * 3), y / 48 * 3);
    NativeBorrowedVector<uintptr_t> plants;
    if (!column || !native_history_read_vector(column + 0x1a68, plants) ||
            !plants.valid(16384) || !plants.size()) return -1;
    std::vector<uintptr_t> objects(plants.size());
    if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(plants.begin),
            objects.data(), objects.size() * sizeof(uintptr_t))) return -1;
    for (const auto plant : objects) {
        std::array<int16_t, 5> header{};
        if (!plant || !native_history_copy(plant, header)) continue;
        const auto [type, species, px, py, pz] = header;
        if (species < 0 || type < 0 || type > 3) continue;
        if (px == x && py == y && pz == z) return species;
        if (tree_part && type < 2 && occupies(pointer(plant + 0x40),
                x % 48 - px % 48, y % 48 - py % 48, z - pz)) return species;
    }
    return -1;
}

static int grass_at(uintptr_t block, int tile) {
    NativeBorrowedVector<uintptr_t> events;
    const auto base = native_history_profile_base();
    if (!base || !native_history_read_vector(block + 8, events) || !events.valid(4096)) return -1;
    const auto grass = base + (native_pe_classic() ? 0x1671610 : 0x1677870);
    for (size_t i = 0; i < events.size(); ++i) {
        const auto event = native_history_vector_at(events, i);
        uint8_t amount = 0;
        int32_t id = -1;
        if (event && pointer(event) == grass && native_history_copy(event + 12 + tile, amount) &&
                amount && native_history_copy(event + 8, id)) return id;
    }
    return -1;
}

static std::shared_ptr<const NativeTerrainPlant> capture(int x, int y, int z) {
    std::array<int32_t, 3> bounds{};
    if (!native_history_copy(native_history_global(0x23d14f0 + 0x116bec), bounds) ||
            x < 0 || y < 0 || z < 0 || x >= bounds[0] || y >= bounds[1] || z >= bounds[2] ||
            x > INT16_MAX || y > INT16_MAX || z > INT16_MAX) return {};
    const auto blocks = pointer(native_history_global(0x23d14f0 + 0x116bb8));
    const auto block = pointer(pointer(pointer(blocks, x >> 4), y >> 4), z);
    const int index = (x & 15) * 16 + (y & 15);
    uint16_t t = 0;
    if (!block || !native_history_copy(block + 0xa0 + 2 * index, t)) return {};
    const auto part = tree_part(t);
    const bool grass = (t >= 49 && t <= 54) || (t >= 229 && t <= 232) ||
        (t >= 344 && t <= 347) || (t >= 383 && t <= 386) || (t >= 390 && t <= 397);
    if (!part.member && !grass && t != 34 && t != 389 && t != 227 && t != 388) return {};
    const int species = grass ? grass_at(block, index) : plant_at(x, y, z, part.member != nullptr);
    NativeBorrowedVector<uintptr_t> raws;
    if (species < 0 || !native_history_read_vector(native_history_global(0x24ec8f8), raws)) return {};
    const auto raw = native_history_vector_at(raws, species);
    if (!raw) return {};
    const auto field = [raw](const char *key, std::string &out) {
        return native_history_copy_string(native_history_object_member(raw,
            "plant_raw", key, sizeof(NativeString)), out) && out.size() <= 1024;
    };
    auto out = std::make_shared<NativeTerrainPlant>();
    if (!field("id", out->id) || out->id.empty() || !field("name", out->name) ||
            out->name.empty() || !field("name_plural", out->plural)) return {};
    if (part.member) {
        if (!field(part.member, out->part)) return {};
        if (out->part.empty()) out->part = part.standard;
    }
    NativeBorrowedVector<uintptr_t> growths;
    if (native_history_read_vector(native_history_object_member(raw, "plant_raw",
            "growths", sizeof(growths)), growths) && growths.valid(256)) {
        for (size_t i = 0; i < growths.size(); ++i) {
            const auto growth = native_history_vector_at(growths, i);
            NativeTerrainPlant::Growth g;
            if (!growth || !native_history_copy_string(growth, g.id) || g.id.empty() ||
                    !native_history_copy_string(growth + 0x20, g.name) || g.name.empty() ||
                    !native_history_copy_string(growth + 0x40, g.plural)) continue;
            out->growths.push_back(std::move(g));
        }
    }
    return out;
}

static void look(NativeMapHoverContext &context, uintptr_t record) noexcept {
    if (context.kind != NativeMapHoverKind::Terrain) return;
    try {
        std::array<int16_t, 3> pos{};
        if (native_history_copy(record + 0x1c, pos))
            context.plant = capture(pos[0], pos[1], pos[2]);
    } catch (...) {}
}

static void sheet(NativeMapHoverContext &context, const NativeString *source, int &right) {
    // Terrain title only: its formatter writes the temporary at rsp+46c0;
    // the same render frame retains this sheet at rsp+b260.
    const auto text = reinterpret_cast<uintptr_t>(source);
    if (!text || text < 0x46c0 || text > UINTPTR_MAX - 0x6ba0) return;
    const uintptr_t frame = text - 0x46c0;
    const auto owner = pointer(frame + 0xb260);
    uint8_t open = 0;
    if (!owner || (g_native_character_owner && owner != g_native_character_owner) ||
            !native_history_copy(owner, open) || open != 1) return;
    int32_t edge = 0;
    if (native_history_copy(frame + 0x108, edge) && edge > 0 && edge <= right) right = edge;
    std::array<int32_t, 3> pos{};
    if (native_history_copy(native_history_object_member(owner, "view_sheets_interfacest",
            "viewing_x", sizeof(int32_t)), pos)) context.plant = capture(pos[0], pos[1], pos[2]);
}
} // namespace native_terrain
