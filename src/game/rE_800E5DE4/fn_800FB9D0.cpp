#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif
#pragma auto_inline off
#pragma use_lmw_stmw on
typedef struct UData { u8 pad[0x10C]; u32 v10C; u16 h110; } UData;
#if TARGET_PC
typedef struct Mdl { u32 flags; u8 pad4[4]; GXColor c; u8 padC[0x7C]; FE10_P32(UData) u; } Mdl;
#else
typedef struct Mdl { u32 flags; u8 pad4[4]; GXColor c; u8 padC[0x7C]; UData* u; } Mdl;
#endif
typedef struct Sub { u8 pad[4]; u16 tex; } Sub;
#if TARGET_PC
typedef struct Arg { u8 pad[0x14]; FE10_P32(Sub) s; } Arg;
#else
typedef struct Arg { u8 pad[0x14]; Sub* s; } Arg;
#endif
extern "C" {
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTevStageAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialTexMapAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialTexCoordAlloc(void);
extern FE10_PROTO void gfxSetCombinerOrderCached(ptr32<const void>, int, int, int);
#else
extern void* gMaterialTevStageAlloc(void);
extern void* gMaterialTexMapAlloc(void);
extern void* gMaterialTexCoordAlloc(void);
extern void gfxSetCombinerOrderCached(void*, int, int, int);
#endif
extern void gfxSetCombinerOpCached(void*, int);
extern void tplGetTextureObject(void*, void*, u16);
#if TARGET_PC
extern FE10_PROTO void gfxLoadTextureObjectCached(void*, ptr32<const void>);
extern FE10_PROTO void gfxSetTextureCoordGenCached(ptr32<const void>, int, int, int);
extern FE10_PROTO void gfxSetCombinerColorInputCached(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerColorOpCached(ptr32<const void>, int, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerAlphaInputCached(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerAlphaOpCached(ptr32<const void>, int, int, int, int, int);
#else
extern void gfxLoadTextureObjectCached(void*, void*);
extern void gfxSetTextureCoordGenCached(void*, int, int, int);
extern void gfxSetCombinerColorInputCached(void*, int, int, int, int);
extern void gfxSetCombinerColorOpCached(void*, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(void*, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(void*, int, int, int, int, int);
#endif
extern void fn_80306FD8(int, int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void gfxSetCombinerSwapModeCached(ptr32<const void>, int, int);
#else
extern void gfxSetCombinerSwapModeCached(void*, int, int);
#endif
extern int unitStatusAnyActiveAlt(void*);
extern int gameTimeCounterGet(void);
extern u8 lerpPingPongInt(int, int, int, int);
extern void gMaterialCullModeSet(Mdl*, void*);
extern void drawTevInputsSetup(Mdl*, void*, Arg*);
#if TARGET_PC
extern FE10_PROTO void gMaterialTevSetup(Mdl*, p32arg, void*, Arg*);
#else
extern void gMaterialTevSetup(Mdl*, int, void*, Arg*);
#endif
void unitModelMaterialBuildPrimary(Mdl* m, void* b, Arg* a, void* t) {
    u8 tex[0x20];
    GXColor sv = m->c;
    UData* u = m->u;
    void* g = gMaterialTevStageAlloc();
    if ((m->flags & 0x800) || a->s == 0) {
        gfxSetCombinerOrderCached(g, 0xFF, 0xFF, 4);
        gfxSetCombinerOpCached(g, 4);
    } else {
        void* x = gMaterialTexMapAlloc();
        void* y = gMaterialTexCoordAlloc();
        tplGetTextureObject(t, tex, a->s->tex);
        gfxLoadTextureObjectCached(tex, x);
        gfxSetTextureCoordGenCached(y, 1, 4, 0x3C);
        gfxSetCombinerOrderCached(g, (int)y, (int)x, 4);
        gfxSetCombinerOpCached(g, 0);
    }
    if (u->h110 & 1) {
        gfxSetCombinerColorInputCached(g, 0xF, 0xA, 0xA, 0xF);
        gfxSetCombinerColorOpCached(g, 0, 0, 3, 1, 0);
        gfxSetCombinerAlphaInputCached(g, 7, 4, 5, 7);
        gfxSetCombinerAlphaOpCached(g, 0, 0, 0, 1, 0);
    } else {
        if (u->v10C & 1) {
            fn_80306FD8(1, 1, 1, 1, 3);
            gfxSetCombinerSwapModeCached(g, 0, 1);
            gfxSetCombinerColorInputCached(g, 0xF, 8, 0xA, 0xA);
            gfxSetCombinerColorOpCached(g, 0, 2, 3, 1, 0);
            gfxSetCombinerAlphaInputCached(g, 7, 4, 5, 7);
            gfxSetCombinerAlphaOpCached(g, 0, 0, 0, 1, 0);
        }
        if (unitStatusAnyActiveAlt(&u->h110)) {
#if TARGET_PC
            u8 v = lerpPingPongInt(0x40, 0x80, 0x80, fe10_calm_frames());
#else
            u8 v = lerpPingPongInt(0x40, 0x80, 0x80, gameTimeCounterGet());
#endif
            m->c.r = m->c.r * v >> 7;
            m->c.g = m->c.g * v >> 7;
            m->c.b = m->c.b * v >> 7;
        }
    }
    gMaterialCullModeSet(m, b);
    drawTevInputsSetup(m, b, a);
    gMaterialTevSetup(m, 0, b, a);
    m->c = sv;
}
}
