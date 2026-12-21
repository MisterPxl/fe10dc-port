#pragma once

#include "fe10/gamemenu.h"

namespace fe10::ui::game_settings {

struct PointerInput {
    int hover = -1;
    int clicked = -1;
    int direction = 0;
    int slid = -1; // A slider row moved by the mouse, to `value`.
    int value = 0;
    bool back = false;
    bool primary = false;
};

bool open();
void hide();
PointerInput takePointerInput();
void show(int page, const char* title, bool atRoot, const GRows& rows, int selected,
          bool revealSelection, bool resetScroll);

} // namespace fe10::ui::game_settings
