#include "game/names.h"
/* postEffectTransitionUpdate: functionally equal (regs, 12 of 72 words differ in registers only). Helpers from fn_8017B160.cpp (exported bodies removed), body from wip/fn_8017B040.cpp. */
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

static inline void Pos(f32 x, f32 y, f32 z) {
    FIFOF = x;
    FIFOF = y;
    FIFOF = z;
}
static inline void Tc(f32 s, f32 t) {
    FIFOF = s;
    FIFOF = t;
}

static inline void Konst(u8 a) {
    C4 c;
    c.r = a;
    c.g = a;
    c.b = a;
    c.a = a;
    fn_80306EA0(0, c);
}
void screenQuadDrawTextured(int x, int y, int w, int h, int tw, int th, void* tex, int fmt, u8 a, u8 add);

void waveWaterBuffersAcquire(void* a);


static inline const C4& White() {
    C4 c = {0xFF, 0xFF, 0xFF, 0xFF};
    return c;
}
void waterDistortionDraw(void* a);

void waveWaterInit(u8* o);

void waveWaterEntryDraw(void* a);

void procPreLoadSpawn(const char* name, int a, void* parent, int b);

void valueSliderDraw(f32 r, f32 g, f32 t, int lo, int hi);

void procPointLightStep(u8* o);

void procLightChangeDtor(u8* o);

}

/* ---- from rR_80175E5C/wip/fn_8017B040.cpp ---- */
extern "C" {
/* postEffectTransitionUpdate: 12 of 72 words differ, all volatile register numbers around the wait countdown and the easeOutCurve arguments. Uses the declarations of fn_8017B160.cpp. */
#if TARGET_PC
struct FadeIn {
    u8 pad0[0x30];
    FE10_P32(Filter) f;
    u8 pad34[0x34 - 0x34];
    u16 t;
    u16 dur;
    u16 from;
    u16 to;
    u8 pad3C[2];
    s16 wait;
};
#else
struct FadeIn {
    u8 pad0[0x30];
    Filter* f;
    u8 pad34[0x34 - 0x34];
    u16 t;
    u16 dur;
    u16 from;
    u16 to;
    u8 pad3C[2];
    s16 wait;
};
#endif

void transitionEffectDraw(Filter* o);
void sceneCallbackRegister(int, int, void*, void*);
f32 easeOutCurve(f32, f32, f32, f32, int);
void nodeUnblock(void*);
void postEffectTransitionUpdate(FadeIn* o) {
    sceneCallbackRegister(3, 0x9C, transitionEffectDraw, o->f);
    if (o->wait > 0) {
        s16 w = o->wait - 1;
        o->wait = w;
        if (w == 0) {
            o->t = 0;
            o->dur = o->dur * 2;
            o->from = 0xFF;
            o->to = 0;
        }
    }
    if (o->t < o->dur) {
        u16 nt = o->t + 1;
        o->t = nt;
        o->f->a2 = easeOutCurve(o->from, o->to, o->dur, nt, 2);
    } else {
        o->f->a2 = o->to;
        if (o->to == 0) nodeUnblock(o);
    }
}
}
