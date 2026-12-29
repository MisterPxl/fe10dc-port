#include "game/names.h"
/* menuSelectUnequip (round 16): help box written out (y sum before the x call) and refreshProc expanded; uses _savegpr_27, so no use_lmw_stmw. */
#include "game/rC_8004BE18/helpbox.h"
extern "C" int menuSelectUnequip(void* a, Menu* b, MenuEntry* c) {
/*P*/
    u8 s;
    int oy;
    s16 y;
    const char* t;
    s16 x;
    MenuOwner* o;
    MenuProc* p;
/*E*/
    if (c->active) {
        y = c->y;
        o = b->owner;
        x = c->x;
        t = messageTextResolve(lbl_804CA1E8);
        oy = o->v64() - -y;
        helpWindowOpenForMessage(o->v60() - -x, oy - 0x3c, t, b);
        return 0;
    }
    soundSfxStart(lbl_8037D330, 0.0f);
    *((s8*)selectedItemSlotAddress(&lbl_803CA870) + 5) &= ~0x80;
    if (itemSlotAttrsPtr(selectedItemSlotAddress(&lbl_803CA870))->flags0 & 0x100) {
        spriteCreateActive(lbl_8037B348, b->proc);
    }
    p = b->proc;
    s = p->a6;
    menuNodeRebuildRows(p);
    p->a6 = s;
    return 5;
}
