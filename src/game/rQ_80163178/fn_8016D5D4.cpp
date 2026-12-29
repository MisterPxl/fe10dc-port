#include "game/names.h"
#include "game/rQ_80163178/common.h"
struct Ar { void* vt; bool k; };
extern "C" {
extern ListHdr lbl_803E7320[];
extern s16 lbl_8036B278[];
extern u8 lbl_80387308[];
extern u8 lbl_803877E0[];
void aiBuildMoveRangeAnyArmy(Unit*, int, int);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void pairListInit(ListHdr*);
void neighboursTilesVisitAll(void*, int, int);
}
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}
static inline s16 C2A(Map* m, int x, int y) { return ((Map*)&lbl_803EC898)->cost2S[(s8)x + (s8)y * 0x40]; }
static inline s16 C2(Map* m, int x, int y) { return m->cost2S[(s8)x + (s8)y * 0x40]; }
static inline s8 B5(Map* m, int x, int y) { return ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40]; }
static inline u8 T0(Map* m, int x, int y) { return m->ter[0][(s8)x + (s8)y * 0x40]; }
static inline int Cnt(Map* m, Unit* u, s16 y, s16 x, Filt& g) {
    int n = 0;
    s16* d;
    g.u = u;
    g.vt = lbl_80387308;
    for (d = lbl_8036B278; *d != 0x7FFF; d += 2) {
        int py = y + d[1];
        int px = x + d[0];
        BOOL o = 0;
        if (px < m->x0 || m->x1 - 1 < px || py < m->y0 || m->y1 - 1 < py) {
            o = 1;
        }
        if (!o && T0(m, px, py) && ((Filter*)&g)->check(UnitGet(T0(m, px, py)))) {
            n++;
        }
    }

    return n;
}
extern "C" BOOL aiFindNearestTorchTile(Unit* u, u32 fl, u32 k, s16* ox, s16* oy) {
    Map* m;
    s16 best;
    s16 bx;
    s16 by;
    int y;
    int x;
    Filt g;
    Ar a;
    Ar a2;
    m = &lbl_803EC898;
    aiBuildMoveRangeAnyArmy(u, 7, lbl_803EC898.w * m->h);
    best = 0x7FFF;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (C2A(m, x, y) >= 0 && B5(m, x, y) == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y) && (!(fl & 1) || T0(m, x, y) == 0)) {
                if ((fl & 2) && T0(m, x, y)) {
                    Unit* v = UnitGet(T0(m, x, y));
                    if (SameT(u, v, 1)) continue;
                }
                if ((fl & 4) && Cnt(m, u, y, x, g)) continue;
                {
                    a.vt = lbl_803877E0;
                    pairListInit(lbl_803E7320);
                    a.k = k != 0;
                    neighboursTilesVisitAll(&a, (s8)x, (s8)y);
                    if (lbl_803E7320->n && C2(m, x, y) < best) {
                        bx = x;
                        by = y;
                        best = C2(m, x, y);
                        
                    }
                }
            }
        }
    }
    if (best != 0x7FFF) {
        a2.vt = lbl_803877E0;
        pairListInit(lbl_803E7320);
        a2.k = k != 0;
        neighboursTilesVisitAll(&a2, (s8)bx, (s8)by);
        *ox = bx;
        *oy = by;
        return 1;
    }
    pairListInit(lbl_803E7320);
    return 0;
}
