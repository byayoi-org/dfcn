// A form is a reusable pattern, not a written work. Keep its original
// WORDs in the chooser until the short H-N / Q-N / A-N pair has been scored.
std::string Overlay::localize_art_form_slots(const NativeHistoryName &name, bool text_only) const {
    auto parts = river_names_.semantic(name, english_character_names_,
        [&](const NativeHistoryWord &word) { return native_name_word_gloss(word); },
        {}, RiverNames::InputKind::ArtFormSlots);
    if (parts.head.empty() || parts.head_root_begin >= parts.head.size()) return {};

    // H-N, when present, owns N's sense. Q then saw only that sense; its
    // independently selected short N must not overwrite the compound.
    std::string_view selected_key;
    for (const auto &pair : parts.selections) {
        if (pair.slots.back() != 5 || !pair.composition.classified()) continue;
        selected_key = pair.composition.right_sense;
        break;
    }
    const auto head = art_form_head(name.type, name.words[5], parts.senses[5], selected_key);
    if (head.empty()) return {};
    parts.head.resize(parts.head_root_begin);
    parts.head += head;
    // Without an object, play/playing in Q can share a neutral gloss.
    // There is no corresponding neutral choice between the two N entries.
    const auto &q = name.words[6];
    if (text_only && (q.id == "PLAY FUN" || q.id == "PLAY PERFORM") &&
            (q.english_form == "play" || q.english_form == "playing"))
        parts.site_complement = "戏";
    return parts.display({});
}

std::string Overlay::translate_art_form_name(std::string_view raw, int name_type,
        const NativeHistoryName *identity) const {
    raw = trim_view(raw);
    const auto original = [&]() {
        if (!raw.empty()) return native_text_to_utf8(raw);
        if (!identity) return std::string{};
        return native_text_to_utf8(reconstruct_site_english_name(*identity).value_or(identity->native_name));
    };
    const auto render = [&](const NativeHistoryName &record) {
        // An empty-pool draw can leave H's WORD index intact while EnglishName
        // emits neither H nor its hyphen. A *visible* verb keeps its own POS.
        NativeHistoryName visible = record;
        if (!visible.words[4].has_form) visible.words[4] = {};
        return localize_art_form_slots(visible);
    };
    if (identity && identity->has_name) {
        if (identity->type < 44 || identity->type > 46 ||
                (name_type && identity->type != name_type)) return original();
        const auto target = render(*identity);
        return target.empty() ? original() : target;
    }
    if ((name_type && (name_type < 44 || name_type > 46)) || raw.empty() ||
            raw.ends_with("...")) return original();

    const std::string folded = lower(normalize_utterance(raw));
    if (!folded.starts_with("the ")) return original();
    // These callers already proved the *field* is a form. An untyped
    // reference can use a unanimous live reading, not a guessed discipline.
    // Repeated spellings never pass an ID or any other property to a caller.
    if (native_announcement_log_item_field_active()) native_announcement_log_item_field_needs_world();
    if (g_native_announcement_log_worker_active) {
        NativeAnnouncementLogReferenceRequest request;
        request.kind = NativeAnnouncementLogReferenceRequest::Kind::ArtForm;
        request.source.assign(raw);
        request.form_type = name_type;
        return native_announcement_log_worker_name_target(request).value_or(original());
    }
    if (!translation_cpu_only_) {
        const auto records = native_art_form_readings(folded, name_type);
        std::string common;
        bool conflict = false;
        for (const auto &record : records) {
            auto translated = render(record);
            if (translated.empty()) return original();
            if (!common.empty() && translated != common) { conflict = true; break; }
            common = std::move(translated);
        }
        if (!conflict && !common.empty()) return common;
        if (conflict) {
            // Two distinct IDs may differ only in the sense of Q=play.
            // Do not promote the neutral reading to a choice between heads.
            common.clear();
            for (auto record : records) {
                const auto &q = record.words[6];
                if (q.id != "PLAY FUN" && q.id != "PLAY PERFORM") return original();
                if (!record.words[4].has_form) record.words[4] = {};
                auto target = localize_art_form_slots(record, true);
                if (target.empty() || (!common.empty() && target != common)) return original();
                common = std::move(target);
            }
            return common;
        }
    }
    // Only an explicitly typed form may reach the English grammar.
    // Enumerate complete readings, never a prefix, book or default sphere.
    if (!name_type) return original();
    const auto body = std::string_view(folded).substr(4);
    NativeHistoryName name;
    name.has_name = true;
    name.type = static_cast<int16_t>(name_type);
    std::string result;
    bool ambiguous = false;
    int first_distance = -1;
    const auto read = [&](int slot, std::string_view spelling, const auto &next) {
        if (ambiguous || spelling.empty()) return;
        const auto it = art_form_readings_.find(std::string(spelling));
        if (it == art_form_readings_.end()) return;
        for (const auto &reading : it->second) {
            if (reading.slot != (slot == 3 ? 2 : slot)) continue;
            // Native generation always puts the farther adjective first.
            // Eliminate impossible homographs; never sort the actual name.
            if (slot == 2) first_distance = reading.adjective_distance;
            if (slot == 3 && first_distance >= 0 && reading.adjective_distance > first_distance)
                continue;
            name.words[slot] = {reading.word, reading.pos, true, it->first};
            next();
            name.words[slot] = {};
            if (ambiguous) break;
        }
    };
    const auto resolve = [&]() {
        translation_work_step();
        auto target = localize_art_form_slots(name, true);
        if (target.empty() || (!result.empty() && target != result)) ambiguous = true;
        else result = std::move(target);
    };
    const auto nominal = [&](std::string_view text) {
        read(5, text, resolve);
        // A lexical hyphen (including one in an adjective) need not be
        // the H-N boundary. Require two individually licensed readings.
        for (size_t at = text.find('-'); at != text.npos && !ambiguous; at = text.find('-', at + 1))
            read(4, text.substr(0, at), [&] { read(5, text.substr(at + 1), resolve); });
    };
    const auto modifiers = [&](auto &&self, std::string_view text, int slot) -> void {
        if (slot > 2 || !name.words[6].id.empty()) nominal(text);
        if (slot == 4) return;
        for (size_t at = text.find(' '); at != text.npos && !ambiguous; at = text.find(' ', at + 1))
            read(slot, text.substr(0, at), [&] { self(self, text.substr(at + 1), slot + 1); });
    };
    modifiers(modifiers, body, 2);
    for (size_t at = body.find(" of "); at != body.npos && !ambiguous; at = body.find(" of ", at + 1))
        read(6, body.substr(at + 4), [&] { modifiers(modifiers, body.substr(0, at), 2); });
    return ambiguous || result.empty() ? original() : result;
}
