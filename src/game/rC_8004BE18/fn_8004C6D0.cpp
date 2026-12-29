#include "game/names.h"
#include "game/rC_8004BE18/helpbox.h"
#pragma use_lmw_stmw on

extern "C" int menuSelectDrop(void* a, Menu* b, MenuEntry* c) {
    if (c->active) {
        helpBoxY(b, c, lbl_804CA1D0);
        return 0;
    }
    menuNodeCreate(lbl_803CAA68, b, 0);
    return 4;
}
