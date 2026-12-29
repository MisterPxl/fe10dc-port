#include "game/names.h"
/* waveWaterUpdate (round 18): NOT at regs level (class other), 235 of 236 instructions. The setup, the whole wave simulation loop and the
   epilogue match. In the texture write loop the original adds (i>>2)*16 + (i&3) first and then the row term, and keeps a dead
   'srawi r3,j,2' in the outer loop; ours adds the row term first. About 35 spellings of the index tried (locals, inlines, u16/struct
   indexing, shifts, / and %). Functionally the same code. */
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


/* waveWaterUpdate: wave filter step. Reads the "waveB" joint for speed/scale/damping, runs one step of a
   32x32 wave simulation on two height fields (wrap-around neighbours, clamped edges) and writes the
   result as an IA8-style 4x4-block texture, then swaps the two texture buffers. */
extern "C" {
struct WVec { f32 x, y, z; };
u8* gActorInheritedPoseMatrices(void*);
void fn_80312DB4(void*, WVec*, WVec*);
void copyDoubleWords(void*, void*, int);
extern const WVec lbl_8036B468;

void waveWaterUpdate(u8* o) {
    f32 pa[0x400];
    f32 pb[0x400];
    int j;
    int i;
    int n = gActorFindBoneByName(F(o, void*, 0x30), "waveB");
    if (n >= 0) {
        WVec v = lbl_8036B468;
        fn_80312DB4(gActorInheritedPoseMatrices(F(o, void*, 0x30)) + n * 0x30, &v, &v);
        F(o, int, 0x34) = (int)v.x;
        F(o, f32, 0x38) = 32.0f * v.y;
        F(o, f32, 0x3C) = v.z;
    }
    copyDoubleWords(pa, F(o, void*, 0x40), 0x1000);
    copyDoubleWords(pb, F(o, void*, 0x44), 0x1000);
    DCFlushRange(pa, 0x1000);
    DCFlushRange(pb, 0x1000);
    for (j = 0; j < 0x20; j++) {
        for (i = 0; i < 0x20; i++) {
            f32 sa = 0.0f;
            f32 sb = 0.0f;
            int k = i + j * 0x20;
            int jm = j - 1;
            int jp;
            int im;
            int ip;
            if (jm < 0) jm = 0x1F;
            jp = j + 1;
            if (jp > 0x1F) jp = 0;
            im = i - 1;
            if (im < 0) im = 0x1F;
            ip = i + 1;
            if (ip > 0x1F) ip = 0;
            sa += F(o, f32, 0x3C) * pa[i + jm * 0x20];
            sb += F(o, f32, 0x3C) * pb[i + jm * 0x20];
            sa += F(o, f32, 0x3C) * pa[ip + j * 0x20];
            sb += F(o, f32, 0x3C) * pb[ip + j * 0x20];
            sa += F(o, f32, 0x3C) * pa[im + j * 0x20];
            sb += F(o, f32, 0x3C) * pb[im + j * 0x20];
            sa += F(o, f32, 0x3C) * pa[i + jp * 0x20];
            sb += F(o, f32, 0x3C) * pb[i + jp * 0x20];
            sa -= 4.0f * (F(o, f32, 0x3C) * pa[k]);
            sb -= 4.0f * (F(o, f32, 0x3C) * pb[k]);
            F(o, f32*, 0x48)[k] += sa;
            F(o, f32*, 0x4C)[k] += sb;
            F(o, f32*, 0x40)[k] += F(o, f32, 0x3C) * F(o, f32*, 0x48)[k];
            F(o, f32*, 0x44)[k] += F(o, f32, 0x3C) * F(o, f32*, 0x4C)[k];
            if (i == 0 || i == 0x1F) F(o, f32*, 0x40)[k] = 0.0f;
            if (j == 0 || j == 0x1F) F(o, f32*, 0x44)[k] = 0.0f;
        }
    }
    {
        u8* t = F(o, u8*, 0x58);
        u8* d = F(o, u8*, 0x5C);
        for (j = 0; j < 0x20; j++) {
            for (i = 0; i < 0x20; i++) {
                int k = i + j * 0x20;
                u8* q = d + (((j >> 2) * 0x80 + (j & 3) * 4) + ((i >> 2) * 0x10 + (i & 3))) * 2;
                int a = (int)(127.0f * (1.0f + F(o, f32*, 0x40)[k]));
                int b = (int)(127.0f * (1.0f + F(o, f32*, 0x44)[k]));
                q[0] = a;
                q[1] = b;
            }
        }
        DCFlushRange(d, 0x800);
        F(o, u8*, 0x5C) = t;
        F(o, u8*, 0x58) = d;
    }
}
}
