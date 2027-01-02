case NativeHistoryPageKind::EntityIntroduction: {
    auto entity = subject(NativeHistoryObjectKind::Entity, event.entity_id, false);
    auto world = subject(NativeHistoryObjectKind::World, 0, false);
    if (!entity || !world) return std::nullopt;
    std::vector<Pieces> fields{*entity};
    auto raw_species = raw_field(text("species"), "::legends_entity::species");
    if (raw_species) {
        fields.push_back(*raw_species);
    } else if (!text("species").empty()) {
        auto species = translate_creature_descriptor(text("species"));
        if (!species) return std::nullopt;
        fields.push_back(Pieces{piece(*species, neutral)});
    }
    const int32_t entity_type = number("entity_type");
    std::string kind;
    std::optional<Pieces> profession;
    switch (entity_type) {
    case 0: kind = "civilization of "; break;
    case 1: case 2: case 3: kind = "group from "; break;
    case 4: kind = "bandit gang from "; break;
    case 5: kind = "religion of "; break;
    case 6:
        kind = number("cunning") > 10
            ? (number("martial_prowess") > 10 ? "versatile mercenary " : "shadowy military ")
            : "mercenary ";
        kind += number("has_honors") ? "order from " :
            number("martial_prowess") > 10 ? "company from " : "band from ";
        break;
    case 7: kind = "collection of outcasts from "; break;
    case 8: kind = "performance troupe from "; break;
    case 9: kind = "merchant company from "; break;
    case 10:
        kind = number("guild_craft") ? "craft guild from " : "guild from ";
        if (!number("guild_craft") && !text("guild_profession").empty()) {
            auto label = translate_unit_profession(text("guild_profession"), true);
            if (!label) return std::nullopt;
            profession = Pieces{piece(*label, neutral)};
            fields.push_back(*profession);
        }
        break;
    default: kind = "group from "; break;
    }
    std::optional<Pieces> result;
    // Multi-species groups omit the RAW adjective. A world with a
    // recognized mod HEAD can still supply the typed group introduction.
    const bool unnamed_species_group = entity_type >= 1 && entity_type <= 3 &&
        text("species").empty() && config_.compositional_rules &&
        std::any_of(event.subjects.begin(), event.subjects.end(), [](const auto &entry) {
            if (entry.kind != NativeHistoryObjectKind::World || !entry.name.has_name) return false;
            const auto &root = entry.name.words[5];
            return root.has_form && generated_name_term("::generated_names::world",
                root.english_form.empty() ? root.id : root.english_form).has_value();
        });
    if ((raw_species || unnamed_species_group) && RULESETS.has_rules("::legends_entity::introduction")) {
        // The base game prints "group" for three distinct kinds. Only use
        // the more specific wording with a matching species or world RAW.
        std::string detail = kind;
        if (entity_type == 1) detail = "site government from ";
        if (entity_type == 2) detail = "vessel crew from ";
        if (entity_type == 3) detail = "migrating group from ";
        std::vector<std::pair<std::string, Pieces>> bound{{"entity", *entity}, {"world", *world}};
        if (raw_species) bound.emplace_back("species", *raw_species);
        if (profession) {
            detail = "{profession} " + detail;
            bound.emplace_back("profession", *profession);
        }
        const auto previous_failure = failure_detail;
        const auto prefix = raw_species ? "{entity} was a {species} " : "{entity} was a ";
        result = apply_bound_toml("::legends_entity::introduction", prefix + detail + "{world}", bound);
        if (!result) failure_detail = previous_failure;
    }
    if (!result) {
        std::string key = "{a} was a ";
        if (!text("species").empty()) key += "{s} ";
        if (profession) key += "{s} ";
        fields.push_back(*world);
        result = apply(key + kind + "{p}", fields);
    }
    if (!result) return std::nullopt;
    if (entity_type == 6) {
        const int32_t count = number("worship_count");
        if (count) {
            std::optional<Pieces> worship;
            if (number("linked_religion") >= 0) {
                auto religion = subject(NativeHistoryObjectKind::Entity, number("linked_religion"), false);
                if (!religion) return std::nullopt;
                worship = apply("linked to {p}", {*religion});
            } else if (count == 1) {
                auto actor = subject(NativeHistoryObjectKind::Figure, event.actor_id, false);
                if (!actor) return std::nullopt;
                worship = apply("devoted to the worship of {a}", {*actor});
            } else worship = term("devoted to worship");
            if (!worship) return std::nullopt;
            append_clause(*result, *worship);
        }
        if (number("specialty")) {
            const int32_t weapons = number("weapon_count");
            std::optional<Pieces> specialty;
            if (weapons) {
                Pieces names;
                for (int32_t index = 0; index < weapons; ++index) {
                    const auto &source = text("weapon." + std::to_string(index));
                    auto name = source.empty() ? std::optional<Pieces>(Pieces{})
                        : raw_field(source, "::legends_entity::weapon");
                    if (!name) name = term(source);
                    if (!name) return std::nullopt;
                    if (index) names.push_back(piece(index + 1 == weapons ? "与" : "、", neutral));
                    join(names, *name);
                }
                specialty = apply(number("skill") > 10 ? "dedicated to the mastery of the {i}" :
                    "known for their use of {i}", {names});
            } else {
                static constexpr const char *unarmed[] = {"wrestling", "biting", "striking", "kicking"};
                const int32_t skill = number("unarmed_skill");
                if (skill >= 99 && skill <= 102) {
                    auto name = term(unarmed[skill - 99]);
                    if (!name) return std::nullopt;
                    specialty = apply(number("skill") > 10 ? "dedicated to the mastery of {s}" :
                        "known for {s}", {*name});
                } else specialty = term(number("skill") > 10
                    ? "dedicated to the mastery of" : "known for");
            }
            if (!specialty) return std::nullopt;
            append_clause(*result, *specialty);
        }
    }
    const int32_t count = entity_type == 5 ? number("worship_count") : 0;
    if (count > 1) {
        auto worship = term("centered around the worship of various beings");
        if (!worship) return std::nullopt;
        append_clause(*result, *worship);
    } else if (count == 1) {
        auto actor = subject(NativeHistoryObjectKind::Figure, event.actor_id, false);
        if (!actor) return std::nullopt;
        auto worship = apply("centered around the worship of {a}", {*actor});
        if (!worship) return std::nullopt;
        append_clause(*result, *worship);
        if (number("deity")) {
            std::string deity_key = ", a ";
            std::vector<Pieces> deity_fields;
            if (!text("deity_species").empty()) {
                auto species = raw_field(text("deity_species"), "::legends_entity::species");
                if (!species) {
                    auto label = translate_creature_descriptor(text("deity_species"));
                    if (!label) return std::nullopt;
                    species = Pieces{piece(*label, neutral)};
                }
                deity_key += "{s} ";
                deity_fields.push_back(*species);
            }
            const int32_t sex = number("sex");
            deity_key += sex == 0 ? "goddess" : sex == 1 ? "god" : "deity";
            const auto spheres = page_spheres();
            if (!spheres) return std::nullopt;
            if (!spheres->empty()) {
                deity_key += " of {r}";
                deity_fields.push_back(*spheres);
            }
            auto description = apply(deity_key, deity_fields);
            if (!description) return std::nullopt;
            join(*result, *description);
        }
        if (number("force")) {
            std::string force_key = ", a force";
            std::vector<Pieces> force_fields;
            if (number("force_region") >= 0) {
                auto region = subject(NativeHistoryObjectKind::Region, number("force_region"), false);
                if (!region) return std::nullopt;
                force_key += number("force_past") ? " which was said to permeate {p}" : " which permeates {p}";
                force_fields.push_back(*region);
            }
            auto force = apply(force_key, force_fields);
            if (!force) return std::nullopt;
            join(*result, *force);
        }
    }
    result->push_back(piece("。", neutral));
    if (!append_page_confidence(*result)) return std::nullopt;
    return result;
}
