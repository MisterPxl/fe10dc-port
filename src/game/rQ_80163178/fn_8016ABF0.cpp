#include "game/names.h"
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
void moveTableClearRejectedTiles(Unit*, void*);
int aiCountHurtAlliesOnMap(Unit*);
u8 itemMaxRange(u8*, Unit*);
s8 unitEffectiveMovement(Unit*);
int aiMoveLimitHpOrDefault(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
u16 aiThreatValueAtTile(int, int);
int aiCountHurtAlliesInRing(Unit*, int, int, int, int);
int aiTileBonusHalfThunk(Unit*, int, int, int);
int surroundingsScore(Unit*, int, int, int);
void unitEquipItem(Unit*, int);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
}
static inline int Score(Unit* u, s16 x, s16 y) {
    int s0 = aiTileBonusHalfThunk(u, x, y, 0);
    int s1 = s0 + surroundingsScore(u, x, y, 0);
    return s1 - (aiThreatValueAtTile((s8)x, (s8)y) >> 4);

}
static inline void Tie(Unit* u, s16& bx, s16& by, s16 x, s16 y) {
    int p0 = aiTileBonusHalfThunk(u, bx, by, 0);
    int a = p0 + surroundingsScore(u, bx, by, 0);
    int d;
    a -= aiThreatValueAtTile((s8)bx, (s8)by) >> 4;
    d = aiTileBonusHalfThunk(u, x, y, 0);
    d += surroundingsScore(u, x, y, 0);
    d -= aiThreatValueAtTile((s8)x, (s8)y) >> 4;
    if (a < d) {
        bx = x;
        by = y;
    }
}
extern "C" u32 aiUseItemReserve(Unit* u, int slot, int z, void* arg) {
    int bs;
    s16 bx;
    s16 by;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    int d;
    Inv* p;
    Map* m;
    int uy;
    int x0;
    int y1;
    m = &lbl_803EC898;
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    if (aiCountHurtAlliesOnMap(u) < 3) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    moveTableClearRejectedTiles(u, arg);
    p = &u->inv[slot];
    uy = u->y;
    bs = -1;
    bx = -1;
    ux = u->x;
    rng = unitEffectiveMovement(u);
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
                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                    u8 t = m->ter[0][(s8)x + (s8)y * 0x40];
                    if (t == 0 || t == u->tid) {
                        d = aiThreatValueAtTile((s8)x, (s8)y);
                        if (aiMoveLimitHpOrDefault(u) >= d) {
                            int n = aiCountHurtAlliesInRing(u, (s16)x, (s16)y, 1, p->item ? itemMaxRange(p->item, u) : 0);
                            if (n && n > bs) {
                                bs = n;
                                bx = x;
                                by = y;
                            } else if (n == bs) {
Tie(u, bx, by, x, y);
                            }
                        }
                    }
                }
            }
        }
    }
    if (bs != -1) {
        if (slot >= 0 && slot < 7) {
            unitEquipItem(u, slot);
            slot = 0;
        }
        aiStartMove(0x10, (s8)bx, (s8)by, 0, (s8)bx, (s8)by, (s8)slot, 0, 0);
        u->h3BE = bs * 0x19 + 0x33;
    }
    return bs != -1;
}
