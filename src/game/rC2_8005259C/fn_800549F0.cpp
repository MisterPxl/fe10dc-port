#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on

extern "C" void roundHPStep(void* p) {
        int k;
    int d;
    int e;
    Unit2* u;
    int x;
    int y;
    Q10* q;

    q = (Q10*)recordListCurrent(&lbl_803E7320);
    u = (Unit2*)armyUnitRecordFromIndex(q);
    x = q->x;
    y = q->y;
    k = q->a4;
    d = q->a8;
    e = q->ac;
    battleFieldsResetAll(&lbl_803C8E80);
    if (u) {
        battleInitFromTableWithUnit(&lbl_803C8E80, (u8*)u, -1);
        battleActionPrepare(&lbl_803C8E80);
        if (d) {
            battleHpChangeFirst(&lbl_803C8E80, d);
        }
        if (((UFull*)u)->flags & 0x10000dc) return;
    }
    switch (k) {
    case 0: roundHpEffectProcSpawn(p, 0); break;
    case 1: roundHpEffectProcSpawn(p, 0); break;
    case 2: roundHpEffectProcSpawn(p, 0); break;
    case 3: roundHpEffectProcSpawnAlt(p, 0); break;
    case 4: lavaEffectProcSpawn(p, x, y, e, d, 0); break;
    }
}
