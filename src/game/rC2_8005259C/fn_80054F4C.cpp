#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" void stoneHitDamageApply(E3x* e) {
    WW* w = (WW*)recordListCurrent(&lbl_803E7320);
    int n;
    battleInitFromTableSingle(&lbl_803C8E80, armyUnitRecordFromIndex(w), -1);
    battleActionPrepare(&lbl_803C8E80);
    n = e->h34 - ((s16*)&lbl_803C8E80)[0x44a/2];
    n /= w->b;
    if (n > unitEffectiveMaxHp(&lbl_803C8E80)) n = unitEffectiveMaxHp(&lbl_803C8E80);
    if (n < 1) n = 1;
    e->b3b = n != 0;
    battleHpChangeFirst(&lbl_803C8E80, -n);
    attackEffectProcSpawnForStep(e, 0);
}
