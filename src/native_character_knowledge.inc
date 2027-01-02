static bool native_health_description_open() noexcept {
    int32_t tab = -1;
    return native_character_open() && native_character_layout.health_tab != SIZE_MAX &&
        native_history_copy(g_native_character_owner + native_character_layout.health_tab, tab) &&
        tab == native_character_layout.description_tab;
}

static bool native_health_unit_current(int32_t id) noexcept {
    int32_t current = -1;
    return id >= 0 && native_health_description_open() &&
        native_history_copy(g_native_character_owner + 0xc, current) && current == id;
}

// The Health producer copies caste_raw.description before it constructs
// individual attributes and appearance. The generator's prose, not an
// inventory of body parts, owns every count, order and qualification.
static std::shared_ptr<const NativeHealthRaw> capture_native_health_raw(const void *sheet) {
    const auto owner = reinterpret_cast<uintptr_t>(sheet);
    if (!owner || owner != g_native_character_owner || !native_health_description_open()) return {};
    auto raw = std::make_shared<NativeHealthRaw>();
    uintptr_t unit = 0;
    NativeBorrowedVector<uintptr_t> creatures, castes;
    if (!native_history_copy(native_history_object_member(owner, "view_sheets_interfacest",
                "active_id", sizeof(raw->unit_id)), raw->unit_id) || raw->unit_id < 0 ||
            !native_history_material_find_id(native_history_global(0x23e50b0),
                0x130, raw->unit_id, unit) || !unit ||
            !native_history_copy(native_history_object_member(unit, "unit", "race", 4), raw->race) ||
            !native_history_copy(native_history_object_member(unit, "unit", "caste", 2), raw->caste) ||
            raw->race < 0 || raw->caste < 0 ||
            !native_history_read_vector(native_history_global(0x24eca68), creatures)) return {};
    const auto creature = native_history_vector_at(creatures, raw->race);
    if (!creature || !native_history_read_vector(native_history_object_member(
            creature, "creature_raw", "caste", sizeof(castes)), castes)) return {};
    const auto caste = native_history_vector_at(castes, raw->caste);
    if (!caste || !native_history_copy_string(native_history_object_member(caste,
            "caste_raw", "description", sizeof(NativeString)), raw->description) ||
            !native_health_unit_current(raw->unit_id)) return {};
    raw->description = normalize_utterance(raw->description);
    return raw;
}

// Preferences have their own enum (9..11) and a form ID, not a work title
// or a Knowledge selector. Only a verified character page owns this list.
static std::shared_ptr<const NativeFormDescription> capture_native_form_preferences(
        const void *sheet, std::string_view source) {
#ifdef _WIN32
    const auto owner = reinterpret_cast<uintptr_t>(sheet);
    if (!owner || owner != g_native_character_owner || !native_character_open() ||
            std::none_of(art_form_preferences.begin(), art_form_preferences.end(),
                [&](const auto &role) { return source.find(role.prefix) != source.npos; })) return {};
    int32_t tab = -1, unit_id = -1;
    uintptr_t unit = 0, soul = 0;
    NativeBorrowedVector<uintptr_t> prefs;
    // See unit-preferences/native-decompiled.txt, 4800b2..48086a. The
    // producer filters invisible entries, preserving native vector order.
    if (!native_history_copy(owner + 0x1a8c, tab) || tab != 2 ||
            !native_history_copy(native_history_object_member(owner, "view_sheets_interfacest",
                "active_id", sizeof(unit_id)), unit_id) || unit_id < 0 ||
            !native_history_material_find_id(native_history_global(0x23e50b0), 0x130, unit_id, unit) ||
            !unit || !native_history_copy(native_history_object_member(unit, "unit",
                "status.current_soul", sizeof(soul)), soul) || !soul ||
            !native_history_copy(soul + 0x230, prefs) || !prefs.valid(65536)) return {};
    auto forms = std::make_shared<NativeFormDescription>();
    for (size_t i = 0; i < prefs.size(); ++i) {
        const auto pref = native_history_vector_at(prefs, i);
        int16_t type = -1;
        int32_t id = -1;
        uint8_t flags = 0;
        if (!pref || !native_history_copy(pref, type)) return {};
        if (type < 9 || type > 11) continue;
        if (!native_history_copy(pref + 0x16, flags) || !native_history_copy(pref + 4, id)) return {};
        if (!(flags & 1) || id < 0) continue;
        const int kind = 44 + type - 9;
        auto name = capture_performance_form_name(native_history_profile_base(),
            native_performance_form_by_id(kind, id));
        if (name && name->type == kind)
            forms->references.push_back({kind, id, std::move(name)});
    }
    if (!forms->references.empty()) return forms;
#endif
    return {};
}

#ifdef _WIN32
// The Knowledge switch uses the same temporary string for every row. Copy
// the object returned by this case's ID lookup while the sheet is drawing;
// neither the temporary nor an English spelling identifies the object later.
static std::shared_ptr<const NativeHistorySubject> native_knowledge_title_subject(
        uintptr_t source, uintptr_t caller) {
    static const auto title_draw = native_knowledge_title_sites().draw_return;
    if (!title_draw || caller != title_draw || source < 0x3920) return {};
    // view_sheets renderer: rsp+3920 is the title passed to addst. The
    // dispatch selector and four lookup results are saved separately
    // (entry.asm: 1705e3, 1707f8 / 170881 / 17090a / 170993).
    const auto frame = source - 0x3920;
    uintptr_t sheet = 0, object = 0;
    int32_t entry = -1;
    if (frame > UINTPTR_MAX - 0xb268 ||
            !native_history_copy(frame + 0xb260, sheet) || !sheet ||
            sheet != g_native_character_owner ||
            !native_history_copy(frame + 0x1274, entry) || entry < 14 || entry > 17 ||
            !native_history_copy(frame + 0x1f10 + (entry - 14) * sizeof(uintptr_t), object) ||
            !object || object > UINTPTR_MAX - 8) return {};
    using Kind = NativeHistoryObjectKind;
    static constexpr Kind kinds[]{Kind::Poem, Kind::Music, Kind::Dance, Kind::WrittenContent};
    auto subject = std::make_shared<NativeHistorySubject>();
    subject->kind = kinds[entry - 14];
    if (!native_history_copy(object, subject->id) || subject->id < 0) return {};
    if (subject->kind == Kind::WrittenContent) {
        // The work owns a string at +8, not a language_name.
        if (!native_history_copy_string(object + 8, subject->raw_title) ||
                !native_history_copy(native_history_object_member(object, "written_content",
                    "type", sizeof(subject->native_type)), subject->native_type)) return {};
    } else if (!capture_native_history_name(native_history_profile_base(), object + 8,
            subject->name) || !subject->name.has_name ||
            subject->name.type != 44 + (entry - 14)) return {};
    return subject;
}
#endif

// The selection dispatcher retains the source and color box, not its
// register-held selection index. Only their matching pair in the current
// character's sheet can authorize a lookup in that character's knowledge.
struct NativeKnowledgeSelectionSheet {
    uintptr_t types_at = 0, ids_at = 0;
    NativeBorrowedVector<uintptr_t> sources, boxes;

    bool open() {
        if (!native_character_open()) return false;
        const auto sheet = g_native_character_owner;
#ifdef _WIN32
        // Both PE knowledge-selection producers: parallel int32 type/ID
        // vectors, then the corresponding string*/color_text_boxst* vectors.
        types_at = sheet + 0x1b78;
        ids_at = sheet + 0x1b90;
        const auto sources_at = sheet + 0x1bc0, boxes_at = sheet + 0x1bd8;
#else
        const auto field = [&](std::string_view member) {
            return native_history_object_member(sheet, "view_sheets_interfacest", member, sizeof(sources));
        };
        types_at = field("unit_knowledge_type");
        ids_at = field("unit_knowledge_id");
        const auto sources_at = field("skill_description_raw_str"), boxes_at = field("skill_description_box");
#endif
        return native_history_read_vector(sources_at, sources) &&
            native_history_read_vector(boxes_at, boxes) &&
            sources.size() == boxes.size() && sources.size() <= 256;
    }
};

static constexpr std::string_view native_knowledge_selection_lead = "[C:7:0:1]";

struct NativeKnowledgeCandidate {
    int32_t entry, id;
    uintptr_t object;
};

// Only a genuinely ambiguous selection reaches the isolated description
// producers. These four preview arms have the same native grammar as the
// Knowledge dispatcher except for its leading color. Never wrap, draw or
// modify the original box, and leave any in-flight history ticket intact.
static std::optional<bool> native_knowledge_same_description(
        uintptr_t base, const NativeKnowledgeCandidate &candidate, std::string_view description) {
    if (!base || g_native_history_sentence_slot != 0xd0) return std::nullopt;
    const auto assign = reinterpret_cast<NativeHistoryLiteralFn>(
        native_history_page_address(NativeHistoryPageSymbol::AssignLiteral));
    if (!assign) return std::nullopt;
    NativeHistoryCallbackScope callback;
    struct PendingScope {
        NativeHistoryPending previous = std::move(pending_native_history());
        ~PendingScope() { pending_native_history() = std::move(previous); }
    } pending_scope;
    NativeHistoryPageString generated;
    constexpr std::string_view lead = "[C:6:0:1]";
    assign(&generated.value, lead.data());
    static constexpr int preview_types[]{13, 15, 18, 39};
    std::string_view text;
    if (!recover_native_performance_form_source(base, candidate.object,
                preview_types[candidate.entry - 14], &generated.value) ||
            !native_string_view(&generated.value, &text, kNativeHistorySourceLimit) ||
            !text.starts_with(lead)) return std::nullopt;
    return text.substr(lead.size()) == description;
}

// A work title is an opaque string. It may itself contain " is a ", periods
// or author-like punctuation. Consume its actual stored length before reading
// the genre; an empty title has its own native opening, not a title "This".
static bool native_knowledge_work_opening(std::string_view opening,
        std::string_view stored, int32_t genre) {
    const auto take = [&](std::string_view part) {
        if (!opening.starts_with(part)) return false;
        opening.remove_prefix(part.size());
        return true;
    };
    if (stored.empty()) {
        if (!take("This is an untitled ")) return false;
    } else if (!take(stored) || (!take(" is a ") && !take(" is an "))) return false;
    const auto end = opening.find_first_of(".,");
    if (end == opening.npos || (opening[end] != '.' &&
            !opening.substr(end).starts_with(", authored by "))) return false;
    // The native genre switch emits no noun for its default branch. Do not
    // match two unrelated unknowns just because both map to the sentinel -1.
    if (end == 0) return genre < 0 || genre >= 26;
    return genre >= 0 && written_work_type(opening.substr(0, end)) == genre;
}

static void capture_native_knowledge_selection(NativeKnowledgeDocument &document,
        const NativeKnowledgeTextBox *box, const NativeString *source) {
    std::string_view opening = document.source;
    if (!opening.starts_with(native_knowledge_selection_lead)) return;
    opening.remove_prefix(native_knowledge_selection_lead.size());
    NativeKnowledgeSelectionSheet sheet;
    if (!sheet.open()) return;
    bool owns = false;
    for (size_t i = 0; i < sheet.sources.size(); ++i) {
        if (native_history_vector_at(sheet.sources, i) == reinterpret_cast<uintptr_t>(source) &&
                native_history_vector_at(sheet.boxes, i) == reinterpret_cast<uintptr_t>(box)) {
            owns = true;
            break;
        }
    }
    if (!owns) return;
    NativeBorrowedVector<int32_t> kinds, ids;
    if (!native_history_copy(sheet.types_at, kinds) || !kinds.valid(65536) ||
            !native_history_copy(sheet.ids_at, ids) || !ids.valid(65536) ||
            !kinds.size() || kinds.size() != ids.size()) return;
    std::vector<int32_t> types(kinds.size()), keys(ids.size());
    if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(kinds.begin),
            types.data(), types.size() * sizeof(int32_t)) ||
            !native_history_copy_bytes(reinterpret_cast<uintptr_t>(ids.begin),
                keys.data(), keys.size() * sizeof(int32_t))) return;
    document.character_knowledge_bound = true;

    // Do not let a work's quoted example, its lyrics or a later [B]
    // chapter masquerade as the form which owns the document.
    const auto first = opening.substr(0, opening.find("[B]"));
    constexpr std::string_view article = " is a ";
    const auto at = first.find(article);
    int form_entry = -1;
    if (at != first.npos && at) {
        auto predicate = first.substr(at + article.size());
        predicate = predicate.substr(0, predicate.find_first_of(".,"));
        if (predicate.starts_with("poetic ") || predicate.find(" poetic ") != predicate.npos)
            form_entry = 14;
        else if (predicate.starts_with("form of music") || predicate.starts_with("devotional form of music"))
            form_entry = 15;
        else if (predicate.starts_with("dance") || predicate.find(" dance") != predicate.npos)
            form_entry = 16;
        else if ((predicate.empty() || predicate.starts_with(" originating in ") ||
                predicate.starts_with(" originally devised by ") ||
                predicate.starts_with(" which grew out of the performances of ")) &&
                is_native_musical_description(opening)) form_entry = 15;
    }
    // A title may contain an article, punctuation or even an author marker.
    // If no form heading was recognized, require the whole stored work title
    // and its actual genre below instead of splitting at the first such word.
    const bool work_intro = form_entry < 0 || is_written_work_genre_intro(first);
    const auto base = native_history_profile_base();
    std::vector<NativeKnowledgeCandidate> candidates;
    for (size_t i = 0; i < types.size(); ++i) {
        if (keys[i] < 0 || types[i] < 14 ||
                (types[i] != form_entry && !(types[i] == 17 && work_intro))) continue;
        uintptr_t object = 0;
        if (types[i] == 17) {
            int32_t genre = -1;
            std::string stored;
            if (!native_history_find_structure_id(native_history_global(0x24e7cb8), 0,
                    keys[i], object)) return;
            if (!object) continue;
            if (!native_history_copy(native_history_object_member(object, "written_content",
                    "type", sizeof(genre)), genre) ||
                    !native_history_copy_string(object + 8, stored)) return;
            if (!native_knowledge_work_opening(opening, stored, genre)) continue;
        } else {
            const int name_type = 44 + (form_entry - 14);
            object = native_performance_form_by_id(name_type, keys[i]);
            if (!object) continue;
            const auto name = capture_performance_form_name(base, object);
            if (!name || name->type != name_type ||
                    reconstruct_site_english_name(*name) != first.substr(0, at)) continue;
        }
        if (std::none_of(candidates.begin(), candidates.end(),
                [&](const auto &item) { return item.entry == types[i] && item.id == keys[i]; }))
            candidates.push_back({types[i], keys[i], object});
    }
    const NativeKnowledgeCandidate *selected = nullptr;
    for (const auto &candidate : candidates) {
        if (candidates.size() > 1) {
            const auto match = native_knowledge_same_description(base, candidate, opening);
            if (!match) return;
            if (!*match) continue;
        }
        // Even matching prose may describe different IDs. No work, lyrics
        // or accompaniment may be borrowed from an arbitrary first record.
        if (selected) return;
        selected = &candidate;
    }
    if (!selected) return;
    if (selected->entry == 17) {
        document.performance_work_id = selected->id;
        document.form = capture_native_work_form_description(base, selected->object);
    } else document.form = capture_native_form_description(base, selected->object,
        44 + (selected->entry - 14));
}

// A core handoff retains text and row ownership but not live object bindings.
// Recover them once from the active sheet on its native draw thread. Never
// extend a reused box while DF holds its row iterators.
static void recover_native_knowledge_selection(const char *row) {
    const auto address = reinterpret_cast<uintptr_t>(row);
    uintptr_t owner = 0;
    {
        std::lock_guard<std::mutex> lock(g_native_knowledge_mutex);
        const auto found = g_native_knowledge_row_owners.find(address);
        if (found != g_native_knowledge_row_owners.end()) {
            owner = found->second.first;
            const auto saved = g_native_knowledge_documents.find(owner);
            if (saved != g_native_knowledge_documents.end()) {
                const auto &document = *saved->second;
                if (document.character_knowledge_bound || document.personality ||
                        document.health || document.thoughts ||
                        !document.source.starts_with(native_knowledge_selection_lead)) return;
            }
        }
    }
    NativeKnowledgeSelectionSheet sheet;
    if (!sheet.open()) return;
    for (size_t i = 0; i < sheet.boxes.size(); ++i) {
        const auto box_address = native_history_vector_at(sheet.boxes, i);
        if (!box_address || (owner && owner != box_address)) continue;
        NativeBorrowedVector<uintptr_t> rows;
        if (!native_history_read_vector(box_address, rows) || rows.size() > 16384) continue;
        std::vector<uintptr_t> pointers(rows.size());
        if (!native_history_copy_bytes(reinterpret_cast<uintptr_t>(rows.begin),
                    pointers.data(), pointers.size() * sizeof(uintptr_t)) ||
                std::find(pointers.begin(), pointers.end(), address) == pointers.end()) continue;
        const auto source_address = native_history_vector_at(sheet.sources, i);
        std::string text;
        if (!native_history_copy_string(source_address, text) ||
                !text.starts_with(native_knowledge_selection_lead)) return;
        auto *box = reinterpret_cast<NativeKnowledgeTextBox *>(box_address);
        const auto *source = reinterpret_cast<const NativeString *>(source_address);
        auto document = read_native_reading_box(box, source, false, false, false);
        if (!document || document->source != text || document->row_addresses != pointers) return;
        capture_native_knowledge_selection(*document, box, source);
        if (document->character_knowledge_bound) {
            std::lock_guard<std::mutex> lock(g_native_knowledge_mutex);
            remember_native_knowledge_document(box_address, std::move(document));
        }
        return;
    }
}
