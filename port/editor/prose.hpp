#pragma once

#include <imgui.h>
#include <string>

namespace fe10::editor::ui {
// What was typed in the last frame. All but `changed` only in a field that `flows`, where these keys leave the text alone.
struct Typed {
    bool changed = false;
    bool next = false;  // Enter. Shift + Enter breaks the line
    bool back = false;  // Backspace in an empty text
    bool undo = false;  // undo, with nothing left to undo in the field
    int turn = 0;       // Tab: 1, with Shift: -1
};
enum class Caret { Keep, End, All }; // All: with the whole text selected
// A field for several lines of text. It wraps at the width of the panel and grows with the text, but at least to `least`.
// ImGui's own field cannot wrap before 1.92. The wrap is only drawn: it never puts a line break in the text.
// Anything but Keep starts to write in it, as a click does.
Typed prose(const char* id, std::string& value, float least, bool flows = false, Caret take = Caret::Keep);
} // namespace fe10::editor::ui
