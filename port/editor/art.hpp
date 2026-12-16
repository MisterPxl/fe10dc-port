#pragma once

#include "document.hpp"

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>

namespace fe10::editor::art {
using Color = ImU32;
constexpr Color rgb(unsigned hex, unsigned a = 255) {
    return IM_COL32(hex >> 16, (hex >> 8) & 255, hex & 255, a);
}
constexpr Color ink = rgb(0x10151e), panel = rgb(0x191f2a), raised = rgb(0x242d3b),
    border = rgb(0x303a49), hover = rgb(0x313e50), text = rgb(0xebeff6),
    muted = rgb(0xa6b3c5), faint = rgb(0x8594ac), mint = rgb(0x75e2c2),
    dark = rgb(0x0d2929), pine = rgb(0x203f40), gold = rgb(0xffcf80),
    red = rgb(0xff978c), blue = rgb(0x8bc4ff);

enum class Icon { None, Boat, File, Save, Play, Stop, Left, Right, Down, Plus, Minus,
                  Cross, Check, User, Class, Item, Terrain, Map, Bubble, Flag,
                  Pointer, Brush, Place, Gear, Undo, Redo, Grid, Copy, Bin, Up };

void icon(Icon kind, ImVec2 center, Color color, float size = 18);
Color side_color(const string& side);
void marker(ImVec2 center, float size, const string& side, bool faded = false);
void ground(ImVec2 top, float size, const string& id);
void flag(ImVec2 center, float size);
void thumbnail(ImVec2 top, ImVec2 size, const Chapter& c);
void corners(ImVec2 top, float size, Color color);
} // namespace fe10::editor::art
