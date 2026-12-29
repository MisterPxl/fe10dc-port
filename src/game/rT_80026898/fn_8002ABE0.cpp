#include "game/names.h"
/* Height advantage of both combatants (names guessed). */
#include "game/rB_8002E1C4/battle.h"

struct MapS {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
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
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
ItemD* itemSlotAttrsPtr(Slot* it);
int itemMaxRangeWithSkill(void* d, BU* u);
int itemMinRangeBase(void* d, BU* u);
void mapRangeFillFrom(MapS* m, s8 x, s8 y, u8 a, u8 b);
f32 mapGridCellHeightChecked(MapS* m, s8 x, s8 y);
int mapPathExceedsHeightStep(BU* a, BU* d);

static inline u8 kA(Slot* s, BU* u) {
    if (s->data) return itemMaxRangeWithSkill(s->data, u);
    return 0;
}
static inline u8 kB(Slot* s, BU* u) {
    if (s->data) return itemMinRangeBase(s->data, u);
    return 0;
}

static inline s8 gx(BU* u) { return u->u.x102; }
static inline s8 gy(BU* u) { return u->u.y103; }
static inline f32 hdiff(s8 ax, s8 ay, s8 dx, s8 dy) {
    return -(mapGridCellHeightChecked(M, ax, ay) - mapGridCellHeightChecked(M, dx, dy));
}

void battleHeightAdvantageCompute(Battle* b, BU* a, BU* d) {
    int hit;
    void* m1;
    void* m2;
    Slot* s;
    Slot* s2;
    u8 k1;
    u8 k2;
    u8 k3;
    u8 k4;
    hit = 0;
    m1 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 7), lbl_80361338, 0);
    m2 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 9), lbl_80361338, 0);
    mapPlaneCopyOut(M, 9, m2);
    s = battleUnitUsableWeaponSlotOrDefault(a);
    if (s->data && b->f15e8 > 1 && !(itemSlotAttrsPtr(s)->flags & 0x5000)) {
        scoreTablePtrSet(M, m1);
        mapPlaneFill(M, 9, 0);
        k1 = kA(s, a);
        k2 = kB(s, a);
        mapRangeFillFrom(M, a->u.x102, a->u.y103, k2, k1);
        if (lbl_803EC898.xd18e[d->u.x102 + d->u.y103 * 64] && mapPathExceedsHeightStep(a, d)) {
            f32 v = hdiff(gx(a), gy(a), gx(d), gy(d));
            if (0.5 <= v) {
                a->s47e = 1;
            } else if (-0.5 >= v) {
                a->s47e = -1;
            } else {
                a->s47e = 0;
            }
            hit = 1;
        }
    }
    s2 = battleUnitUsableWeaponSlotOrDefault(d);
    if (s2->data && b->f15e8 > 1 && !(itemSlotAttrsPtr(s2)->flags & 0x5000)) {
        scoreTablePtrSet(M, m1);
        mapPlaneFill(M, 9, 0);
        k3 = kA(s2, d);
        k4 = kB(s2, d);
        mapRangeFillFrom(M, d->u.x102, d->u.y103, k4, k3);
        if (lbl_803EC898.xd18e[a->u.x102 + a->u.y103 * 64] && mapPathExceedsHeightStep(d, a)) {
            f32 v = hdiff(gx(d), gy(d), gx(a), gy(a));
            if (0.5 <= v) {
                d->s47e = 1;
            } else if (-0.5 >= v) {
                d->s47e = -1;
            } else {
                d->s47e = 0;
            }
            hit = 1;
        }
    }
    if (hit) b->f15ec |= 0x1000000;
    mapPlaneSelect(M, 7);
    mapPlaneCopyIn(M, 9, m2);
    gameHeapFree(m2);
    gameHeapFree(m1);
}
}
