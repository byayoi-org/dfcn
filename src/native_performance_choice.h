#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "native_history_data.h"

namespace dfcn {

static int32_t art_form_type_for_work(int32_t genre) {
    return genre == 7 ? 44 : genre == 12 ? 45 : genre == 13 ? 46 : 0;
}

static int32_t art_form_type_for_choice(int32_t type) {
    switch (type) {
    case 13: case 31: return 44;
    case 15: case 33: return 45;
    case 18: case 35: return 46;
    default: return 0;
    }
}

struct NativeFormReference {
    int32_t name_type = 0, form_id = -1;
    std::shared_ptr<const NativeHistoryName> name;
};

// Short-lived views into one activity's following [B] paragraphs.
// These establish the role of otherwise unmarked captions, not an ID.
struct ActivityDanceLinks {
    std::string_view music_form, music_work, poetic_form, poem_work;
};

// One preview can name a dance, its music and the form of the sung poem.
// A selected work is a different field even if it has the same spelling.
struct NativeFormDescription {
    int32_t name_type = 0, form_id = -1, work_id = -1;
    std::shared_ptr<const NativeHistoryName> name, music, poetry;
    int32_t music_work_id = -1, poem_work_id = -1;
    int32_t music_form_id = -1, poem_form_id = -1;
    std::string work_title, music_title, poem_title;
    bool acts_out_music = false;
    // Subject/chapter references are NOT the work's own form.
    std::vector<NativeFormReference> references;
};

static std::shared_ptr<const NativeFormDescription> capture_native_form_description(
    uintptr_t base, uintptr_t form, int32_t name_type);
static std::shared_ptr<const NativeFormDescription> capture_native_work_form_description(
    uintptr_t base, uintptr_t work);

struct NativePerformanceChoice {
    int32_t type = -1, id = -1;
    bool unnamed = false;
    std::string source, species;
    std::shared_ptr<const NativeHistoryDocument> story_event;
    std::shared_ptr<const NativeHistoryName> form_name;

    bool same_form(const NativePerformanceChoice &other) const {
        if (!form_name || !other.form_name) return form_name == other.form_name;
        const auto &left = *form_name, &right = *other.form_name;
        if (left.type != right.type || left.language != right.language ||
                left.has_name != right.has_name || left.native_name != right.native_name ||
                left.first_name != right.first_name || left.nickname != right.nickname) return false;
        for (size_t slot = 0; slot < left.words.size(); ++slot) {
            const auto &a = left.words[slot], &b = right.words[slot];
            if (a.id != b.id || a.part_of_speech != b.part_of_speech ||
                    a.has_form != b.has_form || a.english_form != b.english_form) return false;
        }
        return true;
    }

    bool operator==(const NativePerformanceChoice &other) const {
        return type == other.type && id == other.id && unnamed == other.unnamed &&
            source == other.source && species == other.species &&
            bool(story_event) == bool(other.story_event) && same_form(other);
    }
};

// Accept the actual print_name or list_name field borrowed by the native
// renderer/search filter. Equal visible text does not establish ownership.
static std::optional<NativePerformanceChoice> capture_native_performance_choice(
    uintptr_t caption_address);

} // namespace dfcn
