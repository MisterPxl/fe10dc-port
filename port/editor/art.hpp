#pragma once

#include "document.hpp"

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>

namespace fe10::editor::art {
using Color = ImU32;
constexpr Color rgb(unsigned hex, unsigned a = 255) {
    return IM_COL32(hex >> 16, (hex >> 8) & 255, hex & 255, a);
}
// Neutral greys, one blue for what is chosen. Colour on an icon or a word says what kind of thing it is.
constexpr Color ink = rgb(0x0f0f0f), frame = rgb(0x121212), panel = rgb(0x1c1c1c), band = rgb(0x282828),
    raised = rgb(0x2e2e2e), border = rgb(0x3a3a3a), hover = rgb(0x3c3c3c), text = rgb(0xd8d8d8),
    white = rgb(0xffffff), muted = rgb(0xa6a6a6), faint = rgb(0x8f8f8f), accent = rgb(0x2f7fe6),
    chosen = rgb(0x1d56a0), mint = rgb(0x7fd08a), gold = rgb(0xf0c063), red = rgb(0xf4877c), blue = rgb(0x6aa9f7),
    violet = rgb(0xc79bf2);

enum class Icon { None, Boat, File, Save, Play, Stop, Left, Right, Down, Plus, Minus,
                  Cross, Check, User, Class, Item, Terrain, Map, Bubble, Flag,
                  Pointer, Brush, Place, Gear, Undo, Redo, Grid, Copy, Bin, Up,
                  Folder, Box, Door };

void icon(Icon kind, ImVec2 center, Color color, float size = 18);
Icon place_icon(const string& kind);
Color side_color(const string& side);
void marker(ImVec2 center, float size, const string& side, bool faded = false);
void ground(ImVec2 top, float size, const string& id);
void flag(ImVec2 center, float size);
void corners(ImVec2 top, float size, Color color);
} // namespace fe10::editor::art
