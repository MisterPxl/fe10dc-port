#include "game/names.h"
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
void aiBuildMoveRangeFromTileAnyArmy(int, int, Unit*, int, int);
void aiBuildMoveRangeFromTile(int, int, int, int, int);
void aiBuildMoveRangeFromTileForArmy(int, int, int, u8*, int, int);
void aiBuildMoveRangeFromTileOwnArmy(int, int, Unit*, int, int);
s8 unitEffectiveMovement(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
u16 aiThreatValueAtTile(int, int);
}
static inline int Cst(int x, int y) {
    return ((Map*)&lbl_803EC898)->cost2[(s8)x + (s8)y * 0x40];
}
static inline s16 CostAt(Unit* u, int x, int y) {
    if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] < 0) {
        return 0x7FFF;
    }
    return lbl_803EC898.cost2S[u->x + u->y * 0x40];
}
extern "C" void aiMoveTowardTileScoredFlood(Unit* u, int x_, int y_, u8 act, u32 thr, int fl, u8 f9, int rng) {
    int d;
    s16 d24;
    u16 bd;
    int b22;
    int ux;
    int x1;
    int y;
    int x;
    s16 bx;
    s16 by;
    s16 ax;
    s16 ay;
    s16 cx;
    s16 cy;
    int uy;
    int x0;
    int y1;
    if (x_ == u->x && y_ == u->y) {
        aiStartMove(act, (s8)x_, (s8)y_, 0, (s8)x_, (s8)y_, -1, 0, 0);
        return;
    }
    if (fl) {
        aiBuildMoveRangeFromTile(x_, y_, 0, 7, lbl_803EC898.w * lbl_803EC898.h);
    } else {
        aiBuildMoveRangeFromTileForArmy(x_, y_, 0, u->team, 7, lbl_803EC898.w * lbl_803EC898.h);
    }
    d = CostAt(u, x_, y_);
    uy = u->y;
    ux = u->x;
    bd = 0xFFFF;
    d24 = -1;
    bx = -1;
    b22 = 0x7FFF;
    if (rng < 0) {
        rng = unitEffectiveMovement(u);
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
                if (((Map*)&lbl_803EC898)->costS[(s8)x + (s8)y * 0x40] >= 0 && ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) {
                    u8 t = ((Map*)&lbl_803EC898)->ter[0][(s8)x + (s8)y * 0x40];
                    if ((t == 0 || t == u->tid) && ((Map*)&lbl_803EC898)->cost2S[(s8)x + (s8)y * 0x40] >= 0) {
                        if (thr < aiThreatValueAtTile((s8)x, (s8)y)) {
                            if (bd > aiThreatValueAtTile((s8)x, (s8)y)) {
                                bd = aiThreatValueAtTile((s8)x, (s8)y);
                                ax = x;
                                ay = y;
                            }
                        } else {
                            int c = (s16)((Map*)&lbl_803EC898)->cost2[(s8)x + (s8)y * 0x40];
if ((s16)d < c) {
if ((s16)b22 > c) {
                                    b22 = c;
                                    cx = x;
                                    cy = y;
                                }
                            } else if (c < (s16)d || aiThreatValueAtTile((s8)x, (s8)y) < d24) {
                                d = (s16)((Map*)&lbl_803EC898)->cost2[(s8)x + (s8)y * 0x40];
                                d24 = aiThreatValueAtTile((s8)x, (s8)y);
                                by = y;
                                bx = x;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bx != -1) {
        aiStartMove(act, (s8)bx, (s8)by, 0, (s8)bx, (s8)by, -1, 0, 0);
    } else if (f9 && (s16)b22 != 0x7FFF) {
        aiStartMove(act, (s8)cx, (s8)cy, 0, (s8)cx, (s8)cy, -1, 0, 0);
    } else if (f9 && bd != 0xFFFF) {
        aiStartMove(act, (s8)ax, (s8)ay, 0, (s8)ax, (s8)ay, -1, 0, 0);
    }
}
