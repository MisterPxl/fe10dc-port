#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" int beastTurnTargetsCollect(void* parent) {
    u8 buf[24];
    int i;
    pairListInit(&lbl_803E7320);
    armyRelationTableBuild(buf, 0);
    for (i = 1; i <= 0xfe; i++) {
        UFull* u = GetU(i);
        if (u->ec && buf[u->f4->b8] && !(u->flags & 4) && mapSquareInBounds(lbl_803EC898, u->x, u->y) && *(s16*)lbl_803CAB38.pad12 > 1 && unitTransformGaugeTurnAdvance((Unit2*)u) && !unitGetTransformGauge((Unit2*)u)) {
            recordListAppendInit(&lbl_803E7320, u->x, u->y, u->fc, 0);
        }
    }
    if (lbl_803E7320.i0 != 0) {
        spriteCreateActive(lbl_8037DD48, parent);
        return 1;
    }
    return 0;
}
