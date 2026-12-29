#include "game/names.h"
/* NEAR MISS: 13 of 91 words. Only cy (want r27) and the map base (want r29)
 * are swapped. Tried without success: int parameters plus s8 locals in setTile, a MapState* local
 * (it fixes the base but moves others: 14 words), reusing cx/cy for the second tile, k/k2 locals,
 * and hill-climbing all the declarations. The clones 80040BE0, 80040F44, 800412A8 and 80041598 are
 * byte-identical apart from their addresses. */
#include "game/rB_8002E1C4/types.h"

/* Range-action windows (item use / stand-on-tile actions). The window
 * object is a C++ class with a member at +0 and its vtable at +4. */

struct Sprite {
    u8 pad[0x18];
    u32 flags;
};
#if TARGET_PC
struct Effect {
    u8 pad[0x30];
    FE10_P32(Sprite) x30;
};
#else
struct Effect {
    u8 pad[0x30];
    Sprite* x30;
};
#endif
struct MapUnit;
#if TARGET_PC
struct Ctx {
    u8 pad[0x3e];
    s8 x3e;
    s8 x3f;
    FE10_P32(void) x40;
};
#else
struct Ctx {
    u8 pad[0x3e];
    s8 x3e;
    s8 x3f;
    void* x40;
};
#endif
#if TARGET_PC
struct RangeState {
    FE10_P32(MapUnit) unit;
    u8 pad4[0x11 - 4];
    s8 x11;
    s8 x12;
    u8 pad[0x130 - 0x13];
};
#else
struct RangeState {
    MapUnit* unit;
    u8 pad4[0x11 - 4];
    s8 x11;
    s8 x12;
    u8 pad[0x130 - 0x13];
};
#endif
struct MapThing { s8 x; s8 y; u8 b2; u8 b3; u8 x4; };
struct Pos { s8 x; s8 y; };
struct MapState {
    u8 pad[0x710e];
    s16 x710e[64 * 64];
    u8 pad910e[0xd18e - 0x910e];
    s16 xd18e[64 * 64];
};

#if TARGET_PC
class Win {
public:
    u32 x0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void getPos(int* x, int* y, int* col) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, x, y, col); }
    void* x8;
    Effect* xc;
};
#else
class Win {
public:
    u32 x0;
    virtual void getPos(int* x, int* y, int* col);
    void* x8;
    Effect* xc;
};
#endif

#if TARGET_PC
class Win8 {
public:
    u32 x0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void getPos(int* x, int* y, int* col) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, x, y, col); }
    Effect* x8;
};
#else
class Win8 {
public:
    u32 x0;
    virtual void getPos(int* x, int* y, int* col);
    Effect* x8;
};
#endif

extern "C" {
extern RangeState lbl_803CA870;
extern u8 lbl_803CB770[];
extern Item lbl_803CA800;
extern MapState lbl_803EC898;
extern int lbl_803E7320[];
MapThing* mapObjFindAt(void* p, s8 x, s8 y, int n);
ItemData* itemRecordById(u8 id);
void itemSlotInit(Item* it, ItemData* d);
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32 x, f32 y, f32 a, f32 b);
void gfxSetAlphaScale(u8 c);
MapUnit* armyUnitRecordFromIndex(void* p);
void effectSetPosition(Effect* e, f32 x, f32 y, f32 z);
Pos* recordListAt(void* layer, int i);
int recordListFindByPair(void* layer, s8 x, s8 y);
void mapPlaneFill(MapState* m, int a, int b);
void moveLimitViewStart(void);

static inline void setTile(s8 x, s8 y)
{
    int i = x + (y << 6);
    lbl_803EC898.x710e[i] = -1;
    lbl_803EC898.xd18e[i] = 1;
}


#pragma use_lmw_stmw on
void previewHurtOrStatusSlot1CMarkTargets(Win* self, Ctx* c)
{
    int i;
    for (i = 0; i < lbl_803E7320[0]; i++) {
        Pos* p = recordListAt(lbl_803E7320, i);
        lbl_803EC898.x710e[p->x + (p->y << 6)] = 1;
        lbl_803EC898.xd18e[p->x + (p->y << 6)] = 0;
    }
    {
        s8 cy = c->x3f;
        s8 cx = c->x3e;
        s8 ux = lbl_803CA870.x11;
        s8 uy = lbl_803CA870.x12;
        if (recordListFindByPair(lbl_803E7320, cx, cy) == 0) return;
        setTile(cx, cy);
        {
        s8 nx = ux * 2 - cx;
        s8 ny = uy * 2 - cy;
        if (recordListFindByPair(lbl_803E7320, nx, ny) == 0) return;
        setTile(nx, ny);
        }
    }
}
#pragma use_lmw_stmw reset
}
