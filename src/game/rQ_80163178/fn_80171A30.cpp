#include "game/names.h"
#include "game/rQ_80163178/common.h"
struct Ar { void* vt; };
extern "C" {
extern ListHdr lbl_803E7320[];
extern s16 lbl_8036B278[];
extern u8 lbl_80387308[];
extern u8 lbl_803877F0[];
extern u8 lbl_803CB770[];
void aiBuildMoveRangeAnyArmy(Unit*, int, int);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void pairListInit(ListHdr*);
void neighboursTilesOpenVisitWide(void*, int, int);
int mapPlaneByteSize(Map*, int);
void* heapAllocAlignedTail(int, int);
void mapPlaneCopyOut(Map*, int, void*);
#if TARGET_PC
FE10_PROTO struct Trap * mapObjFindAt(void*, int, int, int);
#else
int mapObjFindAt(void*, int, int, int);
#endif
void mapGridFlagOrWithNeighbours(Map*, int, int, int);
void mapPlaneCopyIn(Map*, int, void*);
void heapFreeAligned(void*);
}
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}
static inline s16 C2A(int x, int y) { return ((Map*)&lbl_803EC898)->cost2S[(s8)x + (s8)y * 0x40]; }
static inline s16 C2(Map* m, int x, int y) { return m->cost2S[(s8)x + (s8)y * 0x40]; }
static inline s8 B5(int x, int y) { return ((Map*)&lbl_803EC898)->b5S[(s8)x + (s8)y * 0x40]; }
static inline u8 T0(Map* m, int x, int y) { return m->ter[0][(s8)x + (s8)y * 0x40]; }
static inline int Cnt(Unit* u, s16 y, s16 x, Filt& g) {
    int n = 0;
    s16* d;
    g.u = u;
    g.vt = lbl_80387308;
    for (d = lbl_8036B278; *d != 0x7FFF; d += 2) {
        int py = y + d[1];
        int px = x + d[0];
        BOOL o = 0;
        if (px < ((Map*)&lbl_803EC898)->x0 || ((Map*)&lbl_803EC898)->x1 - 1 < px || py < ((Map*)&lbl_803EC898)->y0 || ((Map*)&lbl_803EC898)->y1 - 1 < py) {
            o = 1;
        }
        if (!o && T0((Map*)&lbl_803EC898, px, py) && ((Filter*)&g)->check(UnitGet(T0((Map*)&lbl_803EC898, px, py)))) {
            n++;
        }
    }
    return n;
}
extern "C" BOOL aiDoBreakMove(Unit* u, u32 fl, s16* ox, s16* oy) {
    Map* m;
    s16 best;
    int y;
    int yy;
    int xx;
    int x;
    s16 bx;
    s16 by;
    void* tmp;
    Filt g;
    Ar a;
    Ar a2;
    m = &lbl_803EC898;
    aiBuildMoveRangeAnyArmy(u, 7, lbl_803EC898.w * m->h);
    best = 0x7FFF;
    tmp = heapAllocAlignedTail(mapPlaneByteSize(m, 5), 0x40);
    mapPlaneCopyOut(m, 5, tmp);
    for (yy = m->y0; yy < m->y1; yy++) {
        for (xx = m->x0; xx < m->x1; xx++) {
            if (mapObjFindAt(lbl_803CB770, (s8)xx, (s8)yy, 4)) {
                mapGridFlagOrWithNeighbours(m, (s8)xx, (s8)yy, 0xF00);
            }
        }
    }
    for (y = ((Map*)&lbl_803EC898)->y0; y <= ((Map*)&lbl_803EC898)->y1 - 1; y++) {
        for (x = ((Map*)&lbl_803EC898)->x0; x <= ((Map*)&lbl_803EC898)->x1 - 1; x++) {
            if (C2A(x, y) >= 0 && B5(x, y) == 0 && !aiTileClosedToArmy2Unit(u, (s8)x, (s8)y) && (!(fl & 1) || T0(m, x, y) == 0)) {
                if ((fl & 2) && T0(m, x, y)) {
                    Unit* v = UnitGet(T0(m, x, y));
                    if (SameT(u, v, 1)) continue;
                }
                if ((fl & 4) && Cnt(u, y, x, g)) continue;
                a.vt = lbl_803877F0;
                pairListInit(lbl_803E7320);
                neighboursTilesOpenVisitWide(&a, (s8)x, (s8)y);
                if (lbl_803E7320->n && C2(m, x, y) < best) {
                    bx = x;
                    by = y;
                    best = C2(m, x, y);
                }
            }
        }
    }
    if (best != 0x7FFF) {
        a2.vt = lbl_803877F0;
        pairListInit(lbl_803E7320);
        neighboursTilesOpenVisitWide(&a2, (s8)bx, (s8)by);
        *ox = bx;
        *oy = by;
    } else {
        pairListInit(lbl_803E7320);
    }
    mapPlaneCopyIn(m, 5, tmp);
    heapFreeAligned(tmp);
    return best != 0x7FFF;
}
