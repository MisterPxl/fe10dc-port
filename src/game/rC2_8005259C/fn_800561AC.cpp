#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void roundHpStepAnimStart(void) {
    u8* b = armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320));
    battleResultsWriteBack(&lbl_803C8E80);
    unitAnimRecordStart(b, -1, 0x10, 0, 0);
}

extern "C" void cursorMoveToCommandUnitAlt(void) {
    Unit* u = lbl_803CA870.unit;
    mapCursorSetTilePos(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void roundEndStepNop(void) {
}

extern "C" void procWholeCondAtkSpawn(void* parent) {
    spriteCreateActive(lbl_8037E048, parent);
}

#if TARGET_PC   /* host layout: built by supportPointsAdjacencyAward (UnitVisitor) and called natively through neighbourUnitsOpenVisit */
typedef struct UnitCtx4 {
    void* f0;
    Unit2* u;
} UnitCtx4;
#else
typedef struct UnitCtx4 {
    u32 f0;
    Unit2* u;
} UnitCtx4;
#endif
extern "C" void supportPointsAwardNeighbour(UnitCtx4* c, Unit2* b) {
    Unit2* a = c->u;
    if (b->f4->b8 == a->f4->b8 && b->pers->wdc) {
        if (unitSupportIndexOfPerson(b, a->pers) >= 0) {
            unitSupportIndexOfPerson(c->u, b->pers);
            if (c->u->f8 != b) {
                supportPointsAwardPair(c->u, b, 1);
            } else {
                supportPointsAwardPair(c->u, b, 2);
            }
        }
    }
}
