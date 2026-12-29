#include "game/names.h"
/* aiBuildDangerMap (0xFB8): complete draft, round 21, written from the disassembly. Level `other`: 1004 of 1006
 * instructions, same calls, constants and control flow. What differs (tools/equiv/dd.py):
 *   - the original re-extends the damage before clamping it (`clrlwi r0,rD,16; cmplwi r0,0xff`) in both write
 *     loops; ours compares the register directly (the two missing instructions). u16/int/u32 locals, a cast, an
 *     inline taking u16 and opt_propagation off all gave the same code;
 *   - `buf + (xx + yy * w)` is added in the other operand order in the two write loops;
 *   - the two out-parameter addresses of aiSimulateDuelOutcome and a few loads at loop heads are scheduled one slot apart,
 *     the spilled locals sit in other stack slots, and registers differ (the original spills eleven values).
 * The check_func.py "wrong reference" lines are artefacts of the 8-byte shift.
 * AI: builds the "danger" grid for unit `u` (names guessed). For every enemy `v` on the map that can act against
 * `u`, pick its best melee weapon (range <= 1, highest itemSlotMight) and its best ranged weapon (longest range, then
 * highest itemSlotMight), simulate `v` attacking `u` with each (battleInitFromBlocks / battleSequenceRunWithVantageRoll / aiSimulateDuelOutcome) and take the
 * expected damage. The damage is written (as a maximum per tile, in a scratch byte buffer) on every tile around `u`
 * within u's move that `v` can attack with that weapon (grid g4 after aiMarkItemThreatRangeWithSkills) and then added, saturating at
 * 0xFF, to grid g3. A last pass adds trap damage (objects of kind 0xE from mapObjFindAt) to g3.
 * Notes for a port:
 *   - Blk is aiTileClosedToArmy2Unit (matched in fn_801658E4.cpp) inlined by the original five times; keep one copy.
 *   - The two battle-side templates are lbl_8036B0F0 (target side) and lbl_8036B0E0 (attacker side), both
 *     {0, 0, 0, 0, 1, 0, 0} in the DOL; they are read through externs here.
 *   - lbl_8036B100 is the empty allocation tag "" (8 zero bytes in .rodata).
 *   - The original uses _savegpr_14 (no stmw), hence the pragma.
 */
#include "game/rQ_80163178/common.h"
#pragma use_lmw_stmw off
#define ABS(a) ((a) < 0 ? -(a) : (a))
#if TARGET_PC
struct Bs { FE10_P32(Unit) u; s8 x; s8 y; u8 k; u8 p7; u32 a; u32 b; };
#else
struct Bs { Unit* u; s8 x; s8 y; u8 k; u8 p7; u32 a; u32 b; };
#endif
extern "C" {
void mapPlaneFill(Map*, int, int);
void* heapAllocActive(int, const char*, int);
void gameHeapFree(void*);
int mapPlaneByteSize(Map*, int);
void scoreTablePtrSet(Map*, void*);
void DCZeroRange(void*, u32);
s8 unitEffectiveMovement(Unit*);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
int unitPairNotInRelationList(Unit*, Unit*);
int unitCanUseWeaponItem(Unit*, u8*);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u8 itemSlotMight(Inv*);
u32 aiUnitCanReachTarget(Unit*, Unit*, Inv*);
u8 unitEquippedWeaponIndex(Unit*);
void battleInitFromBlocks(void*, void*, void*);
#if TARGET_PC
FE10_PROTO ptr32<void> aiWorkBufferGet(void);
#else
void* aiWorkBufferGet(void);
#endif
void battleSequenceRunWithVantageRoll(u8*, int);
#if TARGET_PC
FE10_PROTO void aiSimulateDuelOutcome(u8*, u8*, int*, int*, p32arg);
#else
void aiSimulateDuelOutcome(u8*, u8*, int*, int*, int);
#endif
void aiMarkItemThreatRangeWithSkills(Unit*, Inv*);
u8* aiActiveSeqRecordGet(void);
int kind5NodeExists(int, int, int);
void battleInitFromTableWithUnit(u8*, Unit*, int);
void battleActionPrepare(u8*);
u8* mapObjFindAt(u8*, int, int, int);
int intervalIsDue(u8*, int);
extern Bs lbl_8036B0E0;
extern Bs lbl_8036B0F0;
extern const char lbl_8036B100[];
extern u8 lbl_803C8E80[];
extern u8 lbl_803CB770[];
extern u8 lbl_803CAB38[];
}
static inline u8 Rng(Inv* p, Unit* v) {
    return p->item ? itemMaxRangeWithSkill(p->item, v) : 0;
}
/* aiTileClosedToArmy2Unit inlined */
static inline int Blk(Unit* u, s8 x, s8 y) {
    u8* s;
    int r;
    if (!u || u->team[8] != 2) {
        return 0;
    }
    s = aiActiveSeqRecordGet();
#if TARGET_PC
    if (s && (fe10_ld32(s + 0x14) & 0x800)) {
#else
    if (s && (*(u32*)(s + 0x14) & 0x800)) {
#endif
        return 0;
    }
    if (lbl_803EC898.ter[4][x + y * 0x40] != 0) {
        r = 0;
        if (kind5NodeExists(0xD, x, y) || kind5NodeExists(0x2A, x, y) || kind5NodeExists(0xE, x, y) || kind5NodeExists(9, x, y)) {
            r = 1;
        }
        return r;
    }
    return 0;
}
static inline const u8& MaxB(const u8& a, const u8& b) {
    return a < b ? b : a;
}
/* expected damage of v attacking u with v's inventory slot `slot` */
/* lbl_8036B0F0/lbl_8036B0E0 are emitted as their Wii bytes on the host too (tools/port/wii_data.txt), so the
   struct copy keeps p7 (byte 7) = 1 */
#define BS_TPL_A lbl_8036B0F0
#define BS_TPL_B lbl_8036B0E0
#define SIM(d, slot) { \
    int o1, o2; \
    Bs a = BS_TPL_A; \
    a.u = u; a.x = u->x; a.y = u->y; a.k = unitEquippedWeaponIndex(u); \
    Bs b = BS_TPL_B; \
    b.u = v; b.x = v->x; b.y = v->y; b.k = slot; \
    battleInitFromBlocks(lbl_803C8E80, &b, &a); \
    scoreTablePtrSet(&lbl_803EC898, aiWorkBufferGet()); \
    battleSequenceRunWithVantageRoll(lbl_803C8E80, 0xf); \
    aiSimulateDuelOutcome(lbl_803C8E80, lbl_803C8E80 + 0x4a0, &o1, &o2, 0); \
    d = (u16)o1; }
/* tile (x, y) is on the path grid, free, and not blocked for u */
#define OPEN(mm, x, y) (lbl_803EC898.curS[(s8)(x) + (s8)(y) * 0x40] >= 0 && lbl_803EC898.b5S[(s8)(x) + (s8)(y) * 0x40] == 0 && !Blk(u, x, y))
static inline BOOL Foe(Unit* u, Unit* v) {
    return (u8)armyRelation(u->team, v->team) == 1;
}
extern "C" void aiBuildDangerMap(Unit* u) {
    Map* m = &lbl_803EC898;
    u8* buf;
    void* save;
    int sz;
    int ux, uy, mv;
    int x, y;
    int xx, yy, x0, y0, x1, y1;
    u8 found;
    Unit* v;
    Inv* p;
    Inv* p1;
    Inv* p2;
    int i, i1, i2;
    u16 d1, d2;

    mapPlaneFill(m, 8, 0);
    sz = ((s16)(lbl_803EC898.w * m->h) + 0x1f) & ~0x1f;
    buf = (u8*)heapAllocActive(sz, lbl_8036B100, 0);
    save = heapAllocActive(mapPlaneByteSize(m, 6), lbl_8036B100, 0);
    DCZeroRange(buf, sz);
    uy = u->y;
    ux = u->x;
    mv = unitEffectiveMovement(u);
    found = 0;
    scoreTablePtrSet(m, save);
    aiBuildMoveRangeOwnArmy(u, 0xc, -1);
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            u8 t = m->ter[0][(s8)x + (s8)y * 0x40];
            if (t == 0) {
                continue;
            }
            v = UnitGet(t);
            if (!Foe(u, v)) {
                continue;
            }
            if (v->flags10C & 0x9d) {
                continue;
            }
            if (!unitPairNotInRelationList(v, u)) {
                continue;
            }
            i2 = -1;
            i1 = -1;
            p1 = 0;
            p2 = 0;
            p = v->inv;
            for (i = 0; i < 7; i++, p++) {
                if (!p || !p->item) {
                    break;
                }
                if (unitCanUseWeaponItem(v, p->item)) {
                    if (Rng(p, v) > 1) {
                        if (!p2 || Rng(p, v) > Rng(p2, v)
                            || (Rng(p, v) == Rng(p2, v) && itemSlotMight(p) > itemSlotMight(p2))) {
                            i2 = i;
                            p2 = p;
                        }
                    } else {
                        if (!p1 || itemSlotMight(p) > itemSlotMight(p1)) {
                            p1 = p;
                            i1 = i;
                        }
                    }
                }
            }
            if (!p1 && !p2) {
                continue;
            }
            d1 = 0;
            d2 = 0;
            if (p1 && aiUnitCanReachTarget(v, u, p1) == 1) {
                SIM(d1, i1);
                if (d1 == 0) {
                    i1 = -1;
                }
            }
            if (p2 && aiUnitCanReachTarget(v, u, p2) == 1) {
                SIM(d2, i2);
                if (d2 == 0) {
                    i2 = -1;
                }
            }
            if (d1 == 0 && d2 == 0) {
                continue;
            }
            aiBuildMoveRangeOwnArmy(v, 6, -1);
            if (i1 >= 0) {
                aiMarkItemThreatRangeWithSkills(v, &v->inv[i1]);
                scoreTablePtrSet(m, save);
                x0 = ux - mv;
                if (x0 < m->x0) {
                    x0 = m->x0;
                }
                yy = uy - mv;
                if (yy < m->y0) {
                    yy = m->y0;
                }
                x1 = ux + mv;
                if (x1 > m->x1 - 1) {
                    x1 = m->x1 - 1;
                }
                y1 = uy + mv;
                if (y1 > m->y1 - 1) {
                    y1 = m->y1 - 1;
                }
                for (; yy <= y1; yy++) {
                    for (xx = x0; xx <= x1; xx++) {
                        if (mv >= ABS(ux - xx) + ABS(uy - yy) && OPEN(m, xx, yy)) {
                            if (m->g4[(s8)xx + (s8)yy * 0x40] != 0 && m->g3[(s8)xx + (s8)yy * 0x40] < 0xff) {
                                u8* q = &buf[xx + yy * lbl_803EC898.w];
                                if (d1 > 0xff) {
                                    d1 = 0xff;
                                }
                                *q = MaxB(*q, (u8)d1);
                                found = 1;
                            }
                        }
                    }
                }
            }
            if (i2 >= 0) {
                aiMarkItemThreatRangeWithSkills(v, &v->inv[i2]);
                scoreTablePtrSet(m, save);
                x0 = ux - mv;
                if (x0 < m->x0) {
                    x0 = m->x0;
                }
                yy = uy - mv;
                if (yy < m->y0) {
                    yy = m->y0;
                }
                x1 = ux + mv;
                if (x1 > m->x1 - 1) {
                    x1 = m->x1 - 1;
                }
                y1 = uy + mv;
                if (y1 > m->y1 - 1) {
                    y1 = m->y1 - 1;
                }
                for (; yy <= y1; yy++) {
                    for (xx = x0; xx <= x1; xx++) {
                        if (mv >= ABS(ux - xx) + ABS(uy - yy) && OPEN(m, xx, yy)) {
                            if (m->g4[(s8)xx + (s8)yy * 0x40] != 0 && m->g3[(s8)xx + (s8)yy * 0x40] < 0xff) {
                                u8* q = &buf[xx + yy * lbl_803EC898.w];
                                if (d2 > 0xff) {
                                    d2 = 0xff;
                                }
                                *q = MaxB(*q, (u8)d2);
                                found = 1;
                            }
                        }
                    }
                }
            }
            if (found) {
                scoreTablePtrSet(m, save);
                x0 = ux - mv;
                if (x0 < m->x0) {
                    x0 = m->x0;
                }
                yy = uy - mv;
                if (yy < m->y0) {
                    yy = m->y0;
                }
                x1 = ux + mv;
                if (x1 > m->x1 - 1) {
                    x1 = m->x1 - 1;
                }
                y1 = uy + mv;
                if (y1 > m->y1 - 1) {
                    y1 = m->y1 - 1;
                }
                for (; yy <= y1; yy++) {
                    for (xx = x0; xx <= x1; xx++) {
                        if (mv >= ABS(ux - xx) + ABS(uy - yy) && OPEN(m, xx, yy)) {
                            u8* q = buf + xx;
                            int o = yy * lbl_803EC898.w;
                            u8 b = q[o];
                            if (b != 0) {
                                u32 s = b + m->g3[(s8)xx + (s8)yy * 0x40];
                                if (s > 0xff) {
                                    s = 0xff;
                                }
                                m->g3[(s8)xx + (s8)yy * 0x40] = s;
                                q[o] = 0;
                            }
                        }
                    }
                }
                found = 0;
            }
        }
    }
    battleInitFromTableWithUnit(lbl_803C8E80, u, -1);
    battleActionPrepare(lbl_803C8E80);
    scoreTablePtrSet(m, save);
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (OPEN(&lbl_803EC898, x, y)) {
                u8* t = mapObjFindAt(lbl_803CB770, (s8)x, (s8)y, 0xe);
                if (t && intervalIsDue(t, *(s16*)(lbl_803CAB38 + 0x12) + 1)) {
                    int s = (int)((f32)(t[6] * t[5]) / 100.0f) + m->g3[(s8)x + (s8)y * 0x40];
                    if (s > 0xffff) {
                        s = 0xffff;
                    }
                    if (s < 0) {
                        s = 0;
                    }
                    m->g3[(s8)x + (s8)y * 0x40] = s;
                }
            }
        }
    }
    gameHeapFree(save);
    gameHeapFree(buf);
}
