#include "game/names.h"
/* reinforceSelectDone: near miss, 53 of 109 words differ. Depends on types and helpers from ../fn_800235B8.cpp; goes there in address order. */
void reinforceSelectDone(Mnu* p) {
    switch (((u8*)lbl_803CA870)[0xC]) {
    case 0x81:
        procScriptGotoState(p, 0xB);
        break;
    default:
        procChildCountDec(p->p50);
        mnuAdd(p);
        reinforceChosenUnitsFirst();
        nodeUnblock(p);
        break;
    }
}
