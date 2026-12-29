#include "game/names.h"
/* transitionEffectDraw: screen filter process draw (blur, cross-fade, glow, zoom, depth of field, wave). */
/* Screen filter process: blur, cross-fade, glow, zoom, depth of field, wave. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
#include "game/rR_80175E5C/strpool.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
#if TARGET_PC
#define FIFOF fe10_wgpipe.f32
#else
#define FIFOF (*(volatile f32*)0xCC008000)
#endif
#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif

struct C4 { u8 r, g, b, a; };

#if TARGET_PC
struct Filter {
    FE10_P32(u8) base;
    int a;
    int b;
    int c;
    int d;
    u8 pad14[0x24 - 0x14];
    u8 mode;
    u8 a1;
    u8 a2;
    u8 n;
    s16 x28;
    u8 x2a;
    C4 col;
};
#else
struct Filter {
    u8* base;
    int a;
    int b;
    int c;
    int d;
    u8 pad14[0x24 - 0x14];
    u8 mode;
    u8 a1;
    u8 a2;
    u8 n;
    s16 x28;
    u8 x2a;
    C4 col;
};
#endif

extern "C" {
extern char lbl_804CB8CA;
extern void* lbl_804CB8CC;
extern u8 lbl_80387B88[], lbl_80387BB0[], lbl_80387C38[];
void fn_803031CC();
void fn_80302B80(int, int);
void fn_80303200(int, int, int, int, int);
void gfxSetTextureGeneratorCountCached(u8);
void gfxSetNumChansCached(int);
void gfxSetChannelControlCached(int, int, int, int, int, int, int);
void gfxSetCombinerStageCountCached(u8);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetDepthModeCached(int, int, int);
void gfxSetCullModeCached(int);
void gfxSetBlendModeCached(int, int, int, int);
void fn_80304314(int, int, int);
void gSceneDrawPassSet(int);
void fn_80305A40(void*, void*, u16, u16, int, int, int, int);
void fn_80305C94(void*, int, int, f32, f32, f32, int, int, int);
void gfxLoadTextureObjectCached(void*, int);
void gfxSetCombinerColorInputCached(int, int, int, int, int);
void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
void fn_80307F10(void*, int, int);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gMaterialResourcesReset();
int gMaterialTexMapAlloc();
int gMaterialTexCoordAlloc();
int gMaterialTevStageAlloc();
int gMaterialTevStageCount();
int gMaterialTexCoordCount();
int gMaterialTexMatrixAlloc();
int gMaterialIndStageAlloc();
void fn_80306EA0(int, C4);
void gfxSetCombinerKColorSelCached(int, int);
#if TARGET_PC
FE10_PROTO void gCameraSetScreenSpace(p32arg);
FE10_PROTO void gCameraResetScreenRect(p32arg);
#else
void gCameraSetScreenSpace(int);
void gCameraResetScreenRect(int);
#endif
void screenRectCopyToTexture(int, int, int, int, int, int, void*, int, int);
void screenRectDrawGradient(int, int, int, int, int, int, void*, int, C4*, void*, u16);
int gActorFindBoneByName(void*, const char*);
int fn_8030585C(int, int, int, int, int);
void gSceneCaptureBufferReserve(int);
void* gSceneCaptureBufferGet();
void* heapAllocFileCacheMode(int, const char*, int);
void DCFlushRange(void*, int);
void wordFill8(void*, u32, int);
void gfxSetChannelMaterialColorCached(int, C4);
void gfxSetChannelAmbientColorCached(int, C4);
void gfxSetIndirectStageCountCached(int);
void fn_80306B6C(int, int, int, int, int);
void mat23Identity(void*);
void fn_803067E0(int, void*, s8);
void fn_80306A38(int, int, int);
void fn_80306934(int, int, int);
void fn_80306B24(int);
void fn_8031292C(void*, f32, f32, f32);
u32 randStir();
void* gActorOwnerMeshData(void*);
#if TARGET_PC
FE10_PROTO void gModelMaterialHookAddByName(void*, const char*, void*, p32arg);
#else
void gModelMaterialHookAddByName(void*, const char*, void*, int);
#endif
void* nodeTableFirstResultForScript(void*, void*, void*);
void waveWaterFindByKey(void* p, void* arg);
void waveWaterEntryDraw(void*);
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
char* strcpy(char*, const char*);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
FE10_PROTO void* gLightAt(ptr32<const void>);
#else
void* gLightAt(void*);
#endif
void* gLightFindByKind(void*, int);
void* gLightAllocate(void*, int);
void nodeDestroy(void*);
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void* tex, u16 flags);
void gfxDrawBegin(int mode);
void gfxDrawEnd();
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void drawStateQuadFinish(int);
void gfxSetVertexColours(C4 a, C4 b, C4 c, C4 d);

void screenQuadDrawTextured(int x, int y, int w, int h, int tw, int th, void* tex, int fmt, u8 a, u8 add);
void transitionEffectDraw(Filter* o) {
    /*P*/
    u8* tex3;
    int tw1;
    int tw3;
    int i1;
    int th1;
    int th3;
    u8* tex1;
    int i3;
    int v;
    u8* tex7;
    int tw7;
    int th7;
    int i7;
    int i3b;
/*E*/
    u8 obj[0x20];
    C4 col[4];
    C4 t;
    v = o->a1 * o->a2 / 0xFF;
    if (v == 0) return;
    t.r = o->col.r;
    t.g = o->col.g;
    t.b = o->col.b;
    t.a = o->col.a;
    u32 w = *(u32*)&t;
    *(u32*)&col[0] = w;
    *(u32*)&col[1] = w;
    *(u32*)&col[2] = w;
    *(u32*)&col[3] = w;
    col[3].a = v;
    col[2].a = v;
    col[1].a = v;
    col[0].a = v;
    gCameraSetScreenSpace(0);
    gfxSetDepthModeCached(0, 3, 0);
    switch (o->mode) {
    case 0:
        if (!o->x2a) {
            screenRectDrawGradient(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 6, col, 0, 0);
        }
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 6, 0);
        break;
    case 5:
        if (!o->x2a) {
            int k = o->x28;
            screenRectDrawGradient(k, k, 0x260 - k * 2, 0x1C0 - k * 2, 0x260, 0x1C0, o->base + o->a, 6, col, 0, 0);
        }
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 6, 0);
        break;
    case 6:
        if (!o->x2a) {
            int d = o->x28 * 2;
            int k = -o->x28;
            screenRectDrawGradient(k, k, d + 0x260, d + 0x1C0, 0x260, 0x1C0, o->base + o->a, 6, col, 0, 0);
        }
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 6, 0);
        break;
    case 10:
        col[0].r = col[0].g = col[0].b = v;
        col[1].r = col[1].g = col[1].b = v;
        col[2].r = col[2].g = col[2].b = v;
        col[3].r = col[3].g = col[3].b = v;
        { int kk = 0x10000; screenRectDrawGradient(0, 0, 0x260, 0x1C0, 0, 0, 0, 6, col, 0, kk - 0x6000); }
        break;
    case 1:
        screenRectCopyToTexture(0, 0, 0x130, 0xE0, 0x130, 0xE0, o->base + o->a, 6, 0);
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->b, 6, 0);
        tw1 = 0x130;
        th1 = 0xE0;
        tex1 = o->base + o->b;
        for (i1 = 0; i1 < o->n; i1++) {
            screenRectDrawGradient(0, 0, 0x130, 0xE0, tw1, th1, tex1, 6, 0, 0, 0);
            tw1 = 0x98;
            th1 = 0x70;
            tex1 = o->base + o->c;
            screenRectCopyToTexture(0, 0, 0x130, 0xE0, tw1, th1, o->base + o->c, 6, 0);
        }
        screenRectDrawGradient(0, 0, 0x130, 0xE0, 0x130, 0xE0, o->base + o->a, 6, 0, 0, 0);
        screenRectDrawGradient(0, 0, 0x260, 0x1C0, tw1, th1, tex1, 6, col, 0, 0);
        break;
    case 3:
        screenRectCopyToTexture(0, 0, 0x130, 0xE0, 0x130, 0xE0, o->base + o->a, 6, 0);
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->b, 6, 0);
        tw3 = 0x130;
        th3 = 0xE0;
        tex3 = o->base + o->b;
        for (i3 = 0; i3 < o->n; i3++) {
            screenRectDrawGradient(0, 0, 0x130, 0xE0, tw3, th3, tex3, 6, 0, 0, 0);
            tw3 = 0x98;
            th3 = 0x70;
            tex3 = o->base + o->c;
            screenRectCopyToTexture(0, 0, 0x130, 0xE0, tw3, th3, o->base + o->c, 6, 0);
        }
        screenRectDrawGradient(0, 0, 0x130, 0xE0, 0x130, 0xE0, o->base + o->a, 6, 0, 0, 0);
        screenRectDrawGradient(0, 0, 0x260, 0x1C0, tw3, th3, tex3, 6, col, 0, 0x2000);
        for (i3b = 1; i3b < o->x28; i3b++) {
            screenRectDrawGradient(0, 0, 0x260, 0x1C0, tw3, th3, tex3, 6, col, 0, 0x2000);
        }
        break;
    case 7:
    case 8:
        screenRectCopyToTexture(0, 0, 0x130, 0xE0, 0x130, 0xE0, o->base + o->a, 6, 0);
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->b, 6, 0);
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->d, 0x13, 0);
        tw7 = 0x130;
        th7 = 0xE0;
        tex7 = o->base + o->b;
        for (i7 = 0; i7 < o->n; i7++) {
            screenRectDrawGradient(0, 0, 0x130, 0xE0, tw7, th7, tex7, 6, 0, 0, 0);
            tw7 = 0x98;
            th7 = 0x70;
            tex7 = o->base + o->c;
            screenRectCopyToTexture(0, 0, 0x130, 0xE0, tw7, th7, o->base + o->c, 6, 0);
        }
        if ((s8)o->mode == 7) {
            screenQuadDrawTextured(0, 0, 0x98, 0x70, 0x130, 0xE0, o->base + o->d, 0x13, o->x28, 0);
        }
        if ((s8)o->mode == 8) {
            screenQuadDrawTextured(0, 0, 0x98, 0x70, 0x130, 0xE0, o->base + o->d, 0x13, o->x28, 1);
        }
        screenRectCopyToTexture(0, 0, 0x98, 0x70, 0x98, 0x70, o->base + o->d, 1, 0);
        screenRectDrawGradient(0, 0, 0x130, 0xE0, 0x130, 0xE0, o->base + o->a, 6, 0, 0, 0);
        fn_80305A40(obj, o->base + o->d, 0x98, 0x70, 1, 0, 0, 0);
        fn_80305C94(obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        screenRectDrawGradient(0, 0, 0x260, 0x1C0, tw7, th7, tex7, 6, col, obj, 0);
        break;
    case 2:
        if (o->x2a) {
            screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->a, 6, 0);
        } else {
            screenRectDrawGradient(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->a, 6, col, 0, 0);
        }
        break;
    case 4:
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 0x28, 0);
        screenRectDrawGradient(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 0x28, col, 0, 0);
        break;
    case 0xC:
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 0x28, 0);
        screenRectDrawGradient(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, o->base + o->a, 0x28, col, 0, 0);
        break;
    case 9:
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x130, 0xE0, o->base + o->a, 0x13, 0);
        fn_80305A40(obj, o->base + o->a, 0x130, 0xE0, 0x13, 0, 0, 0);
        fn_80305C94(obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        screenRectDrawGradient(0, 0, 0x260, 0x1C0, 0x130, 0xE0, 0, 0x13, col, obj, 0);
        break;
    case 11:
        break;
    }
    gCameraResetScreenRect(0);
    o->x2a = 0;
}

}
