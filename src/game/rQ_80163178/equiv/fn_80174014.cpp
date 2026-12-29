#include "game/names.h"
/* aiPickUnitSeqStaged (0x4F8): complete draft, round 21, written from the disassembly. Functionally equal at
 * `regs` level (tools/check_regs.py, round 21; 30 words differ in registers). `Filt* fp` and the u8 `tx`/`ty` are
 * what the original code shape needs (pointer held in r29, late sign extension).
 * AI: skill-driven attack choice over all AI units (names guessed). For each AI unit with skill lbl_804CA5C4 the
 * free tiles in its move range are collected into lbl_803E7320 (filter object with vtable lbl_803878E0), then the
 * target pickers aiPickUnitSeqStartFromList, aiPickBestHealStaffUnitFromList, aiPickBestHealItemUnitFromList, aiPickBestUnitByAttack are tried in order of priority; a hit by a
 * better (lower) picker than any before resets the best score. The unit whose target has the highest h3BE wins and
 * attacks it (action 0x2C with skill lbl_804CA4EC, else 0x12).
 * Faithful oddity: when `mode` is 3 or 4 and all four pickers return 0 the original still reads t->h3BE through
 * the null result (address 0x3BE); a port should skip the comparison when t is 0.
 */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
extern u8 lbl_803878E0[];
extern u8 lbl_80387338[];
extern ListHdr lbl_803E7320[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C4;
FE10_PROTO extern void *lbl_804CA4EC;
#else
extern u32 lbl_804CA5C4;
extern u32 lbl_804CA4EC;
#endif
void* memset(void*, int, u32);
void aiHookNop(AiCfg*, Unit*);
void moveSessionStartForUnit(AiAct*, Unit*);
void moveSessionRestorePosition(AiAct*);
void aiBuildDangerMap(Unit*);
void armyRelationTableBuild(u8*, int);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
void pairListInit(ListHdr*);
void neighbourUnitsOpenVisit(void*, int, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
s8 unitEffectiveMovement(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
Unit* aiPickUnitSeqStartFromList(ListHdr*);
Unit* aiPickBestHealStaffUnitFromList(ListHdr*);
Unit* aiPickBestHealItemUnitFromList(ListHdr*);
Unit* aiPickBestUnitByAttack(ListHdr*);
void aiPickFreeNeighbourTile(Unit*, u16, int, int, void*, s16*, s16*);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
}
/* collect the free tiles in f->u's move range */
static inline void Scan(Filt* f) {
    int ux, uy, rng, x0, y, x1, y1, x;
    aiBuildMoveRangeOwnArmy(f->u, 6, -1);
    ux = f->u->x;
    uy = f->u->y;
    rng = unitEffectiveMovement(f->u);
    x0 = ux - rng;
    if (x0 < lbl_803EC898.x0) {
        x0 = lbl_803EC898.x0;
    }
    y = uy - rng;
    if (y < lbl_803EC898.y0) {
        y = lbl_803EC898.y0;
    }
    x1 = ux + rng;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + rng;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            if (rng >= ABS(ux - x) + ABS(uy - y)) {
                if (lbl_803EC898.curS[(s8)x + (s8)y * 0x40] >= 0 && lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(f->u, (s8)x, (s8)y) && lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] == 0) {
                    neighbourUnitsOpenVisit(f, (s8)x, (s8)y);
                }
            }
        }
    }
}
extern "C" u8 aiPickUnitSeqStaged(void) {
    AiAct* act;
    int mode;
    int m;
    Unit* best;
    Unit* tgt;
    Unit* v;
    Unit* t;
    int id;
    u8 tbl[0xB];
    Filt f;
    Filt b;
    s16 ox;
    s16 oy;
    Filt* fp;
    act = &lbl_803CA870;
    mode = 4;
    m = 0x80000000;
    best = 0;
    tgt = 0;
    armyRelationTableBuild(tbl, 0);
    fp = &f;
    for (id = 1; id <= 0xFE; id++) {
        v = UnitGet(id);
        if (v->person) {
            if (tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
                v->m3D0[0] = 0x40;
                v->b3BC = 0;
                aiHookNop(&lbl_804183F0, v);
                lbl_804183F0.done = 0;
                memset(lbl_804183F0.res, 0, 0x14);
                moveSessionStartForUnit(act, v);
                aiBuildDangerMap(v);
                if (skillTableHasName(v->skills, lbl_804CA5C4)) {
                    f.u = v;
                    f.vt = lbl_803878E0;
                    pairListInit(lbl_803E7320);
                    Scan(fp);
                    if (lbl_803E7320->n != 0) {
                        if ((t = aiPickUnitSeqStartFromList(lbl_803E7320)) != 0) {
                            if (mode != 0) {
                                mode = 0;
                                m = 0x80000000;
                            }
                        } else if (mode >= 1 && (t = aiPickBestHealStaffUnitFromList(lbl_803E7320)) != 0) {
                            if (mode != 1) {
                                mode = 1;
                                m = 0x80000000;
                            }
                        } else if (mode >= 2 && (t = aiPickBestHealItemUnitFromList(lbl_803E7320)) != 0) {
                            if (mode != 2) {
                                mode = 2;
                                m = 0x80000000;
                            }
                        } else if (mode >= 3 && (t = aiPickBestUnitByAttack(lbl_803E7320)) != 0) {
                            if (mode != 3) {
                                mode = 3;
                                m = 0x80000000;
                            }
                        }
#if TARGET_PC
                        /* the original reads 0x3BE through a null t (all pickers 0); the host page zero faults */
                        if (t != 0 && t->h3BE > m)
#else
                        if (t->h3BE > m)
#endif
                        {
                            best = v;
                            tgt = t;
                            m = t->h3BE;
                        }
                    }
                }
                lbl_804183F0.done = 0;
                moveSessionRestorePosition(act);
            }
        }
    }
    if (best) {
        u8 tx, ty;
        best->m3D0[0] = 0x40;
        best->b3BC = 0;
        aiHookNop(&lbl_804183F0, best);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, best);
        aiBuildDangerMap(best);
        aiBuildMoveRangeOwnArmy(best, 6, -1);
        b.u = best;
        b.vt = lbl_80387338;
        aiPickFreeNeighbourTile(best, 0xFFFF, tgt->x, tgt->y, &b, &ox, &oy);
        ty = tgt->y;
        tx = tgt->x;
        aiStartMove(skillTableHasName(best->skills, lbl_804CA4EC) ? 0x2C : 0x12, (s8)ox, (s8)oy, tgt, (s8)tx, (s8)ty, -1, 0, 0);
    }
    return lbl_804183F0.done;
}
