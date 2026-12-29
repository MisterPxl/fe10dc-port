#include "game/names.h"
#include "game/rB_8002E1C4/battle.h"

struct MapS {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
};
struct Roll {
    u8 pad[0xa2];
    u8 xa2, xa3, xa4;
};
#if TARGET_PC
struct Terr { u8 pad[8]; FE10_BP32(u8) x8; };   /* TerrainData record: big-endian file data */
#else
struct Terr { u8 pad[8]; u8* x8; };
#endif
struct GS2 { u8 pad[0x10]; u8 x10; u8 pad11[0xc0 - 0x11]; s16 xc0[4]; int xc8[4]; };
extern MapS lbl_803EC898;
#define M ((MapS*)&lbl_803EC898)
extern Roll lbl_803C8DA0;
extern u8 lbl_803CAB38[];
extern const char lbl_80361338[];
extern u8 lbl_804CB834;
extern void* lbl_804CA500;
extern void* lbl_804CA698;
extern "C" {
char* strcpy(char* d, const char* s);
int sceneryIsLoaded(void);
void* sceneryRootGet(void);
u8 sceneryLampsLitPercent(void* p);
int mapPlaneByteSize(MapS* m, int n);
void* heapAllocFileCacheMode(int n, const char* s, int k);
void gameHeapFree(void* p);
void mapPlaneCopyOut(MapS* m, int n, void* p);
void mapPlaneCopyIn(MapS* m, int n, void* p);
void mapPlaneFill(MapS* m, int a, int b);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
int itemMaxRangeWithSkill(void* d, BU* u);
int itemMinRangeBase(void* d, BU* u);
void mapRangeFillFrom(MapS* m, s8 x, s8 y, u8 a, u8 b);
u8* mapPathDownhillWalkBoundedFrom(MapS* m, s8 x, s8 y);
Terr* mapCellTerrainRecord(MapS* m, s8 x, s8 y);
int skillTableHasName(void* list, void* key);
const char* battleSceneBackgroundName(void* p);
s8 battleSceneWeather(void* p);
#if TARGET_PC
FE10_PROTO const char* battleTerrainFindByName(p32arg, char* s);
#else
const char* battleTerrainFindByName(u32 k, char* s);
#endif
u32 soundBattleBgmLookup(BU* a, BU* d);
void eventPushValue(void* log, int code, int v);
void blowCountDecide(Battle* b, BU* a, BU* d, int k, int n);

static inline u8 rmax(Slot* w, BU* a) {
    if (w->data) return itemMaxRangeWithSkill(w->data, a);
    return 0;
}
static inline u8 rmin(Slot* w, BU* a) {
    if (w->data) return itemMinRangeBase(w->data, a);
    return 0;
}

#pragma use_lmw_stmw on
void battleSceneRecordFill(Battle* b) {
    strcpy(b->s1604, (char*)lbl_803CAB38 + 0x914);
    b->f15fc = lbl_804CB834;
    if (sceneryIsLoaded()) b->f15fd = sceneryLampsLitPercent(sceneryRootGet());
    else b->f15fd = 0;
    if (b->f15ec & 1) b->f15f8 = *(u32*)((u8*)&b->a + 0x460);
    else b->f15f8 = *(u32*)((u8*)&b->b + 0x460);
    {
    u32 f = b->f15ec;
    b->f15ec = f & ~0x4000000;
    if (!(f & 1) && b->f15e8 > 1) {
        int x = b->a.u.x102;
        int y = b->a.u.y103;
        int tx = b->b.u.x102;
        int ty = b->b.u.y103;
        void* buf = heapAllocFileCacheMode(-mapPlaneByteSize(M, 9), lbl_80361338, 0);
        Slot* w;
        mapPlaneCopyOut(M, 9, buf);
        w = battleUnitUsableWeaponSlotOrDefault(&b->a);
        mapPlaneFill(M, 9, 0);
        {
        u8 mx = rmax(w, &b->a);
        mapRangeFillFrom(M, x, y, rmin(w, &b->a), mx);
        }
        if (lbl_803EC898.xd18e[tx + ty * 64]) {
            u8* r = mapPathDownhillWalkBoundedFrom(M, tx, ty);
            while (*r != 0x40) {
                switch (*r) {
                case 1: x--; break;
                case 2: x++; break;
                case 4: y++; break;
                case 8: y--; break;
                }
                {
                Terr* t = mapCellTerrainRecord(M, x, y);
                if (t->x8[7] & 0x20) {
                    b->f15f8 = (u32)t;
                    b->f15ec |= 0x4000000;
                    break;
                }
                }
                r++;
            }
        }
        mapPlaneCopyIn(M, 9, buf);
        gameHeapFree(buf);
    }
    }
    {
    u32 f = b->f15ec;
    b->f15ec = f & ~0x2000000;
    if (!(f & 1) && skillTableHasName(b->a.u.x12c, lbl_804CA500) && skillTableHasName(b->b.u.x12c, lbl_804CA500)) {
        b->f15ec |= 0x2000000;
    }
    }
    b->s1624[0] = 0;
    if (b->f15ec & 0x4000) {
        if (battleSceneBackgroundName(&lbl_803C8DA0)) strcpy(b->s1624, battleSceneBackgroundName(&lbl_803C8DA0));
        if (battleSceneWeather(&lbl_803C8DA0) >= 0) b->f15fc = battleSceneWeather(&lbl_803C8DA0);
    }
    if (b->s1624[0] == 0 && b->f15f8) {
        const char* s = battleTerrainFindByName(b->f15f8, b->s1604);
        if (s) strcpy(b->s1624, s);
    }
    b->f1600 = soundBattleBgmLookup(&b->a, &b->b);
    if ((b->f15ec & 0x4000) && lbl_803C8DA0.xa4) b->f1600 = 0;
}
#pragma use_lmw_stmw reset
}
