#include "game/names.h"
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
    FE10_P32(void) x8;
    FE10_P32(Effect) xc;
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
    FE10_P32(Effect) x8;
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
#if TARGET_PC
FE10_PROTO struct TileEntry * recordListFindByPair(void* layer, s8 x, s8 y);
#else
int recordListFindByPair(void* layer, s8 x, s8 y);
#endif
void mapPlaneFill(MapState* m, int a, int b);
void moveLimitViewStart(void);

Item* cellItemSlotInit(void)
{
    itemSlotInit(&lbl_803CA800, itemRecordById(mapObjFindAt(lbl_803CB770, lbl_803CA870.x11, lbl_803CA870.x12, 7)->x4));
    return &lbl_803CA800;
}

#if TARGET_PC
FE10_PROTO void unitInfoCardHpPreviewRowDraw(MapUnit* u, ptr32<const void>);
#else
void unitInfoCardHpPreviewRowDraw(MapUnit* u, void* v);
#endif

void previewHurtOrStatusSlot2CFrameDraw(Win* self, Ctx* c)
{
    int x, y, col;
    self->xc->x30->flags |= 0x10;
    if (c->x40 == 0) return;
    self->getPos(&x, &y, &col);
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f);
    gfxSetAlphaScale(col);
    gfxStateEnd();
    unitInfoCardHpPreviewRowDraw(armyUnitRecordFromIndex(c->x40), self->x8);
    self->xc->x30->flags &= ~0x10;
    effectSetPosition(self->xc, x + 0xa4, y + 0x8a, 0.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}

}
