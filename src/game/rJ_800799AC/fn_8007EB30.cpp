#include "game/names.h"
/* Prim2D: set the GX state for a node's blend flags. */
#include "game/rJ_800799AC/types.h"
extern "C" {
void gfxSetTextureGeneratorCountCached(int a);
void gfxSetCombinerOrderCached(int a, int b, int c, int d);
#if TARGET_PC
FE10_PROTO void fn_80306054(void* a, ptr32<const void>);
#else
void fn_80306054(void* a, void* b);
#endif
void gfxLoadTextureObjectCached(void* tex, int a);
void gfxSetTextureCoordGenCached(int a, int b, int c, int d);
u32 fn_80305E0C(void* tex);
u32 fn_80305DF8(void* tex);
int fn_80305E20(void* tex);
void fn_8031292C(f32 a, f32 b, f32 c, void* m);
void fn_80307F10(void* m, int a, int b);
void gfxSetBlendModeCached(int a, int b, int c, int d);
void gfxSetCombinerOpCached(int a, int b);
void gfxSetCombinerColorInputCached(int a, int b, int c, int d, int e);
void gfxSetCombinerColorOpCached(int a, int b, int c, int d, int e, int f);
void gfxSetCombinerAlphaInputCached(int a, int b, int c, int d, int e);
void gfxSetCombinerAlphaOpCached(int a, int b, int c, int d, int e, int f);

/* GXTevMode: the ternary only keeps its branch shape with enum operands */
typedef enum { GX_MODULATE, GX_DECAL, GX_BLEND, GX_REPLACE, GX_PASSCLR } GXTevMode;
#define CULL(t) { gfxSetCombinerOpCached(0, t ? GX_MODULATE : GX_PASSCLR); }
static inline void texGen(int mtx) {
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, mtx);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
}

static inline void tevStage(int a, int b, int c, int d) {
    gfxSetCombinerColorInputCached(0, a, b, c, d);
    gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(0, 7, 4, 5, 7);
    gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
}

/* Set GX state for a node's blend flags */
void renderSetupTexturing(u16 f, void* tex, void* a, void* b) {
    f32 m[12];
    f32 sy;
    int textured = 1;
    switch (f & 3) {
    case 2:
        textured = 0;
        gfxSetTextureGeneratorCountCached(0);
        gfxSetCombinerOrderCached(0, 0xFF, 0xFF, 4);
        break;
    case 0:
        if (f & 0x8000) {
            fn_80306054(a, b);
        }
        gfxLoadTextureObjectCached(tex, 0);
        texGen(0x3C);
        break;
    case 1:
        if (f & 0x8000) {
            fn_80306054(a, b);
        }
        gfxLoadTextureObjectCached(tex, 0);
        sy = 1.0f / (f32)(u16)fn_80305E0C(tex);
        fn_8031292C(1.0f / (f32)(u16)fn_80305DF8(tex), sy, 1.0f, m);
        fn_80307F10(m, 0x1E, 1);
        texGen(0x1E);
        break;
    case 3:
        texGen(0x1E);
        break;
    }
    switch (f & 0xF0) {
    case 0x00:
        gfxSetBlendModeCached(0, 0, 0, 0);
        CULL(textured);
        break;
    case 0x10:
        gfxSetBlendModeCached(1, 4, 5, 0);
        if (textured) {
            switch (fn_80305E20(tex)) {
            case 0:
            case 1:
                tevStage(0xF, 0xF, 0xF, 0xA);
                break;
            default:
                gfxSetCombinerOpCached(0, 0);
                break;
            }
        } else {
            gfxSetCombinerOpCached(0, 4);
        }
        break;
    case 0x20:
        gfxSetBlendModeCached(1, 4, 1, 0);
        CULL(textured);
        break;
    case 0x30:
        gfxSetBlendModeCached(3, 4, 1, 0);
        CULL(textured);
        break;
    case 0x40:
        tevStage(0xF, 0xF, 0xF, 0xA);
        break;
    case 0x50:
        gfxSetBlendModeCached(1, 4, 5, 0);
        if (textured) {
            switch (fn_80305E20(tex)) {
            case 0:
            case 1:
                tevStage(0xF, 0xF, 0xF, 0xA);
                break;
            default:
                tevStage(0xF, 0xC, 0xA, 8);
                break;
            }
        } else {
            gfxSetCombinerOpCached(0, 4);
        }
        break;
    }
}


}
