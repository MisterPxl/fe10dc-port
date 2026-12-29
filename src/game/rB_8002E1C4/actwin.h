#include "game/names.h"
#ifndef RB_ACTWIN_H
#define RB_ACTWIN_H
#include "game/rB_8002E1C4/types.h"

/* Range-action windows (0x800409E8..0x80041AA0). The window object is a
 * C++ class with a member at +0 and its vtable at +4; vtable slot +8 gets
 * the window position and colour. */

struct Sprite {
    u8 pad[0x18];
    u32 flags;
};
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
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
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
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
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct RangeState {
    FE10_P32(MapUnit) unit;
    u8 pad4[0x130 - 4];
};
#else
struct RangeState {
    MapUnit* unit;
    u8 pad4[0x130 - 4];
};
#endif
struct Pos { s8 x; s8 y; };
struct MapState {
    u8 pad[0x710e];
    s16 x710e[64 * 64];
};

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
extern MapState lbl_803EC898;
extern int lbl_803E7320[];
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32 x, f32 y, f32 a, f32 b);
void gfxSetAlphaScale(u8 c);
MapUnit* armyUnitRecordFromIndex(void* p);
void effectSetPosition(Effect* e, f32 x, f32 y, f32 z);
Pos* recordListAt(void* layer, int i);
void mapPlaneFill(MapState* m, int a, int b);
void moveLimitViewStart(void);
}

/* reset the move layer and mark every highlighted tile */
#define TILE_FN(name) \
    void name(void) \
    { \
        int i; \
        mapPlaneFill(&lbl_803EC898, 6, -1); \
        mapPlaneFill(&lbl_803EC898, 9, 0); \
        for (i = 0; i < lbl_803E7320[0]; i++) { \
            Pos* p = recordListAt(lbl_803E7320, i); \
            lbl_803EC898.x710e[p->x + (p->y << 6)] = 1; \
        } \
        moveLimitViewStart(); \
    }

/* draw the window body and an arrow effect at +8 */
#define DRAW8_FN(name, body) \
    void name(Win8* self, Ctx* c) \
    { \
        int x, y, col; \
        self->x8->x30->flags |= 0x10; \
        if (c->x40 == 0) return; \
        self->getPos(&x, &y, &col); \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f); \
        gfxSetAlphaScale(col); \
        gfxStateEnd(); \
        body(armyUnitRecordFromIndex(c->x40)); \
        self->x8->x30->flags &= ~0x10; \
        effectSetPosition(self->x8, x + 0xa4, y + 0x8a, 0.0f); \
        gfxStateBegin(); \
        gfxSetAlphaScale(0xff); \
        gfxStateEnd(); \
    }

/* draw the window body only */
#define DRAW_FN(name, body) \
    void name(Win8* self, Ctx* c) \
    { \
        int x, y, col; \
        if (c->x40 == 0) return; \
        self->getPos(&x, &y, &col); \
        gfxStateBegin(); \
        transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f); \
        gfxSetAlphaScale(col); \
        gfxStateEnd(); \
        body(armyUnitRecordFromIndex(c->x40)); \
        gfxStateBegin(); \
        gfxSetAlphaScale(0xff); \
        gfxStateEnd(); \
    }

#endif
