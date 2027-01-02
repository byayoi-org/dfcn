// Translation consumes typed snapshots, not the English glyphs addst left
// behind. In particular an abbreviated name never supplies part of an ID.
std::optional<std::string> Overlay::translate_embark_neighbor(
        const NativeEmbarkNeighbor &fact) const {
    using Field = NativeEmbarkNeighbor::Field;
    if (fact.field == Field::Heading)
        return RULESETS.compose_bound_rule("::embark_neighbors::field", "heading");
    if (fact.field == Field::Name) {
        if (fact.label.empty()) return std::nullopt;
        if (fact.government) return translate_world_site_type(fact.label);
        if (auto plural = legends_raw_field(fact.label, "::creatures::name::the_long_night::plural"))
            return plural;
        return translate_creature_descriptor(fact.label, true);
    }
    if (fact.field == Field::Summary) {
        const auto population = RULESETS.compose_bound_rule(
            "::embark_neighbors::population", fact.population);
        if (!population) return std::nullopt;
        // NO_COMM uses the same hostile indication as HOSTILE. NORMAL
        // and NONE have no relation prefix, not an implied trade agreement.
        const char *state = nullptr;
        switch (fact.relation) {
            case 0: state = "war"; break;
            case 1: case 2: state = "hostile"; break;
            case 3: state = "no_trade"; break;
            case -1: case 4: return population;
            default: return std::nullopt;
        }
        const auto relation = RULESETS.compose_bound_rule("::embark_neighbors::relation", state);
        if (!relation) return std::nullopt;
        return *relation + "，" + *population;
    }
    const auto prefix = RULESETS.compose_bound_rule("::embark_neighbors::field", "nearest");
    if (!prefix || fact.duration.empty()) return std::nullopt;
    const auto duration = RULESETS.compose_bound_rule("::embark_neighbors::duration", fact.duration);
    if (!duration) return std::nullopt;
    std::string target = *prefix;
    if (!fact.direction.empty()) {
        const auto bearing = RULESETS.compose_bound_rule("::embark_neighbors::direction", fact.direction);
        if (!bearing) return std::nullopt;
        target += *bearing + "，";
    }
    if (fact.days > 0) target += "约" + std::to_string(fact.days);
    return target + *duration;
}

// The mask is a consequence of translation, never an input to it. Only
// bytes belonging to submitted objects on their original plane are eligible.
void Overlay::mask_native_setup_writes(const std::vector<Match> &matches,
        std::vector<uint8_t> &base, std::vector<uint8_t> &top) const {
    const size_t count = static_cast<size_t>(gps_->dimx) * gps_->dimy;
    base.assign(count, 0);
    top.assign(count, 0);
    for (const auto &match : matches) {
        const auto top_layer = match.native_embark_top ? match.native_embark_top : match.native_map_text_top;
        if (!top_layer || match.y < 0 || match.y >= gps_->dimy || match.x < 0) continue;
        const auto source = native_match_source(match);
        auto &plane = *top_layer ? top : base;
        for (size_t i = 0; i < source.size() && match.x + i < size_t(gps_->dimx); ++i)
            if (source[i] != ' ') plane[(match.x + i) * gps_->dimy + match.y] = source[i];
    }
}

std::vector<Match> Overlay::find_native_embark_site_matches(uintptr_t view, int only_y,
        const unsigned char *screen_override) const {
    std::vector<Match> matches;
    if (!view || !gps_ || !gps_->screen) return matches;
    uint8_t finder = 0;
    if (!native_history_copy(native_history_object_member(view,
            "viewscreen_choose_start_sitest", "doing_site_finder", sizeof(finder)), finder))
        return matches;
    using Draw = NativeDrawnTextRow;
    using Field = NativeEmbarkReport::Field;
    using Neighbor = NativeEmbarkNeighbor::Field;
    const std::array planes{captured_native_drawn_text_view(false),
        captured_native_drawn_text_view(true)};
    // A physical line can hold several field groups (e.g. a site obscured by
    // the resource list). Group only after the producer has identified each
    // field, never infer a role from order, distance, color or spelling.
    enum class Group { Heading, Ecology, Site, Road, Water, Peak, Resource, Neighbors };
    std::map<std::tuple<int, bool, Group>, std::vector<const Draw *>> lines;
    std::vector<const Draw *> controls;
    int left = -1, right = -1;
    for (const auto &plane : planes) {
        for (const auto &draw : plane) {
            if (draw.embark_site_owner != view || !draw.address || !draw.native_caller ||
                    draw.draw_dimx != gps_->dimx || draw.draw_dimy != gps_->dimy ||
                    !draw.draw_grid || draw.draw_grid != (draw.top_layer ? gps_->screen_top : gps_->screen) ||
                    (draw.top_layer && !gps_->top_in_use) ||
                    (screen_override && screen_override != draw.draw_grid) ||
                    draw.x < 0 || draw.x >= gps_->dimx || draw.y < 0 || draw.y >= gps_->dimy ||
                    draw.source.empty() || draw.source.size() > size_t(gps_->dimx - draw.x)) continue;
            // The finder paints over the entire site card on the same grid.
            // Its covered writes must neither mask controls nor reflow above them.
            if (finder && (draw.embark_report || draw.embark_neighbor)) continue;
            Group group;
            if (draw.embark_neighbor) {
                const auto &neighbor = *draw.embark_neighbor;
                if (neighbor.view != view) continue;
                if (neighbor.field == Neighbor::Heading) {
                    left = neighbor.left;
                    right = neighbor.right + 1;
                }
                group = Group::Neighbors;
            } else if (draw.embark_report) {
                const auto &report = *draw.embark_report;
                if (report.left >= 0) {
                    left = report.left;
                    right = report.right;
                }
                switch (report.field) {
                case Field::Region: case Field::Landmass: case Field::Biome:
                    group = Group::Heading; break;
                case Field::Temperature: case Field::Trees:
                case Field::Vegetation: case Field::Surroundings:
                    group = Group::Ecology; break;
                case Field::SiteNative: case Field::OpenQuote: case Field::SiteGloss:
                case Field::CloseQuote: case Field::SiteType:
                    group = Group::Site; break;
                case Field::Road: case Field::Roads: group = Group::Road; break;
                case Field::RiverName: case Field::RiverLabel: group = Group::Water; break;
                case Field::Peak: group = Group::Peak; break;
                case Field::Resource: case Field::Metal: group = Group::Resource; break;
                default: continue;
                }
            } else {
                controls.push_back(&draw);
                continue;
            }
            if (only_y < 0 || draw.y == only_y)
                lines[{draw.y, draw.top_layer, group}].push_back(&draw);
        }
    }
    append_native_embark_controls(view, finder, controls, matches, only_y);
    if (left < 0 || right <= left || right > gps_->dimx) return matches;
    const auto original = [](const Draw &draw) {
        return normalize_utterance(draw.complete_source.empty() ? draw.source : draw.complete_source);
    };
    for (auto &[key, parts] : lines) {
        const auto [y, top, group] = key;
        std::sort(parts.begin(), parts.end(), [](const Draw *a, const Draw *b) {
            return a->x < b->x;
        });
        const auto &first = *parts.front();
        const auto &last = *parts.back();
        const int end = last.x + static_cast<int>(last.source.size());
        if (end <= first.x) continue;
        Match line{first.x, y, end - first.x, kEmbarkSiteRowRule, {},
            std::string(end - first.x, ' ')};
        line.native_embark_panel = SDL_Rect{left, 1, right - left, std::min(35, gps_->dimy - 1)};
        line.native_embark_top = top;
        line.native_embark_resource = group == Group::Resource;
        line.native_embark_ecology = group == Group::Ecology;
        line.layout_x = left;
        line.layout_length = right - left;
        line.layout_y = y;
        line.layout_clip_right = right;
        line.layout_left = true;
        line.layout_prepared = true;
        line.layout_line_height_pixels = gps_->tile_pixel_y;
        line.layout_foreground_rgb = first.foreground_rgb;
        const auto append = [&](std::string_view text, int color) {
            std::vector<uint32_t> glyphs;
            if (text.empty() || !decode_utf8(text, glyphs)) return false;
            line.layout_glyph_foreground_rgb.insert(line.layout_glyph_foreground_rgb.end(),
                glyphs.size(), color);
            line.target += text;
            return true;
        };
        bool valid = true;
        int previous = first.x;
        RiverSize river_size = RiverSize::Unknown;
        for (const auto *part : parts) {
            if (part->x < previous || part->x + static_cast<int>(part->source.size()) > end) {
                valid = false;
                break;
            }
            line.source.replace(part->x - first.x, part->source.size(), part->source);
            previous = part->x + static_cast<int>(part->source.size());
            if (part->embark_report && part->embark_report->field == Field::RiverLabel)
                river_size = part->embark_report->size;
        }
        if (!valid) continue;
        if (group == Group::Ecology) {
            if (parts.size() != 2 || first.embark_report->value || !last.embark_report->value ||
                    first.embark_report->field != last.embark_report->field) continue;
            const auto target = exact_literal_translation(
                "Embark site ecology: " + original(first) + " " + original(last));
            if (!target) continue;
            // Split only the translated output, for the native two-color table.
            const auto split = target->find("：");
            if (split == std::string::npos ||
                    !append(target->substr(0, split + 3), first.foreground_rgb) ||
                    !append(target->substr(split + 3), last.foreground_rgb)) continue;
        } else if (group == Group::Neighbors) {
            const auto &a = *first.embark_neighbor, &b = *last.embark_neighbor;
            if (a.left != left || a.right + 1 != right ||
                    (parts.size() > 1 && (parts.size() != 2 || a.field != Neighbor::Name ||
                     b.field != Neighbor::Summary || a.index != b.index ||
                     a.entity != b.entity || a.site != b.site))) continue;
            bool translated = false;
            for (const auto *part : parts) {
                auto target = translate_embark_neighbor(*part->embark_neighbor);
                translated |= target.has_value();
                const auto text = target ? *target : native_text_to_utf8(part->source);
                if (!append((line.target.empty() ? "" : " ") + text, part->foreground_rgb))
                    valid = false;
            }
            if (!translated) continue;
        } else {
            bool metal = false;
            for (const auto *part : parts) {
                const auto &report = *part->embark_report;
                const auto text = original(*part);
                std::optional<std::string> target;
                switch (report.field) {
                case Field::Region: case Field::Landmass: {
                    if (!report.name) break;
                    const auto name = reconstruct_site_english_name(*report.name);
                    const auto &title = name ? *name : text;
                    target = report.field == Field::Region ? translate_world_region_heading(title)
                        : translate_world_landform_heading(title);
                    if (!target) target = translate_history_name(*report.name);
                    break;
                }
                case Field::SiteNative:
                    if (report.name) target = site_name_full_transliteration(*report.name);
                    break;
                case Field::SiteGloss:
                    if (report.name) target = translate_site_name(*report.name);
                    break;
                case Field::SiteType:
                    if (report.name) target = translate_world_site_type(report.name->site_label);
                    break;
                case Field::OpenQuote: target = "“"; break;
                case Field::CloseQuote: target = "”"; break;
                case Field::Road:
                    target = translate_extension_heading(text, "::generated_names::construction");
                    break;
                case Field::RiverName:
                    if (part->river_name) {
                        const auto &fact = *part->river_name;
                        auto identity = fact.identity;
                        if (river_size != RiverSize::Unknown) identity.size = river_size;
                        target = translate_river_name(identity, fact.field, fact.complete_source);
                    }
                    break;
                case Field::Peak:
                    if (part->volcano_name)
                        target = translate_volcano_text(text, &part->volcano_name->name);
                    else target = exact_literal_translation(text);
                    break;
                case Field::Metal:
                    target = translate_embark_resources(text);
                    if (metal && target) *target = "、" + *target;
                    metal = true;
                    break;
                case Field::Resource:
                    target = translate_embark_resources(text);
                    if (!target) target = exact_literal_translation(text);
                    break;
                default: target = exact_literal_translation(text); break;
                }
                if (!target || !append(*target, part->foreground_rgb)) {
                    valid = false;
                    break;
                }
            }
        }
        if (valid && !line.target.empty()) matches.push_back(std::move(line));
    }
    return matches;
}
