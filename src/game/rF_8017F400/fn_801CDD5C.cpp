#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
#if TARGET_PC
struct Lab { u8 p0[0x40]; char x40[0x20]; FE10_P32(void) x60; };
#else
struct Lab { u8 p0[0x40]; char x40[0x20]; void* x60; };
#endif
extern char lbl_8036EA00[];
extern int textWidthEscaped(const char*, int, f32);
#if TARGET_PC
extern FE10_PROTO void gCameraSetScreenSpace(p32arg);
#else
extern void gCameraSetScreenSpace(int);
#endif
extern void fn_803080DC(int, int, int, int);
extern void screenRectDrawColourAtDepth(int, int, int, int, C4*, f32);
#if TARGET_PC
extern FE10_PROTO void screenRectDrawCornerAlpha(int, int, int, int, p32arg);
#else
extern void screenRectDrawCornerAlpha(int, int, int, int, int);
#endif
extern void gfxSetBlendModeCached(int, int, int, int);
extern void gfxSetZCompLocCached(int);
extern void gfxSetAlphaCompareCached(int, int, int, int, int);
extern void gfxSetDepthModeCached(int, int, int);
extern void gfxSetAlphaUpdateThunk(int);
extern void render2dProjectionSetup(void);
extern void gfxSetTextureGeneratorCountCached(int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetChannelMaterialColorCached(int, C4);
extern void gfxSetChannelAmbientColorCached(int, C4);
#if TARGET_PC
/* port: the definition (fn_800CC71C.cpp -> textDrawGlyphRun) takes four colour addresses. The Wii ABI passes
   the two by-value colours as the address of a copy, a host register gets the colour itself
   (chapter 1-2, enemy phase: read of 0xFF000000) */
extern FE10_PROTO void textDrawInFont2(int, int, int, f32, f32, f32, f32, f32, const C4&, const C4&, const C4&, const C4&, const char*);
#else
extern void textDrawInFont2(int, int, int, f32, f32, f32, f32, f32, const C4&, const C4&, C4, C4, const char*);
#endif
extern void screenRectCopyToTexture(int, int, int, int, int, int, void*, int, int);
#if TARGET_PC
extern FE10_PROTO void gCameraResetScreenRect(p32arg);
#else
extern void gCameraResetScreenRect(int);
#endif
extern void gSceneDrawPassSet(int);
extern char* strcpy(char*, const char*);
static const C4 k0 = {255, 255, 255, 255};
static const C4 k1 = {0, 0, 0, 128};
static const C4 k2 = {0, 0, 0, 255};
static const C4 k3 = {255, 255, 255, 255};
static const C4 k4 = {255, 255, 255, 255};
static inline void TevA(void) { gfxSetChannelMaterialColorCached(4, k3); }
static inline void TevB(void) { gfxSetChannelAmbientColorCached(4, k4); }
void effectNameBannerTextureRender(Lab* p) {
    void* tex;
    char* s;
    s = p->x40;
    tex = p->x60;
    int x = (0x80 - textWidthEscaped(s, -1, 1.0f)) / 2;
    C4 t[4];
    C4 c = k0;
    u32 cw = *(u32*)&c;
    *(u32*)&t[0] = cw; *(u32*)&t[1] = cw; *(u32*)&t[2] = cw; *(u32*)&t[3] = cw;
    gCameraSetScreenSpace(0);
    fn_803080DC(0, 0, 0x80, 0x20);
    screenRectDrawColourAtDepth(0, 0, 0x80, 0x20, t, 0.0f);
    screenRectDrawCornerAlpha(0, 0, 0x80, 0x20, 0);
    gfxSetBlendModeCached(1, 4, 5, 7);
    gfxSetZCompLocCached(0);
    gfxSetAlphaCompareCached(4, 0, 1, 0, 0);
    gfxSetDepthModeCached(0, 3, 0);
    gfxSetAlphaUpdateThunk(1);
    render2dProjectionSetup();
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x1E);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerOpCached(0, 0);
    TevA();
    TevB();
    {
    int y = 2;
    textDrawInFont2(0, 0, 0x80, x, y, 0.0f, 1.01f, 0.0f, c, c, k1, k2, s);
    }
    screenRectCopyToTexture(0, 0, 0x80, 0x20, 0x80, 0x20, tex, 6, 1);
    gCameraResetScreenRect(0);
    gSceneDrawPassSet(-1);
    strcpy(p->x40, lbl_8036EA00 + 0x24);
}
}
