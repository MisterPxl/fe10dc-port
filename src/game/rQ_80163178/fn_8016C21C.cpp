#include "game/names.h"
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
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
s16 unitEffectiveResistance(Unit*);
u32 aiWarpDestinationTileFind(Unit*, Unit*, s16*, s16*);
void aiStartMove(int, int, int, Unit*, int, int, int, int, int);
}
extern "C" u32 aiUseItemMShield(Unit* u, int slot, Filter* f, void* arg) {
    Map* m = &lbl_803EC898;
    s16 bx;
    u8 bs;
    s16 by;
    Unit* bv;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    Unit* v;
    int uy;
    int x0;
    int y1;
    Inv* p;
    int bx2;
    s16 ox;
    s16 oy;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    moveTableClearRejectedTiles(u, arg);
    p = &u->inv[slot];
    aiMarkItemThreatRangeNoSkills(u, p);
    uy = u->y;
    bs = 0xFF;
    bv = 0;
    ux = u->x;
    bx2 = (p->item ? itemMaxRange(p->item, u) : 0);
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
                        if (!((lbl_804183F0.flags & 4) == 0 && f->check(v))) {
                            if (bs >= unitEffectiveResistance(v)) {
                                if (aiPickFreeNeighbourTile(u, aiMoveLimitHpOrDefault(u), (s16)x, (s16)y, arg, &ox, &oy)) {
                                    bs = unitEffectiveResistance(v);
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
    if (bv) {
        if (slot >= 0 && slot < 7) {
            unitEquipItem(u, slot);
            slot = 0;
        }
        aiStartMove(0x10, (s8)bx, (s8)by, bv, bv->x, (s8)*(u8*)&bv->y, (s8)slot, 0, 0);
    }
    return bv != 0;
}
extern "C" u32 aiUseItemWarp(Unit* u, int slot, Filter* f, void* arg) {
    Map* m = &lbl_803EC898;
    s16 bx;
    u8 bs;
    s16 by;
    Unit* bv;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    Unit* v;
    int uy;
    int x0;
    int y1;
    Inv* p;
    int bx2;
    s16 ox;
    s16 oy;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    moveTableClearRejectedTiles(u, arg);
    p = &u->inv[slot];
    aiMarkItemThreatRangeNoSkills(u, p);
    uy = u->y;
    bs = 0;
    bv = 0;
    ux = u->x;
    bx2 = (p->item ? itemMaxRange(p->item, u) : 0);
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
                        if (!(v->flags10C & 1) && !((lbl_804183F0.flags & 4) == 0 && f->check(v))) {
                            if (!(v->w3B4 & 9) && (u8)bs <= unitEffectiveLevel(v)) {
                                if (aiPickFreeNeighbourTile(u, aiMoveLimitHpOrDefault(u), (s16)x, (s16)y, arg, &ox, &oy)) {
                                    bs = unitEffectiveLevel(v);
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
    if (bv) {
        if (aiWarpDestinationTileFind(u, bv, &ox, &oy) == 1) {
            if (slot >= 0 && slot < 7) {
                unitEquipItem(u, slot);
                slot = 0;
            }
            aiStartMove(0x10, (s8)bx, (s8)by, bv, bv->x, (s8)*(u8*)&bv->y, (s8)slot, ox, oy);
        } else {
            bv = 0;
        }
    }
    return bv != 0;
}
