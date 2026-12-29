#include "game/names.h"
// battleSeqGaugesMoving: 8/35, r30/r31 swap between i and p. mapBattleExitApplyResult: 5/70, first d gets r31, want r30.
BOOL battleSeqGaugesMoving(Battle* p) {
    int i;
    Battle* b = p;
    for (i = 0; i < 2; i++) {
        if (fxEntityHasModel(ChGet(p, i)) != 0) {
            Queue* q = p->q[i];
            if (q != NULL && q->head != q->tail) {
                return 1;
            }
        }
    }
    return 0;
}

void mapBattleExitApplyResult(void* p) {
    void* a;
    UnitD* d;
    battleResultsWriteBack(&lbl_803C8E80);
    UnitH* u = battleDownedCombatant(&lbl_803C8E80);
    if (u != NULL) {
        d = u->m3f0;
        if (d != NULL && unitCanJoinParty(d) == 0) {
            d->flags |= 0x10;
        }
    }
    a = lbl_803C8E80.m3f0;
    void* b = lbl_803C8E80.m890;
    if (a != NULL && b != NULL) {
        unitTurnTowardUnit(a, b, 0, 0, 0);
        unitTurnTowardUnit(b, a, 0, 0, 0);
    }
    u = battleUnitForFlaggedSide(&lbl_803C8E80);
    if (u != NULL) {
        d = u->m3f0;
        if (d != NULL) {
            mapViewSettingsLoadFromBuffer();
            procCcActorSpawn(d, p);
        }
    }
    if (lbl_803C8E80.flags & 0x00200000) {
        nodeDestroy(p);
    }
}

