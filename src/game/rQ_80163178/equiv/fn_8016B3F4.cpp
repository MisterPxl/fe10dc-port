#include "game/names.h"
/* aiUseItemSilence (0x518): functionally equal at `regs` level (tools/check_regs.py, round 20). AI: use the item in
 * `slot` (a stealing-type action) on the best unit in range that carries something worth taking; aiUseItemSleep is
 * the same routine with another target test (names guessed). From the round 12 draft in wip/near2.cpp.
 * What was wrong in the draft (it was `other`, not just registers): it built both battle-side structs before
 * unitEquippedWeaponIndex(v); the original copies the target side's template, fills it, calls unitEquippedWeaponIndex, and only then copies
 * the actor side's template. `Do` is an inline so that the first-declared struct gets the lower stack slot, and it
 * takes ox/oy by reference so that they are re-read from the stack after the call.
 * Caveats: the two templates are written as aggregate initialisers; the original reads lbl_8036B238 (target,
 * {0,0,0,0,1,0,0x1000000}) and lbl_8036B228 (actor, {0,0,0,0,0,0,0x1000000}); values checked against the DOL, their
 * .rodata order is not reproduced. The P-block declaration order comes from an old register search.
 */
/* symcheck: (a) block 0 stays flagged, artefact: the original's asm has `lis r0, 0x803f` ... `subi r4, r4, 0x3768` unsymbolised (the half goes through a stack slot); 0x803F0000 - 0x3768 = lbl_803EC898, which is what ours loads. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
#if TARGET_PC
/* word 3 of the templates is 0x01000000 on the Wii: battleInitFromBlocks reads its first byte (+0xC, Spec::fc) with lbz.
   As a native u32 the 1 would land in byte 0xF, so the host keeps the four bytes. */
struct Bs { FE10_P32(Unit) u; s8 x; s8 y; u8 k; u8 p7; u32 a; u8 fc, fd, fe, ff; };
#define BS_W3 1
#else
struct Bs { Unit* u; s8 x; s8 y; u8 k; u8 p7; u32 a; u32 b; };
#define BS_W3 0x1000000
#endif
extern "C" {
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
void moveTableClearRejectedTiles(Unit*, void*);
void aiMarkItemThreatRangeNoSkills(Unit*, Inv*);
u8 itemMaxRange(u8*, Unit*);
s8 unitEffectiveMovement(Unit*);
int unitStatusAnyActive(void*);
u8 unitEffectiveLevel(Unit*);
int aiMoveLimitHpOrDefault(Unit*);
BOOL aiPickFreeNeighbourTile(Unit*, u16, int, int, void*, s16*, s16*);
void unitEquipItem(Unit*, int);
int aiUseItemBestTileSearch(Unit*, Unit*, Inv*, void*, s16*, s16*);
u8* itemSlotAttrsPtr(Inv*);
int unitItemUseGateOffensive(Unit*, u8*);
u8 unitEquippedWeaponIndex(Unit*);
void battleInitFromBlocks(void*, void*, void*);
void weaponSlotSetAndDispatch(void*, int);
s8 unitStaffHitRate(Unit*, Unit*);
s16 unitEffectiveMagic(Unit*);
extern const struct Bs lbl_8036B238;
extern const struct Bs lbl_8036B228;
extern u8 lbl_803C8E80[];
void aiStartMove(int, int, int, Unit*, int, int, int, int, int);
}
static inline void Do(Unit* u, Unit* v, s16& ox, s16& oy, int slot) {
    Bs b = {0, 0, 0, 0, 1, 0, BS_W3};
    b.u = v; b.x = v->x; b.y = v->y; b.k = unitEquippedWeaponIndex(v);
    Bs a = {0, 0, 0, 0, 0, 0, BS_W3};
    a.u = u; a.x = ox; a.y = oy; a.k = slot;
    battleInitFromBlocks(lbl_803C8E80, &a, &b);
}
static inline BOOL HasK(Unit* v, Inv*& q) {
    int i;
    q = v->inv;
    for (i = 0; i < 7; i++, q++) {
        if (!q || !q->item) {
            break;
        }
        if ((*(u32*)(itemSlotAttrsPtr(q) + 4) & 0x12) && unitItemUseGateOffensive(v, q->item)) {
            return 1;
        }
    }
    return 0;
}
extern "C" u32 aiUseItemSilence(Unit* u, int slot, Filter* f, void* arg) {
    Map* m = &lbl_803EC898;
/*P*/
    Unit* v;
    Inv* q;
    u8 bs;
    int ux;
    int rng;
    int x1;
    int x;
    s16 bx;
    s16 by;
    Unit* bv;
    int uy;
    int x0;
    int y1;
    int y;
    int bx2;
/*E*/
    s16 ox;
    s16 oy;
    int s;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    moveTableClearRejectedTiles(u, arg);
    aiMarkItemThreatRangeNoSkills(u, &u->inv[slot]);
    bv = 0;
    bs = 0;
    uy = u->y;
    ux = u->x;
    bx2 = (u->inv[slot].item ? itemMaxRange(u->inv[slot].item, u) : 0);
    {
        int b = unitEffectiveMovement(u);
        rng = b + bx2;
    }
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
                if (m->g4[(s8)x + (s8)y * 0x40]) {
                    u8 t = m->ter[0][(s8)x + (s8)y * 0x40];
                    if (t && t != u->tid) {
                        v = UnitGet(t);
                        if ((lbl_804183F0.flags & 4) || f->check(v)) {
                            if (!((*(u16*)((u8*)v + 0x110) >> 4) & 7) && (*(u16*)((u8*)v->job + 0xEE) & 1) && HasK(v, q)) {
                                if (aiUseItemBestTileSearch(u, v, &u->inv[slot], arg, &ox, &oy)) {
                                    Do(u, v, ox, oy, slot);
                                    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)slot);
                                    s = unitStaffHitRate(u, v);
                                    if (s >= 5 && bs <= s + unitEffectiveMagic(v)) {
                                        bs = s + unitEffectiveMagic(v);
                                        bx = ox;
                                        by = oy;
                                        bv = v;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (bv) {
        if (slot >= 0 && slot < 7) {
            unitEquipItem(u, slot);
            slot = 0;
        }
        aiStartMove(0x10, (s8)bx, (s8)by, bv, bv->x, (s8)*(u8*)&bv->y, (s8)slot, 0, 0);
        u->h3BE = bs;
    }
    return bv != 0;
}
