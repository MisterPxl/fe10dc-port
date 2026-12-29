#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void menuRowTintPulseConversationAlt(ObjB4* a, MenuEntry* m) {
    Color4 c;
    if (m->active == 2) {
        c = *textColourGet(0);
        gfxSetColourPacked(&c);
    } else if (a->b4) {
        Color4 c2 = *textColourGet(0x13);
        gfxSetColourPacked(&c2);
    } else {
        Color4 c3 = *textColourGet(1);
        gfxSetColourPacked(&c3);
    }
}
