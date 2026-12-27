// The performance chooser's enum owns each caption's semantic kind. Borrow
// the original list_name before print_name is shortened for the native view.
static bool capture_native_history_subject_title_fields(const void *event,
    const void *context, NativeHistoryEventData &title);
static uintptr_t native_performance_form_subject(uintptr_t base, uintptr_t perform,
    int32_t type, int32_t id);

static std::shared_ptr<const NativeHistoryName> capture_performance_form_name(
        uintptr_t base, uintptr_t form) {
    if (!base || !form || form > UINTPTR_MAX - 8) return {};
    auto name = std::make_shared<NativeHistoryName>();
    if (!capture_native_history_name(base, form + 8, *name) || !name->has_name) return {};
    return name;
}

static uintptr_t native_performance_form_by_id(int32_t name_type, int32_t id) {
    if (id < 0) return 0;
    const uintptr_t vector = name_type == 44 ? native_history_global(0x24e7ec8) :
        name_type == 45 ? native_history_global(0x24e7ef8) :
        name_type == 46 ? native_history_global(0x24e7f28) : 0;
    uintptr_t form = 0;
    return vector && native_history_find_structure_id(vector, 0, id, form) ? form : 0;
}

static uintptr_t native_performance_quoted_work(int32_t id, std::string &title) {
    uintptr_t work = 0;
    if (id < 0 || !native_history_find_structure_id(native_history_global(0x24e7cb8),
            0, id, work) || !work) return 0;
    native_history_copy_string(native_history_object_member(work, "written_content",
        "title", sizeof(NativeString)), title);
    return work;
}

static std::shared_ptr<const NativeFormDescription> capture_native_form_description(
        uintptr_t base, uintptr_t form, int32_t name_type) {
    if (!base || !form || name_type < 44 || name_type > 46) return {};
    auto result = std::make_shared<NativeFormDescription>();
    result->name_type = name_type;
    if (!native_history_copy(form, result->form_id)) return {};
    result->name = capture_performance_form_name(base, form);
    // 4eac30..4eae36: the musical work takes precedence over the form ID.
    // Either route can supply a performed poem, never the dance's own title.
    const auto read = [](uintptr_t object, std::string_view type, std::string_view member,
                         auto &value) {
        return native_history_copy(native_history_object_member(
            object, type, member, sizeof(value)), value);
    };
    uintptr_t music = name_type == 45 ? form : 0;
    if (name_type == 46) {
        uint32_t flags = 0;
        result->acts_out_music = read(form, "dance_form", "dance_flags", flags) && (flags & 1);
        if (!read(form, "dance_form", "music_written_content_id", result->music_work_id)) return result;
        if (result->music_work_id >= 0) {
            const auto work = native_performance_quoted_work(result->music_work_id, result->music_title);
            int32_t genre = -1;
            if (!work || !read(work, "written_content", "type", genre) || genre != 12 ||
                    !read(work, "written_content", "poetic_form", result->music_form_id)) return result;
        } else if (!read(form, "dance_form", "musical_form_id", result->music_form_id)) return result;
        music = native_performance_form_by_id(45, result->music_form_id);
        result->music = capture_performance_form_name(base, music);
    }
    if (music && read(music, "musical_form", "written_content_id", result->poem_work_id)) {
        if (result->poem_work_id >= 0)
            native_performance_quoted_work(result->poem_work_id, result->poem_title);
        else if (read(music, "musical_form", "poetic_form_id", result->poem_form_id))
            result->poetry = capture_performance_form_name(base,
                native_performance_form_by_id(44, result->poem_form_id));
    }
    return result;
}

static std::shared_ptr<const NativeFormDescription> capture_native_work_form_description(
        uintptr_t base, uintptr_t work) {
    int32_t genre = -1, id = -1;
    if (!base || !work || !native_history_copy(native_history_object_member(
            work, "written_content", "type", sizeof(genre)), genre)) return {};
    const int32_t type = art_form_type_for_work(genre);
    auto result = std::make_shared<NativeFormDescription>();
    if (type) {
        if (native_history_copy(native_history_object_member(work, "written_content",
                "poetic_form", sizeof(id)), id)) {
            if (auto own = capture_native_form_description(base,
                    native_performance_form_by_id(type, id), type)) *result = *own;
        }
        result->name_type = type;
        result->form_id = id;
    }
    native_history_copy(native_history_object_member(work, "written_content",
        "id", sizeof(result->work_id)), result->work_id);
    native_history_copy_string(native_history_object_member(work, "written_content",
        "title", sizeof(NativeString)), result->work_title);
    // Any genre can discuss art forms, even a manual without an artistic
    // form of its own. Snapshot these general_refs while the owner is live.
    NativeBorrowedVector<uintptr_t> refs;
    if (native_history_read_vector(native_history_object_member(work,
            "written_content", "refs", sizeof(refs)), refs) && refs.size() <= 65536) {
        std::set<std::pair<int32_t, int32_t>> seen;
        for (size_t i = 0; i < refs.size(); ++i) {
            const auto ref = native_history_vector_at(refs, i);
            const auto *layout = native_history_dynamic_layout(ref);
            if (!layout) continue;
            const auto route = native_book_title_provider(layout);
            const int32_t kind = route == "poetry" ? 44 : route == "music" ? 45 :
                route == "dance" ? 46 : 0;
            int32_t key = -1;
            if (!kind || !native_history_copy(native_history_bound_field(ref, layout->fields,
                    layout->count, 8, sizeof(key)), key) || key < 0 ||
                    !seen.emplace(kind, key).second) continue;
            auto name = capture_performance_form_name(base, native_performance_form_by_id(kind, key));
            if (name) result->references.push_back({kind, key, std::move(name)});
        }
    }
    if (!type && result->references.empty()) return {};
    return result;
}

static int32_t native_performance_work_id(int32_t type, int32_t id, uintptr_t subject) {
    if (type == 14 || type == 16 || type == 19) return id;
    // WRITE_WC_BY_INDEX carries a position in perform.write_wc. Only the
    // pointed-to written_content can supply an ID for this choice.
    int32_t work_id = -1;
    if (type == 39 && subject && native_history_copy(native_history_object_member(
            subject, "written_content", "id", sizeof(work_id)), work_id)) return work_id;
    return -1;
}

static std::optional<NativePerformanceChoice> capture_native_performance_choice(
        uintptr_t caption_address) {
    const uintptr_t base = native_history_profile_base();
    if (!base || !caption_address) return std::nullopt;
    // 53.16 PE: b0340e passes this global to 870260. Its draw at 8709c4
    // passes entry+8 directly; the search filter borrows entry+0x28.
#ifdef _WIN32
    const uintptr_t perform = native_reference_address(base, 0x18a85b0);
#else
    // ELF 123afe6 edits perform.filter_str (+0x40), and 123affa passes
    // the same owner to its filter. game+0x72c0 is perform, not adventurest.
    const uintptr_t perform = native_reference_address(base, 0x22fd520);
#endif
    uint8_t open = 0;
    NativeBorrowedVector<uintptr_t> choices;
    if (!perform || !native_history_copy(perform, open) || open != 1 ||
            !native_history_read_vector(native_history_object_member(perform,
                "adventure_interface_performst", "choice", 24), choices) ||
            choices.size() == 0 || choices.size() > 65536) return std::nullopt;
    std::vector<uintptr_t> entries(choices.size());
    if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(choices.begin),
            entries.data(), entries.size() * sizeof(uintptr_t))) return std::nullopt;
    const auto found = std::find_if(entries.begin(), entries.end(), [&](uintptr_t entry) {
        return entry && entry <= UINTPTR_MAX - 0x78 &&
            (caption_address == entry + 8 || caption_address == entry + 0x28);
    });
    if (found == entries.end()) return std::nullopt;
    const uintptr_t entry = *found;
    NativePerformanceChoice result;
    if (!native_history_copy(entry, result.type) ||
            !native_history_copy(entry + 0x68, result.id) ||
            !native_history_copy_string(entry + 0x28, result.source) ||
            result.type < 0 || result.type > 39 || result.source.empty())
        return std::nullopt;
    if (art_form_type_for_choice(result.type)) {
        const auto form = native_performance_form_subject(base, perform, result.type, result.id);
        result.form_name = capture_performance_form_name(base, form);
        // The compose choices carry vector indices. Keep the resolved ID
        // for comparing repeated draws, not an index in a different menu.
        if (result.type >= 31) {
            int32_t form_id = -1;
            result.id = form && native_history_copy(form, form_id) ? form_id : -1;
        }
        return result;
    }
    if (result.type == 39) {
        const auto work = native_performance_form_subject(base, perform, result.type, result.id);
        result.id = native_performance_work_id(result.type, result.id, work);
        return result;
    }
    if (result.type == 12) {
        // The actual menu event ID establishes title fields and selectors,
        // without splitting their generated names at prose connectors.
        try {
            uintptr_t address = 0;
            int32_t native_type = -1;
            if (result.id >= 0 &&
                    native_history_find_structure_id(native_history_global(0x24f9cb8),
                        0x20, result.id, address) && address &&
                    capture_native_history_event_identity(reinterpret_cast<void *>(address), native_type)) {
                alignas(16) std::array<unsigned char, 0xc8> context{};
                initialize_native_history_context(context.data());
                // The performance constructor supplies a neutral context,
                // unlike Legends' English-gloss flag in the same ABI.
                std::fill_n(context.begin(), sizeof(uint32_t), 0);
                auto snapshot = snapshot_native_history_event_header(
                    reinterpret_cast<void *>(address), context.data());
                if (snapshot && !capture_native_history_subject_title_fields(
                        reinterpret_cast<void *>(address), context.data(), *snapshot))
                    snapshot.reset();
                if (snapshot && snapshot->id == result.id &&
                        !snapshot->fields.contains("snapshot.incomplete")) {
                    if (populate_native_history_subjects(*snapshot) &&
                            capture_native_history_subject_item_labels(*snapshot) &&
                            native_history_tree_within_limits(*snapshot)) {
                        auto document = std::make_shared<NativeHistoryDocument>();
                        document->owner = entry;
                        document->event = std::move(*snapshot);
                        document->native_source = result.source;
                        result.story_event = std::move(document);
                    }
                }
            }
        } catch (...) {
            // Optional typed capture never changes the native caption. The
            // existing complete-title parser remains available on failure.
        }
        return result;
    }
    // STORY_SITE, STORY_HF, STORY_ENTITY and STORY_SUBREGION use separate
    // native enum values despite sharing the same display placeholder.
    if (result.type != 9 || result.source != "Unknown") return result;
    uintptr_t identity = 0;
    if (!native_history_copy(entry + 0x70, identity)) return std::nullopt;
    // A known assumed identity never authorizes revealing the real figure's
    // name or species. Retain only the chooser's visible subject category.
    if (identity) return result;
    const uintptr_t figure = native_history_find_subject(
        base, NativeHistoryObjectKind::Figure, result.id);
    uint8_t has_name = 0;
    if (!figure || !native_history_copy(native_history_object_field(
            figure, "historical_figure", 0xaa), has_name)) return std::nullopt;
    if (has_name) return result;
    result.unnamed = true;
    int16_t race = -1, caste = -1;
    if (native_history_copy(native_history_object_field(
                figure, "historical_figure", 2, sizeof(race)), race) &&
            native_history_copy(native_history_object_field(
                figure, "historical_figure", 4, sizeof(caste)), caste))
        capture_native_history_creature_label(base, race, caste, false, result.species, false);
    return result;
}
