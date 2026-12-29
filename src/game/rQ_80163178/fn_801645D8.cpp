#include "game/names.h"
/* AI: best staff/item target from a tile, scored by aiScoreActionOnTile (names guessed). */
#include "game/rQ_80163178/common.h"
#if TARGET_PC
struct Res {
    u8 x, y;
    u16 slot;
    FE10_P32(Unit) tgt;
    int score;
    u8 b;
};
#else
struct Res {
    u8 x, y;
    u16 slot;
    Unit* tgt;
    int score;
    u8 b;
};
#endif
extern "C" {
extern u8 lbl_80387338[];
void* memset(void*, int, u32);
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
int unitCanUseWeaponItem(Unit*, u8*);
void armyRelationTableBuild(u8*, int);
int aiTargetInReach(Unit*, Unit*, Inv*);
u32 itemMaxRangeWithSkill(u8*, Unit*);
u32 itemMinRangeBase(u8*, Unit*);
int mapDistanceWithin(int, int, int, int, u8);
void aiMarkAttackDiamond(int, int, u8, u8, int);
int aiScoreActionOnTile(Unit*, int, int, Res*, Filt*);
void unitEquipItem(Unit*, u16);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);

static inline u8 MaxR(Inv* it, Unit* u) {
    if (it->item) return itemMaxRangeWithSkill(it->item, u);
    return 0;
}
static inline u8 MinR(Inv* it, Unit* u) {
    if (it->item) return itemMinRangeBase(it->item, u);
    return 0;
}

#pragma auto_inline on
int aiChooseActionForTile(Unit* u, int x, int y) {
    Res best;
    Res cur;
    u8 mask[0x10];
    Filt f;
    Inv* it;
    int i;
    memset(&best, 0, 0x10);
    best.score = 0x80000000;
    best.tgt = 0;
    mapPlaneFill(&lbl_803EC898, 6, -1);
    mapPlaneSelect(&lbl_803EC898, 6);
    lbl_803EC898.cur[(s8)x + (s8)y * 0x40] = 0;
    memset(&cur, 0, 0x10);
    for (i = 0, it = u->inv; i < 7; i++, it++) {
        if (!it || !it->item) break;
        if (!unitCanUseWeaponItem(u, it->item)) continue;
        cur.slot = i;
        armyRelationTableBuild(mask, 1);
        for (int id = 1; id <= 0xFE; id++) {
            Unit* t = UnitGet(id);
            if (t->person && mask[t->team[8]] && aiTargetInReach(u, t, it) && !(t->flags10C & 0x10000DC) && !MapOutU(&lbl_803EC898, t)) {
                if (mapDistanceWithin(x, y, t->x, t->y, MaxR(it, u))) {
                    u8 a = MaxR(it, u);
                    aiMarkAttackDiamond(t->x, t->y, MinR(it, u), a, 7);
                    cur.tgt = t;
                    f.vt = lbl_80387338;
                    f.u = u;
                    if (aiScoreActionOnTile(u, x, y, &cur, &f) && cur.score > best.score) {
                        best = cur;
                    }
                }
            }
        }
    }
    if (best.tgt) {
        if (best.slot < 7) {
            unitEquipItem(u, best.slot);
            best.slot = 0;
        }
        aiStartMove(0xF, (s8)best.x, (s8)best.y, best.tgt, best.tgt->x, best.tgt->y, (s8)best.slot, 0, 0);
        return 1;
    }
    return 0;
}
}
