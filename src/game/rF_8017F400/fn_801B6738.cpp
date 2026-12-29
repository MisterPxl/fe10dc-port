#include "game/names.h"
/* modelListDraw: unit list: draw each visible row's 3D unit model (tilted, scaled, greyed by the sort column state). */
#include "game/rF_8017F400/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif
#pragma use_lmw_stmw off
extern "C" {
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
#if TARGET_PC
struct LEnt { FE10_P32(u8) u; FE10_P32(u8) h; u8 pad8[0x1c - 8]; };
#else
struct LEnt { u8* u; u8* h; u8 pad8[0x1c - 8]; };
#endif
#if TARGET_PC
typedef struct LView {
    u8 pad[0x38];
    FE10_P32(LEnt) ents;
    u8 pad3C[0x61 - 0x3C];
    u8 n;
    u8 pad62[0x6A - 0x62];
    s16 x6A;
    u8 x6C;
} LView;
#else
typedef struct LView {
    u8 pad[0x38];
    LEnt* ents;
    u8 pad3C[0x61 - 0x3C];
    u8 n;
    u8 pad62[0x6A - 0x62];
    s16 x6A;
    u8 x6C;
} LView;
#endif
extern void fn_80312654(Mtx34*, int, f32);
extern void fn_8031292C(Mtx34*, f32, f32, f32);
extern void fn_80312378(Mtx34*, Mtx34*, void*);
extern void fn_803128AC(Mtx34*, f32, f32, f32);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxSetAlphaScale(int);
extern void gfxClearStateCallback(void);
#if TARGET_PC
extern FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
extern void gfxSetStateCallback(void*, void*);
#endif
extern void gfxDrawBegin(int);
#if TARGET_PC
extern void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
extern void drawStateCallbackSet(void*, void*);
#endif
extern void gfxDrawEnd(void);
extern Vec3 unitModelCardOffset(u8*, f32);
extern void gActorSetRgb(void*, u8, u8, u8);
extern void gActorSetAlpha(void*, u8);
extern void gActorSetAltAlpha(void*, u8);
extern void gAnimClockAdvance(void*);
extern void gActorPoseUpdate(void*);
extern void unitModelHideListedParts(void*, void*);
extern void modelGlowRender(int);
extern void unitListSetScissorLeftBand(void);
extern void unitListSetScissorLeftNarrow(void);
extern void unitListSetScissorLeftFull(void);
extern void modelListClearOverlayDraw(void);
extern void modelListFillBlackDraw(void);
extern void gModelDrawAllLayers(void*);
static inline BOOL RowVis(LView* p, int k) {
    int a = p->x6A / 32;
    int b = a + 8;
    if (p->x6A % 32 != 0) b++;
    if (k >= a && k <= b) return TRUE;
    return FALSE;
}
void modelListDraw(LView* p) {
    Mtx34 t;
    Mtx34 rx;
    Mtx34 ry;
    Mtx34 rx2;
    Mtx34 s;
    int k;
    f32 sc;
    fn_80312654(&rx, 'X', 3.1415927f);
    fn_80312654(&ry, 'Y', 0.5235988f);
    fn_80312654(&rx2, 'X', 0.5235988f);
    fn_8031292C(&s, 2.5f, 2.5f, 2.5f);
    fn_80312378(&rx, &s, &s);
    fn_80312378(&ry, &s, &s);
    fn_80312378(&rx2, &s, &s);
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 201.0f, 1.0f);
    gfxStateLoadTexture(0, 0x410);
    gfxSetAlphaScale(0xFF);
    gfxSetStateCallback((void*)unitListSetScissorLeftFull, 0);
    gfxStateEnd();
    gfxDrawBegin(0xB);
    drawStateCallbackSet((void*)modelListClearOverlayDraw, 0);
    gfxDrawEnd();
    sc = 0.625f;
    for (k = p->n - 1; k >= 0; k--) {
        u8* u = p->ents[k].u;
        u8* h = p->ents[k].h;
        Vec3 v = unitModelCardOffset(u, sc);
        f32 x = 56.0f + v.x;
        f32 y = 20.0f + (v.y + (k * 32 + 0x68 - p->x6A));
        if (RowVis(p, k)) {
            gActorSetRgb(h, 0x80, 0x80, 0x80);
            switch (p->x6C) {
            case 1:
                if (*(u32*)(u + 0x10C) & 0x10) gActorSetRgb(h, 0x40, 0x40, 0x40);
                break;
            case 2:
                if (!(*(u32*)(u + 0x10C) & 0x400000)) gActorSetRgb(h, 0x40, 0x40, 0x40);
                break;
            }
            fn_803128AC(&t, x, y, 200.0f);
            fn_80312378(&t, &s, h + 0x10);
            gActorSetAlpha(h, 0xFF);
            gActorSetAltAlpha(h, 0xFF);
#if TARGET_PC
            fe10_calm_step(h);   /* units standing in the unit list */
#else
            gAnimClockAdvance(h);
#endif
            gActorPoseUpdate(h);
            unitModelHideListedParts(u, h);
            gfxStateBegin();
            transformSetTranslateScale(0.0f, 0.0f, 200.0f, 1.0f);
            gfxStateLoadTexture(0, 0x410);
            gfxSetAlphaScale(0xFF);
            if (p->x6A % 32 != 0) gfxSetStateCallback((void*)unitListSetScissorLeftBand, 0);
            gfxStateEnd();
            gfxDrawBegin(0xB);
            drawStateCallbackSet((void*)gModelDrawAllLayers, h);
            gfxDrawEnd();
            gfxDrawBegin(0xB);
            drawStateCallbackSet((void*)modelListFillBlackDraw, 0);
            gfxDrawEnd();
        }
    }
    gfxStateBegin();
    gfxSetStateCallback((void*)unitListSetScissorLeftNarrow, 0);
    gfxStateEnd();
    modelGlowRender(100);
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
}
