#include "game/names.h"
/* NEAR MISS: battleHeightAdvantageCompute (24 words: `lhz -0x2e72` form needs lbl.member, which flips the lis colouring; ((MapS*)&lbl)-> gets colouring but lhzx) and battleGuardAllyFind (24 words: only u r29 and nx/o r28 swapped). mapPathExceedsHeightStep and battleGuardAllyReplay from this file are matched in fn_8002AAEC.cpp. */
#define lbl_803C8E80 lbl_unused
#include "game/rB_8002E1C4/battle.h"
#undef lbl_803C8E80

struct Rec7 { u8 a, b, c, d, e; s8 f; u8 g; };
struct MapS {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
};
struct Roll { u8 pad[0xa3]; u8 xa3; };
extern MapS lbl_803EC898;
#define M ((MapS*)&lbl_803EC898)
extern Roll lbl_803C8DA0;
extern const char lbl_80361338[];
extern u8* lbl_804CB810;
extern void* lbl_804CA590;
extern void* lbl_804CA6DC;
extern const f32 lbl_804CCCC8;
extern const f64 lbl_804CCCD8;
extern const f64 lbl_804CCCE0;
extern "C" {
u8* mapPathDownhillWalkBoundedFrom(MapS* m, s8 x, s8 y);
f32 mapTileEdgeSlope(MapS* m, s8 x, s8 y, u8 c);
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
int mapSquareInBounds(MapS* m, s8 x, s8 y);
int skillTableHasName(void* list, void* key);
Unit* unitFindGroupLeader(Unit* u);
Unit* unitFindSupportTargetUnit(Unit* u);
f32 unitBiorhythmValue(Unit* u);
Rec7 unitBiorhythmBonus(Unit* u, f32 bio);
int unitSupportIndexOfUnit(Unit* a, Unit* b);
u8 unitSupportRankAt(Unit* a, s8 k);
int randPercentCheck(int n);
int eventHasType(void* log, int k);
void unitSetTilePosition(Unit* u, s8 x, s8 y);
void battleInitFromBlocks(Battle* b, const Spec& a, const Spec& d);
void battleUnitCopy(BU* p, Unit* u);
void battleSequenceRunCommand(Battle* b, int a, int k);
extern Battle lbl_803C8E80;
#define BT (&lbl_803C8E80)

int mapPathExceedsHeightStep(BU* a, BU* d) {
    u8* r = mapPathDownhillWalkBoundedFrom(M, d->u.x102, d->u.y103);
    s8 x = a->u.x102;
    s8 y = a->u.y103;
    u8 c = *r;
    f32 k = lbl_804CCCC8;
    while (!(c & 0x40)) {
        if (k <= (f32)__fabs(mapTileEdgeSlope(M, x, y, c))) return 1;
        if (c & 1) x--;
        else if (c & 2) x++;
        else if (c & 4) y++;
        else if (c & 8) y--;
        c = *++r;
    }
    return 0;
}

static inline u8 rmax(Slot* w, BU* a) {
    if (w->data) return itemMaxRangeWithSkill(w->data, a);
    return 0;
}
static inline u8 rmin(Slot* w, BU* a) {
    if (w->data) return itemMinRangeBase(w->data, a);
    return 0;
}
struct WS { u16 v; };
static inline u16 mapP(u16* p) { return *p; }
static inline u16 mapR(const u16& p) { return p; }
static inline u16 mapS(MapS* m, s8 x, s8 y) { u16* p = &m->xd18e[x + y * 64]; return *p; }
static inline u16 mapT(s8 x, s8 y) { u16* p = &((MapS*)&lbl_803EC898)->xd18e[x + y * 64]; return *p; }
static inline void check(Battle* b, BU* a, BU* d, void* buf1, int& r) {
    Slot* w = battleUnitUsableWeaponSlotOrDefault(a);
    if (w->data && b->f15e8 > 1 && !(itemSlotAttrsPtr(w)->flags & 0x5000)) {
        scoreTablePtrSet(M, buf1);
        mapPlaneFill(M, 9, 0);
        {
        u8 mx = rmax(w, a);
        mapRangeFillFrom(M, a->u.x102, a->u.y103, rmin(w, a), mx);
        }
        if (M->xd18e[d->u.x102 + d->u.y103 * 64] && mapPathExceedsHeightStep(a, d)) {
            s8 x, y;
            f32 f;
            y = a->u.y103;
            x = a->u.x102;
            f = mapGridCellHeightChecked(M, d->u.x102, d->u.y103);
            f32 v = -(mapGridCellHeightChecked(M, x, y) - f);
            if (lbl_804CCCD8 <= v) a->s47e = 1;
            else if (lbl_804CCCE0 >= v) a->s47e = -1;
            else a->s47e = 0;
            r = 1;
        }
    }
}

void battleHeightAdvantageCompute(Battle* b, BU* a, BU* d) {
    int r = 0;
    void* buf1 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 7), lbl_80361338, 0);
    void* buf2 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 9), lbl_80361338, 0);
    mapPlaneCopyOut(M, 9, buf2);
    check(b, a, d, buf1, r);
    check(b, d, a, buf1, r);
    if (r) b->f15ec |= 0x1000000;
    mapPlaneSelect(M, 7);
    mapPlaneCopyIn(M, 9, buf2);
    gameHeapFree(buf2);
    gameHeapFree(buf1);
}

static inline int dirOf(int i) {
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    }
    return 0x40;
}
static inline int dxOf(int d) {
    switch (d) {
    case 1: return -1;
    case 2: return 1;
    }
    return 0;
}
static inline int dyOf(int d) {
    switch (d) {
    case 4: return 1;
    case 8: return -1;
    }
    return 0;
}
static inline Unit* byId(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}
static inline int rollP(int n) {
    if (lbl_803C8E80.f15ec & 0x4000) {
        if (lbl_803C8DA0.xa3) return 1;
        return 0;
    }
    return randPercentCheck(n);
}

#pragma use_lmw_stmw on
Unit* battleGuardAllyFind(Battle* b) {
    Unit* u;
    int nx;
    Unit* o;
    int ux;
    int uy;
    int i;
    u = b->b.u.u3f0;
    if (u == 0) return 0;
    {
    ux = u->x102;
    uy = u->y103;
    for (i = 0; i < 4; i++) {
        int d = dirOf(i);
        nx = ux + dxOf(d);
        int ny = uy + dyOf(d);
        if (mapSquareInBounds(M, nx, ny)) {
            u8 id = M->grid[(s8)nx + (s8)ny * 64];
            if (id) {
                o = byId(id);
                if (o->f4[8] == u->f4[8]) {
                    if (skillTableHasName(o->x12c, lbl_804CA590) && u == unitFindGroupLeader(o)) return o;
                    if (unitFindSupportTargetUnit(u) == o && skillTableHasName(o->x12c, lbl_804CA6DC)) {
                        f32 bioA = unitBiorhythmValue(o);
                        {
                        Rec7 r = unitBiorhythmBonus(o, bioA);
                        int p = r.f;
                        switch (unitSupportRankAt(u, unitSupportIndexOfUnit(u, o))) {
                        case 1: p += 15; break;
                        case 2: p += 20; break;
                        case 3: p += 25; break;
                        }
                        if (p < 0) p = 0;
/*ROLL*/
                        if (rollP(p)) return o;
                        }
                    }
                }
            }
        }
    }
    }
    return 0;
}

int battleGuardAllyReplay(Battle* b, int k) {
    if (eventHasType(b->log, 0x16)) {
    Unit* a = b->a.u.u3f0;
    Unit* t = b->b.u.u3f0;
    Unit* c = battleGuardAllyFind(b);
    if (c) {
    int tx, ty, cx, cy;
    cx = c->x102;
    cy = c->y103;
    tx = t->x102;
    ty = t->y103;
    unitSetTilePosition(t, cx, cy);
    unitSetTilePosition(c, tx, ty);
    {
        Spec sd = {c, c->x102, c->y103, -1, 0, 0, 1};
        Spec sa = {a, a->x102, a->y103, -1, 0, 0, 1};
        battleInitFromBlocks(BT, sa, sd);
    }
    BT->b.x481 = 1;
    battleUnitCopy(&BT->c, t);
    BT->f15ec |= 0x40000;
    battleSequenceRunCommand(BT, k, 0);
    unitSetTilePosition(t, tx, ty);
    unitSetTilePosition(c, cx, cy);
    return 1;
    }
    }
    return 0;
}
#pragma use_lmw_stmw reset
}
