#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* Range-action window drawing (heal preview etc.). The window object is a
 * C++ class with a member at +0 and its vtable at +4. */

struct Sprite {
    u8 pad[8];
    s16 x8;
    u8 pada[0x18 - 0xa];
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
struct MapUnit {
    u8 pad[0x114];
    s8 hp;
};
#if TARGET_PC
struct Ctx {
    u8 pad[0x40];
    FE10_P32(void) x40;
    u8 pad44[4];
    s8 x48;
    s8 x49;
};
#else
struct Ctx {
    u8 pad[0x40];
    void* x40;
    u8 pad44[4];
    s8 x48;
    s8 x49;
};
#endif

#if TARGET_PC
class Win {
public:
    u32 x0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void getPos(int* x, int* y, int* col) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, x, y, col); }
    int x8;
    FE10_P32(Effect) xc;
    FE10_P32(Effect) x10;
    FE10_P32(void) x14;
};
#else
class Win {
public:
    u32 x0;
    virtual void getPos(int* x, int* y, int* col);
    int x8;
    Effect* xc;
    Effect* x10;
    void* x14;
};
#endif

#if TARGET_PC
struct RangeState { FE10_P32(MapUnit) unit; u8 pad[0x130 - 4]; };
#else
struct RangeState { MapUnit* unit; u8 pad[0x130 - 4]; };
#endif

extern "C" {
extern RangeState lbl_803CA870;
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32 x, f32 y, f32 a, f32 b);
void gfxSetAlphaScale(u8 c);
MapUnit* armyUnitRecordFromIndex(void* p);
int unitSkillBiorhythmRate(MapUnit* a, MapUnit* b);
void unitInfoCardHitPanelDraw(MapUnit* u, u8 v);
s16 unitEffectiveMaxHp(MapUnit* u);
void unitInfoCardHpPreviewPlainDraw(MapUnit* u, int v);
void unitInfoCardHpPreviewPanelDraw(MapUnit* u, int v);
void effectSetPosition(Effect* e, f32 x, f32 y, f32 z);
void frameCornerDrawA(int a, int b, int c);

void previewDispatchHitRate(Win* self, Ctx* c)
{
    int x, y, col;
    MapUnit* u;
    u8 r;
    if (c->x40 == 0) return;
    self->getPos(&x, &y, &col);
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f);
    gfxSetAlphaScale(col);
    gfxStateEnd();
    u = lbl_803CA870.unit;
    r = unitSkillBiorhythmRate(u, armyUnitRecordFromIndex(c->x40));
    unitInfoCardHitPanelDraw(armyUnitRecordFromIndex(c->x40), r);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}

static inline const int& imin(const int& a, const int& b)
{
    return (a < b) ? a : b;
}

void previewCursorSlot2CBoxesRefresh(Win* self, Ctx* c)
{
    int x, y, col;
    int heal;
    MapUnit* u;
    self->xc->x30->flags |= 0x10;
    self->x10->x30->flags |= 0x10;
    if (c->x40 == 0) return;
    u = armyUnitRecordFromIndex(c->x40);
    {
        int hp = u->hp;
        int d = unitEffectiveMaxHp(u) - hp;
        heal = imin(self->x8, d);
        self->getPos(&x, &y, &col);
    }
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f);
    gfxSetAlphaScale(col);
    gfxStateEnd();
    unitInfoCardHpPreviewPlainDraw(u, heal);
    self->x10->x30->flags &= ~0x10;
    effectSetPosition(self->x10, x + 0xa4, y + 0x8a, 0.0f);
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0xc4, 119.0f, 1.0f);
    gfxStateEnd();
    frameCornerDrawA(0x76, 0, 1);
    gfxStateBegin();
    transformSetTranslateScale(x + 0x20, y + 0xdc, 120.0f, 1.0f);
    gfxSetAlphaScale(col);
    gfxStateEnd();
    unitInfoCardHpPreviewPanelDraw(lbl_803CA870.unit, -heal);
    self->xc->x30->flags &= ~0x10;
    effectSetPosition(self->xc, x + 0xa4, y + 0x136, 0.0f);
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}

struct GameState;
extern GameState lbl_803CAB38;
extern char lbl_80379EB4[0x17];
extern char lbl_804CA090[5];
void moveLimitViewStop(void);
void mapCursorSetTilePos(GameState* g, f32 x, f32 y);
void pathBuildLanguage(const char* a, const char* b, void* out);
int fileTableDataOfName(void* p);
void battleForecastFileRelease(void);
#if TARGET_PC
FE10_PROTO void gSceneDeferredCallAdd(void (*f)(void), p32arg);
#else
void gSceneDeferredCallAdd(void (*f)(void), int n);
#endif
void nodeDestroy(void* p);

void battleForecastWindowClose(Win* self, Ctx* c)
{
    u8 buf[0x60];
    moveLimitViewStop();
    mapCursorSetTilePos(&lbl_803CAB38, c->x48, c->x49);
    pathBuildLanguage(lbl_80379EB4, lbl_804CA090, buf);
    if (fileTableDataOfName(buf)) gSceneDeferredCallAdd(battleForecastFileRelease, 0);
#if TARGET_PC
    nodeDestroy(fe10_p32((u32)self->x8));
#else
    nodeDestroy((void*)self->x8);
#endif
    nodeDestroy(self->xc);
    nodeDestroy(self->x10);
    nodeDestroy(self->x14);
}
}
