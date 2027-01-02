// The detailed and overview branches use different stack temporaries.
// Identify a field at addst, while the view, NativeString and iterator are
// all live. The offsets below are call *starts*, relative to the branch's
// relocated metal writer; the hook receives the return address.
static std::shared_ptr<const NativeEmbarkReport> capture_native_embark_report(
        uintptr_t caller, uintptr_t source, uintptr_t view) {
    if (!caller || !source || !view) return {};
    static const auto a = native_ui_semantic_address(0x104af98);
    static const auto b = native_ui_semantic_address(0x104eb8d);
    const bool detailed = a && caller >= a - (0x6318 - 0x33bd) && caller <= a + (0x63e4 - 0x6318);
    if (!detailed && (!b || caller < b - (0x9f0d - 0x7251) || caller > b + (0x9fdc - 0x9f0d)))
        return {};
    const auto at = detailed ? caller - (a - 0x6318) - 5 : caller - (b - 0x9f0d) - 5;
    using Field = NativeEmbarkReport::Field;
    NativeEmbarkReport report{};
    switch (at) {
    case 0x33b8: case 0x724c: report.field = Field::Region; break;
    case 0x3428: case 0x72bb: report.field = Field::Landmass; break;
    case 0x40b4: case 0x7f3e: report.field = Field::Temperature; break;
    case 0x42f3: case 0x8172: report.field = Field::Trees; break;
    case 0x44fd: case 0x837e: report.field = Field::Vegetation; break;
    case 0x46b3: case 0x853b: report.field = Field::Surroundings; break;
    case 0x4b11: case 0x8985: report.field = Field::SiteNative; break;
    case 0x4b6b: case 0x89df: report.field = Field::OpenQuote; break;
    case 0x4b91: case 0x8a05: report.field = Field::SiteGloss; break;
    case 0x4bbe: case 0x8a32: report.field = Field::CloseQuote; break;
    case 0x4d06: case 0x8b7a: report.field = Field::SiteType; break;
    case 0x4f17: case 0x8d4e: report.field = Field::Road; break;
    case 0x4f7a: case 0x8db0: report.field = Field::Roads; break;
    case 0x50da: case 0x8ea3: report.size = RiverSize::MajorRiver; break;
    case 0x5138: case 0x8f01: report.size = RiverSize::River; break;
    case 0x518b: case 0x8f54: report.size = RiverSize::MinorRiver; break;
    case 0x51ef: case 0x8fb6: report.size = RiverSize::Stream; break;
    case 0x5231: case 0x8ff8: report.size = RiverSize::Brook; break;
    case 0x5322: case 0x90e9: report.field = Field::RiverName; break;
    case 0x5522: case 0x5601: case 0x91eb: report.field = Field::Peak; break;
    case 0x624f: case 0x6313: case 0x9e40: case 0x9f08: report.field = Field::Metal; break;
    case 0x570d: case 0x5d0b: case 0x5d47: case 0x5dc8: case 0x5dff: case 0x5e9b:
    case 0x5ee4: case 0x5f2d: case 0x5f76: case 0x5fc0: case 0x6050: case 0x608a:
    case 0x60f8: case 0x63df: case 0x92e0: case 0x98f5: case 0x9931: case 0x99b5:
    case 0x99ec: case 0x9a88: case 0x9ad1: case 0x9b1a: case 0x9b63: case 0x9bad:
    case 0x9c3d: case 0x9c77: case 0x9ce5: case 0x9fd7: report.field = Field::Resource; break;
    default: {
        // Each switch arm emits exactly one of the producer's enum literals.
        const auto arm = [at](uintptr_t first, uintptr_t last) { return at >= first && at <= last; };
        if (arm(0x34e9, 0x4037) || arm(0x7374, 0x7ec2)) report.field = Field::Biome;
        else if (arm(0x410e, 0x4288) || arm(0x7f98, 0x810c)) report.field = Field::Temperature;
        else if (arm(0x4371, 0x4498) || arm(0x81ee, 0x8318)) report.field = Field::Trees;
        else if (arm(0x456f, 0x464e) || arm(0x83f0, 0x84d2)) report.field = Field::Vegetation;
        else if (arm(0x471a, 0x4975) || arm(0x85a5, 0x8800)) report.field = Field::Surroundings;
        else return {};
        report.value = report.field != Field::Biome;
        break;
    }
    }
    if (report.size != RiverSize::Unknown) report.field = Field::RiverLabel;
    const bool heading = report.field == Field::Region || report.field == Field::Landmass;
    const bool site = report.field == Field::SiteNative || report.field == Field::SiteGloss ||
        report.field == Field::SiteType;
    if (heading || site) {
        const uintptr_t temporary = report.field == Field::Region ? (detailed ? 0x730 : 0x5f0) :
            report.field == Field::Landmass ? (detailed ? 0x710 : 0x750) :
            report.field == Field::SiteType ? (detailed ? 0x4f0 : 0x550) :
            (detailed ? 0x590 : 0x570);
        if (source < temporary + 0x8c) return {};
        const auto frame = source - temporary;
        uintptr_t owner = 0;
        int32_t edge = 0;
        if (!native_history_copy(frame - 0x60, owner) || view != owner ||
                !native_history_copy(frame - 0x28, edge) || edge < 37 || edge > 1001) return {};
        report.left = edge - 37;
        report.right = edge - 1;
        if (heading) {
            report.name = capture_native_embark_region(frame, detailed, report.field == Field::Landmass);
        } else {
            uintptr_t it = 0, address = 0;
            NativeHistoryName name;
            const auto base = native_history_profile_base();
            if (base && native_history_copy(frame + (detailed ? 0x28 : 0x48), it) && it &&
                    native_history_copy(it, address) && address &&
                    capture_native_history_name(base, address, name) &&
                    capture_native_history_site_name_context(base, address, name))
                report.name = std::make_shared<const NativeHistoryName>(std::move(name));
        }
    }
    return std::make_shared<const NativeEmbarkReport>(std::move(report));
}
