#include "game/names.h"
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

#pragma use_lmw_stmw on
Unit* battleGuardAllyFind(Battle* b);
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
