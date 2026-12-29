#include "game/names.h"
/* battleBowRangeModCompute (r16): 6 of 188 words differ, only the map index x + y*64 at both sites: the original computes y<<6 into a new register before extsb x. Index spellings, locals, inline accessors and 2-D arrays did not fix it. */
/* Terrain bonus of both combatants (names guessed). */
#include "game/rB_8002E1C4/battle.h"

struct MapS {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
    u8 pad1518e[0x15190 - (0xd18e + 0x2000)];
#if TARGET_PC
    FE10_P32(s16) x15190;   /* 0x15190: 32-bit slot */
#else
    s16* x15190;
#endif
    u16 atI(int x, int y) { return xd18e[x + y * 64]; }
    u16 atS(s8 x, s8 y) { return xd18e[x + y * 64]; }
    u16 atY(int y, int x) { return xd18e[x + y * 64]; }
    u16 atZ(s8 y, s8 x) { return xd18e[x + (y << 6)]; }
    u16 atW(s8 x, s8 y) { return xd18e[(y << 6) + x]; }
};
extern MapS lbl_803EC898;
#define M (&lbl_803EC898)
extern const char lbl_80361338[];
extern "C" {
int mapPlaneByteSize(MapS* m, int n);
void* heapAllocFileCacheMode(int n, const char* s, int k);
void gameHeapFree(void* p);
void mapPlaneCopyOut(MapS* m, int n, void* p);
void mapPlaneCopyIn(MapS* m, int n, void* p);
void scoreTablePtrSet(MapS* m, void* p);
void mapPlaneFill(MapS* m, int a, int b);
void mapPlaneSelect(MapS* m, int n);
Slot* battleUnitSecondSlotPtr(BU* p);
ItemD* itemSlotAttrsPtr(Slot* it);
int itemMaxRangeWithSkill(void* d, BU* u);
int itemMinRangeBase(void* d, BU* u);
void mapRangeFillFrom(MapS* m, s8 x, s8 y, u8 a, u8 b);
int fn_8028DB44(int v);

static inline u8 kA(Slot* s, BU* u) {
    if (s->data) return itemMaxRangeWithSkill(s->data, u);
    return 0;
}
static inline u8 kB(Slot* s, BU* u) {
    if (s->data) return itemMinRangeBase(s->data, u);
    return 0;
}
static inline u16 mvS(s8 x, s8 y) { return lbl_803EC898.xd18e[x + y * 64]; }
static inline u16 mv2(BU* d) { return ((u16(*)[64])lbl_803EC898.xd18e)[d->u.y103][d->u.x102]; }
static inline u16 mvI(int x, int y) { return lbl_803EC898.xd18e[x + y * 64]; }
static inline u16 mvY(s8 y, s8 x) { return lbl_803EC898.xd18e[x + y * 64]; }
static inline u16 mvC(const s8& x, const s8& y) { return lbl_803EC898.xd18e[x + y * 64]; }
static inline u8 wtype(Slot* s) {
    return s->data ? ((ItemD*)s->data)->x12 : 0x13;
}

static inline void terr(BU* a, BU* d, void* m1) {
    Slot* s = battleUnitSecondSlotPtr(a);
    if (s->data && wtype(s) == 3 && !(itemSlotAttrsPtr(s)->flags & 0x4000)) {
        u8 k1, k2;
        scoreTablePtrSet(M, m1);
        mapPlaneFill(M, 9, 0);
        k1 = kA(s, a);
        k2 = kB(s, a);
        mapRangeFillFrom(M, a->u.x102, a->u.y103, k2, k1);
        if (lbl_803EC898.xd18e[d->u.x102 + d->u.y103 * 64]) {
            a->x478 += fn_8028DB44(lbl_803EC898.x15190[d->u.x102 + d->u.y103 * 64] - 2) * -30;
        }
    }
}

#pragma use_lmw_stmw on
void battleBowRangeModCompute(Battle* b, BU* a, BU* d) {
    void* m1;
    void* m2;
    d->x478 = 0;
    a->x478 = 0;
    m1 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 7), lbl_80361338, 0);
    m2 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 9), lbl_80361338, 0);
    mapPlaneCopyOut(M, 9, m2);
    terr(a, d, m1);
    terr(d, a, m1);
    mapPlaneSelect(M, 7);
    mapPlaneCopyIn(M, 9, m2);
    gameHeapFree(m2);
    gameHeapFree(m1);
}
#pragma use_lmw_stmw reset
}
