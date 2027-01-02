// All of these addst returns are in the chooser containing the caption
// iterator already used by native search. Resolve that same PE binding.
static ConversationWriter native_conversation_choice_writer(uintptr_t caller) {
    static const uintptr_t iterator = native_reference_address(native_history_profile_base(), 0x86d609);
    if (iterator && caller == iterator - (0x86d609 - 0x8689fe))
        return ConversationWriter::History;
    if (!iterator || caller < iterator - (0x86d609 - 0x86c524) ||
            caller > iterator + (0x86d84b - 0x86d609)) return ConversationWriter::None;
    const uintptr_t site = caller + 0x86d609 - iterator;
    if (site <= 0x86d210) return ConversationWriter::Prompt;
    switch (site) {
        case 0x86d3e7: return ConversationWriter::Query;
        case 0x86d71c: return ConversationWriter::Caption;
        case 0x86d7a3: return ConversationWriter::Label;
        case 0x86d84b: return ConversationWriter::Keyword;
        default: return ConversationWriter::None;
    }
}

static void capture_native_conversation_choice(NativeDrawnTextRow &row) {
    if (row.top_layer || !row.address) return;
    const auto writer = row.conversation_writer = native_conversation_choice_writer(row.native_caller);
    const bool caption = writer == ConversationWriter::Caption;
    if (!caption && writer != ConversationWriter::Label) return;

    // The caption copy and the label are two different stack strings.
    // The current sorted entry offset and the scroll window are still live
    // at either return, even if only the keyword row is inside the window.
    const auto frame = row.address + (caption ? 0x48 : 0x28);
    uintptr_t owner = 0, offset = 0;
    NativeBorrowedVector<uintptr_t> entries{};
    if (!native_history_copy(frame - 0xa0, owner) || !owner ||
            !native_history_copy(frame - 0x78, offset) || offset % sizeof(uintptr_t) ||
            !native_history_read_vector(owner + 0x38, entries) || !entries.valid(4096)) return;
    const auto entry = native_history_vector_at(entries, offset / sizeof(uintptr_t));
    if (!entry) return;
    auto item = std::make_shared<NativeConversationChoiceDraw>();
    if (!native_history_copy(frame - 0xbc, item->last_y) ||
            !native_history_copy(frame - 0xb8, item->first_y) ||
            !native_history_copy(frame - 0xb4, item->right) ||
            !native_history_copy(frame - 0xa8, item->keyword_y) ||
            row.y < item->first_y || row.y > item->last_y ||
            item->right <= row.x || item->right > row.draw_dimx ||
            item->keyword_y < row.y || item->keyword_y > row.y + 1024 ||
            (!caption && item->keyword_y != row.y)) return;
    // Save the complete vectors, not the shortened caption or just as many
    // green words as fitted on this frame. No borrowed strings escape addst.
    const auto join = [&](size_t field, size_t limit, std::string &out) -> int {
        NativeBorrowedVector<uintptr_t> parts{};
        if (!native_history_read_vector(entry + field, parts) || !parts.valid(limit)) return -1;
        std::string part;
        for (size_t i = 0; i < parts.size(); ++i) {
            if (!native_history_copy_string(native_history_vector_at(parts, i), part) ||
                    part.size() > 4096 || out.size() + part.size() + 1 > 65536) return -1;
            const auto text = trim_view(part);
            if (text.empty()) continue;
            if (!out.empty()) out.push_back(' ');
            out.append(text);
        }
        return static_cast<int>(parts.size());
    };
    const int lines = join(0x20, 1024, item->caption);
    if (lines < 1 || row.y < item->keyword_y - lines ||
            (caption && row.y == item->keyword_y) ||
            join(0x08, 256, item->keywords) < 0) return;
    item->top = item->keyword_y - lines - 1;
    row.conversation_choice = std::move(item);
}
