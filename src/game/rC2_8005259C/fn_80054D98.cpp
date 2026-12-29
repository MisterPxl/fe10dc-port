#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" int statusRecoveryTargetsCollect(void* parent, u8 n) {
    u8 buf[24];
    int i;
    pairListInit(&lbl_803E7320);
    armyRelationTableBuild(buf, 0);
    for (i = 1; i <= 0xfe; i++) {
        UFull* u = GetU(i);
        if (u->ec == 0) continue;
        if (!buf[u->f4->b8]) continue;
        if (!unitStatusWearsOffAfterTick(u->sk, n) || (u->flags & 0x10000dc)) {
            unitTimersTick(u->sk, n);
        } else {
            recordListAppendInit(&lbl_803E7320, u->x, u->y, u->fc, n);
        }
    }
    if (lbl_803E7320.i0 == 0) {
        return 0;
    }
    spriteCreateActive(lbl_8037DE20, parent);
    return 1;
}
