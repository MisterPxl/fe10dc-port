#include "game/names.h"
/* AI: attack search with a named item, aiSearchAttackWithRange. */
#include "game/rM_8014C9F8/ai.h"
#if TARGET_PC
struct Obj { FE10_P32(u8) p; u8 d[0x24]; };
#else
struct Obj { u8* p; u8 d[0x24]; };
#endif
extern "C" {
extern void itemSlotClearReturnSelf(void*);
extern void itemSlotDtor(void*, int);
extern void itemSlotInitByName(void*, void*);
extern int aiPickActionTileRanged(Unit*, AiBest*, void*);

static inline int G(Unit* u) { return (s8)unitEffectiveMovement(u); }
#pragma use_lmw_stmw on
u8 aiSearchAttackWithRange(Filter* f, void* arg, void* itm, int act) {
    
    Unit* v;
    Unit* u;
    int i;
    int r;
    int d;
    u8 r0;
    
    Map* m = &lbl_803EC898;
    AiBest best;
    AiBest cur;
    Obj o;
    u8 tbl[0xC];
    u = lbl_803CA870.unit;
    actionStateSet(&lbl_803CA870, act);
    memset(&best, 0, 0x10);
    best.score = 0x80000000;
    best.t = NULL;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    memset(&cur, 0, 0x10);
    itemSlotClearReturnSelf(&o);
    itemSlotInitByName(&o, itm);
    cur.item = *(u16*)(o.p + 0xE);
    armyRelationTableBuild(tbl, 1);
    for (i = 1; i <= 0xFE; i++) {
        v = UnitGet(i);
        if (v->person && tbl[v->team[8]] && f->check(v)) {
            r = fn_8028DB44(u->y - v->y);
            d = fn_8028DB44(u->x - v->x);
            d += r;
            if (o.p != NULL) {
                r = (u8)itemMaxRangeWithSkill(o.p, u);
            } else {
                r = 0;
            }
            int g = G(u);
            if (d <= g + r && !(v->flags10C & 0x10000DC) && !MapOutU(&lbl_803EC898, v) && unitPairNotInRelationList(u, v)) {
                int b;
                if (o.p != NULL) {
                    r = (u8)itemMaxRangeWithSkill(o.p, u);
                } else {
                    r = 0;
                }
                if (o.p != NULL) {
                    b = (u8)itemMinRangeBase(o.p, u);
                } else {
                    b = 0;
                }
                aiMarkAttackDiamond(v->x, v->y, b, r, 7);
                cur.t = v;
                if (aiPickActionTileRanged(u, &cur, arg)) {
                    if (aiModeFlag1Set()) {
#if TARGET_PC
                        if (fe10_ld32(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#else
                        if (*(u32*)(aiActiveSeqRecordGet() + 0x14) & 0x100) {
#endif
                            if (!(cur.fl & 8)) goto P;
                            continue;
                        }
                    } else if (aiVersusModeActive() && (cur.fl & 8)) {
                        continue;
                    }
                    P:
                    if (cur.score > best.score) {
                        best = cur;
                    }
                }
            }
        }
    }
    if (best.t != NULL) {
        aiStartMove(lbl_803CA870.action, (s8)best.x, (s8)best.y, best.t, (s8)*(u8*)&best.t->x, best.t->y, (s8)best.item, 0, 0);
        u->b3BC |= best.fl;
        u->h3BE = best.score;
    }
    r0 = lbl_804183F0.done;
    itemSlotDtor(&o, -1);
    return r0;
}
}
