#include "game/names.h"
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
s8 unitEffectiveMovement(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
u16 aiThreatValueAtTile(int, int);
int aiTileScoreWithSurroundings(Unit*, int, int);
}
extern "C" u32 aiFindItemUseTile(Unit* u, u32 thr, s16* ox, s16* oy) {
    Map* m;
    int bs;
    int ds;
    s16 cx;
    s16 cy;
    s16 bx;
    s16 by;
    int ux;
    int rng;
    int x1;
    int y;
    int x;
    int s;
    int uy;
    int x0;
    int y1;
    bs = 0x80000000;
    ds = 0x80000000;
    m = &lbl_803EC898;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        mapPlaneFill(m, 6, -1);
        mapPlaneSelect(m, 6);
        m->cur[u->x + u->y * 0x40] = 0;
    } else {
        aiBuildMoveRangeOwnArmy(u, 6, -1);
    }
    uy = u->y;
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
                        s = aiTileScoreWithSurroundings(u, x, y);
                        if (aiThreatValueAtTile((s8)x, (s8)y) < thr) {
                            if (s > bs) {
                                bs = s;
                                bx = x;
                                by = y;
                            }
                        } else if (s > ds) {
                            cx = x;
                            ds = s;
                            cy = y;
                        }
                    }
                }
            }
        }
    }
    {
        u32 r = 0;
        if (bs != 0x80000000) {
            *ox = bx;
            *oy = by;
            r = 1;
        } else if (ds != 0x80000000) {
            *ox = cx;
            *oy = cy;
            r = 1;
        }
        return r;
    }
}
