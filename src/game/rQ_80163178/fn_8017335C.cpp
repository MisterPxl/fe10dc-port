#include "game/names.h"
#include "game/rQ_80163178/common.h"
extern "C" {
extern ListHdr lbl_803E7320[];
void* memset(void*, int, u32);
void aiHookNop(AiCfg*, Unit*);
void moveSessionStartForUnit(AiAct*, Unit*);
void moveSessionRestorePosition(AiAct*);
void aiBuildDangerMap(Unit*);
void armyRelationTableBuild(u8*, int);
void* recordListAt(ListHdr*, int);
Unit* armyUnitRecordFromIndex(void* e);
s16 unitEffectiveMaxHp(Unit*);
int unitIsAutoControlled(Unit*);
int aiUpdateLowHpFlag(Unit*);
int aiUseItemOnSelf(Unit*, u16);
int aiTakeHealItemFromUnit(Unit*, u16);
}
#pragma use_lmw_stmw off
extern "C" u8 aiPickBestHealItemUnit(void) {
    int k;
    AiAct* act;
    int m;
    Unit* best;
    int kind;
    int id;
    Unit* v;
    s16 h;
    u8 tbl[0xB];
    k = 0x10000;
    act = &lbl_803CA870;
    m = 0x80000000;
    best = 0;
    armyRelationTableBuild(tbl, 0);
    for (id = 1; id <= 0xFE; id++) {
        v = UnitGet(id);
        if (v->person && tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
            v->m3D0[0] = 0x40;
            v->b3BC = 0;
            aiHookNop(&lbl_804183F0, v);
            lbl_804183F0.done = 0;
            memset(lbl_804183F0.res, 0, 0x14);
            moveSessionStartForUnit(act, v);
            aiBuildDangerMap(v);
            if (unitIsAutoControlled(v) && aiUpdateLowHpFlag(v)) {
                if (aiUseItemOnSelf(v, k - 1)) {
                    h = v->h3BE;
 int s = 100.0f * h / unitEffectiveMaxHp(v);
                    if (s > m) {
                        m = s;
                        best = v;
                        kind = 0;
                    }
                }
                if (aiTakeHealItemFromUnit(v, k - 1)) {
                    h = v->h3BE;
 int s = 100.0f * h / unitEffectiveMaxHp(v);
                    if (s > m) {
                        m = s;
                        best = v;
                        kind = 1;
                    }
                }
            }
            lbl_804183F0.done = 0;
            moveSessionRestorePosition(act);
        }
    }
    if (best) {
        best->m3D0[0] = 0x40;
        best->b3BC = 0;
        aiHookNop(&lbl_804183F0, best);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, best);
        aiBuildDangerMap(best);
        if (kind == 0) {
            int k2 = 0x10000;
            aiUseItemOnSelf(best, k2 - 1);
        } else {
            int k2 = 0x10000;
            aiTakeHealItemFromUnit(best, k2 - 1);
        }
    }
    return lbl_804183F0.done;
}
extern "C" Unit* aiPickBestHealItemUnitFromList(ListHdr* l) {
    int k;
    AiAct* act;
    int m;
    Unit* best;
    int i;
    Unit* v;
    s16 h;
    k = 0x10000;
    act = &lbl_803CA870;
    m = 0x80000000;
    best = 0;
    for (i = 0; i < l->n; i++) {
        v = armyUnitRecordFromIndex(recordListAt(l, i));
        v->m3D0[0] = 0x40;
        v->b3BC = 0;
        aiHookNop(&lbl_804183F0, v);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, v);
        aiBuildDangerMap(v);
        if (unitIsAutoControlled(v) && aiUpdateLowHpFlag(v)) {
            if (aiUseItemOnSelf(v, k - 1)) {
                h = v->h3BE;
 int s = 100.0f * h / unitEffectiveMaxHp(v);
                if (s > m) {
                    m = s;
                    best = v;
                }
            }
            if (aiTakeHealItemFromUnit(v, k - 1)) {
                h = v->h3BE;
 int s = 100.0f * h / unitEffectiveMaxHp(v);
                if (s > m) {
                    m = s;
                    best = v;
                }
            }
        }
        lbl_804183F0.done = 0;
        moveSessionRestorePosition(act);
    }
    return best;
}
