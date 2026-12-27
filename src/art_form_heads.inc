bool Overlay::load_art_form_heads() {
    art_form_heads_.clear();
    std::ifstream input(runtime::data_path() / "art-form-name-heads.tsv", std::ios::binary);
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.front() == '#') continue;
        std::istringstream row(line);
        std::string word, semantic_class;
        std::array<std::string, 3> heads;
        if (!std::getline(row, word, '\t') || word.empty() ||
            !std::getline(row, semantic_class, '\t') || semantic_class.empty()) continue;
        bool valid = true;
        for (auto &head : heads) {
            if (!std::getline(row, head, '\t') || head.empty() ||
                (word == "*" && head.find("{}") == std::string::npos)) {
                valid = false;
                break;
            }
        }
        if (!valid || !row.eof()) continue;
        art_form_heads_.insert_or_assign(word + '\t' + semantic_class, std::move(heads));
    }
    return !art_form_heads_.empty();
}

std::string Overlay::art_form_head(int type, const NativeHistoryWord &word,
        const EnglishCharacterNames::NativeSenses &senses, std::string_view selected_key) const {
    if (type < 44 || type > 46 || word.id.empty() || word.id == "*" || !word.has_form ||
        word.english_form.empty() || (word.part_of_speech != 0 && word.part_of_speech != 1)) return {};

    // A named root outranks class patterns. Only the latter need the noun's
    // full meaning; never copy a contextual short form or an H-N compound.
    const auto expand = [&](const std::string &semantic_class, const std::string &full) -> std::string {
        if (full.empty()) return {};
        // Follow the same ancestry as the chooser. A dotted class name is
        // not a path (e.g. ruin.epidemic belongs to ruin.disease).
        const auto &classes = english_character_names_.name_class_ancestry(semantic_class);
        const auto lookup = [&](const std::string &id) {
            const auto prefix = id + '\t';
            for (const auto &type : classes)
                if (auto entry = art_form_heads_.find(prefix + type); entry != art_form_heads_.end())
                    return entry;
            return art_form_heads_.find(prefix + '*');
        };
        if (const auto entry = lookup(word.id); entry != art_form_heads_.end())
            return entry->second[type - 44];
        const auto pattern = lookup("*");
        if (pattern == art_form_heads_.end()) return {};
        std::string head = pattern->second[type - 44];
        head.replace(head.find("{}"), 2, full);
        return head;
    };

    const auto bound = [&](const EnglishCharacterNames::NativeSense &sense) {
        return sense.word == word.id && sense.pos == word.part_of_speech;
    };
    // With no winning pair, anchor a missing or ambiguous surname reading
    // to the reviewed WORD/POS gloss. Never admit an unrelated homograph
    // in place of an explicit binding or override a winning key.
    if (selected_key.empty() && senses.size() != 1) {
        const auto gloss = native_name_word_gloss(word);
        const auto ordinary = english_character_names_.geography_sense(
            word.english_form, word.part_of_speech, gloss);
        if (ordinary && (senses.empty() || std::any_of(senses.begin(), senses.end(),
                [&](const auto &sense) { return bound(sense) && sense.key == ordinary->key; })))
            return expand(ordinary->semantic_class, ordinary->full);
        if (senses.empty()) return expand({}, gloss);
    }
    std::string result;
    for (const auto &sense : senses) {
        if (!bound(sense) || (!selected_key.empty() && sense.key != selected_key)) continue;
        const auto ref = english_character_names_.native_sense_reference(sense.key);
        if (!ref) return {};
        auto head = expand(ref->semantic_class, ref->full);
        // Without a winning pair all viable noun senses must agree.
        if (head.empty() || (!result.empty() && head != result)) return {};
        result = std::move(head);
    }
    return result;
}
