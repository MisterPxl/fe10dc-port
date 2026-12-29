#include "game/names.h"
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

void screenQuadDrawTextured(int x, int y, int w, int h, int tw, int th, void* tex, int fmt, u8 a, u8 add) {
    /*P*/
    int st;
    int coord;
    int map;
/*E*/
    u8 t[0x20];
    gMaterialResourcesReset();
    gfxSetNumChansCached(1);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetChannelControlCached(4, 0, 1, 1, 0, 0, 2);
    map = gMaterialTexMapAlloc();
    fn_80305A40(t, tex, tw, th, fmt, 0, 0, 0);
    fn_80305C94(t, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    gfxLoadTextureObjectCached(t, map);
    coord = gMaterialTexCoordAlloc();
    gfxSetTextureCoordGenCached(coord, 1, 4, 0x3C);
    st = gMaterialTevStageAlloc();
    Konst(a);
    gfxSetCombinerKColorSelCached(st, 0xC);
    gfxSetCombinerOrderCached(st, coord, map, 4);
    gfxSetCombinerColorInputCached(st, 0xF, 0xC, 0xE, 8);
    gfxSetCombinerColorOpCached(st, 1, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(st, 7, 7, 7, 6);
    gfxSetCombinerAlphaOpCached(st, 0, 0, 0, 1, 0);
    st = gMaterialTevStageAlloc();
    gfxSetCombinerOrderCached(st, 0xFF, 0xFF, 4);
    gfxSetCombinerColorInputCached(st, 0xF, 0xF, 0xF, 0);
    gfxSetCombinerColorOpCached(st, 0, 0, 2, 1, 0);
    gfxSetCombinerAlphaInputCached(st, 7, 7, 7, 6);
    gfxSetCombinerAlphaOpCached(st, 0, 0, 0, 1, 0);
    st = gMaterialTevStageAlloc();
    gfxSetCombinerOrderCached(st, 0xFF, 0xFF, 4);
    gfxSetCombinerColorInputCached(st, 0xF, 0xF, 0xF, 0);
    gfxSetCombinerColorOpCached(st, 0, 0, 2, 1, 0);
    gfxSetCombinerAlphaInputCached(st, 7, 7, 7, 6);
    gfxSetCombinerAlphaOpCached(st, 0, 0, 0, 1, 0);
    if (add) {
        st = gMaterialTevStageAlloc();
        gfxSetCombinerOrderCached(st, 0xFF, 0xFF, 4);
        gfxSetCombinerColorInputCached(st, 0xF, 0xC, 0, 0xC);
        gfxSetCombinerColorOpCached(st, 1, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(st, 7, 7, 7, 6);
        gfxSetCombinerAlphaOpCached(st, 0, 0, 0, 1, 0);
    }
    gfxSetCombinerStageCountCached(gMaterialTevStageCount());
    gfxSetTextureGeneratorCountCached(gMaterialTexCoordCount());
    gfxSetBlendModeCached(1, 4, 5, 7);
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80302B80(0xD, 1);
    fn_80303200(0, 9, 1, 4, 0);
    fn_80303200(0, 0xD, 1, 4, 0);
    gfxSetCullModeCached(0);
    fn_80304314(0x80, 0, 4);
    Pos(x, y, 0.0f);
    Tc(0.0f, 0.0f);
    Pos(x + w, y, 0.0f);
    Tc(1.0f, 0.0f);
    Pos(x + w, y + h, 0.0f);
    Tc(1.0f, 1.0f);
    Pos(x, y + h, 0.0f);
    Tc(0.0f, 1.0f);
}

void waveWaterBuffersAcquire(void* a) {
    if (gActorFindBoneByName(a, "wave") >= 0) {
        if (lbl_804CB8CA++ == 0) {
            gSceneCaptureBufferReserve(fn_8030585C(0x260, 0x1C0, 4, 0, 0));
            int size = fn_8030585C(0x20, 0x20, 3, 0, 0);
            lbl_804CB8CC = heapAllocFileCacheMode(size, "", 0);
            DCFlushRange(lbl_804CB8CC, size);
            wordFill8(lbl_804CB8CC, 0x80808080, size);
        }
    }
}

#if TARGET_PC   /* the original returns a dead local; it still holds white there */
static inline C4 White() {
#else
static inline const C4& White() {
#endif
    C4 c = {0xFF, 0xFF, 0xFF, 0xFF};
    return c;
}
void waterDistortionDraw(void* a) {
    u8 t2[0x20];
    u8 t1[0x20];
    u8 m[0x18];
    if (gActorFindBoneByName(a, "wave") >= 0 && lbl_804CB8CA) {
        const C4& c = White();
        gCameraSetScreenSpace(0);
        void* tex = gSceneCaptureBufferGet();
        screenRectCopyToTexture(0, 0, 0x260, 0x1C0, 0x260, 0x1C0, tex, 4, 0);
        fn_80305A40(t2, tex, 0x260, 0x1C0, 4, 0, 0, 0);
        fn_80305C94(t2, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        gfxLoadTextureObjectCached(t2, 0);
        fn_803031CC();
        fn_80302B80(9, 1);
        fn_80302B80(0xD, 1);
        fn_80303200(0, 9, 1, 4, 0);
        fn_80303200(0, 0xD, 1, 4, 0);
        gfxSetNumChansCached(1);
        gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
        gfxSetChannelMaterialColorCached(4, c);
        gfxSetChannelAmbientColorCached(4, c);
        gfxSetCombinerStageCountCached(1);
        gfxSetTextureGeneratorCountCached(2);
        gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
        gfxSetCombinerOrderCached(0, 0, 0, 4);
        gfxSetCombinerColorInputCached(0, 0xF, 0xF, 0xF, 8);
        gfxSetCombinerColorOpCached(0, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(0, 7, 7, 7, 5);
        gfxSetCombinerAlphaOpCached(0, 0, 0, 0, 1, 0);
        fn_80305A40(t1, lbl_804CB8CC, 0x20, 0x20, 3, 1, 1, 0);
        fn_80305C94(t1, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        gfxLoadTextureObjectCached(t1, 1);
        gfxSetIndirectStageCountCached(1);
        fn_80306B6C(0, 0, 1, 0, 1);
        gfxSetTextureCoordGenCached(1, 1, 4, 0x3C);
        mat23Identity(m);
        fn_803067E0(1, m, -4);
        fn_80306A38(0, 1, 1);
        fn_80306934(0, 0, 0);
        gfxSetBlendModeCached(1, 4, 5, 7);
        gfxSetDepthModeCached(0, 3, 0);
        gfxSetCullModeCached(0);
        fn_80304314(0x98, 0, 4);
        Pos(0.0f, 0.0f, 0.0f);
        Tc(0.0f, 0.0f);
        Pos(608.0f, 0.0f, 0.0f);
        Tc(1.0f, 0.0f);
        Pos(0.0f, 448.0f, 0.0f);
        Tc(0.0f, 1.0f);
        Pos(608.0f, 448.0f, 0.0f);
        Tc(1.0f, 1.0f);
        fn_80306B24(0);
        gfxSetIndirectStageCountCached(0);
        gSceneDrawPassSet(-1);
        gCameraResetScreenRect(0);
    }
}

void waveWaterInit(u8* o) {
    /*P*/
    int row;
    int k;
    int j;
    int i;
/*E*/
    F(o, int, 0x34) = -2;
    F(o, f32, 0x38) = 32.0f;
    F(o, f32, 0x3C) = 0.1f;
    int size = fn_8030585C(0x20, 0x20, 3, 0, 0);
    int total = size * 2;
    int n = total + 0x4000;
    void* buf = heapAllocFileCacheMode(n, "", 0);
    F(o, void*, 0x60) = buf;
    DCFlushRange(buf, n);
    u8* p = F(o, u8*, 0x60);
    F(o, u8*, 0x50) = p;
    F(o, u8*, 0x58) = p;
    F(o, u8*, 0x54) = p + size;
    F(o, u8*, 0x5C) = p + size;
    wordFill8(p, 0x80808080, total);
    u8* q = F(o, u8*, 0x60) + total;
    F(o, u8*, 0x40) = q;
    F(o, u8*, 0x44) = q + 0x1000;
    F(o, u8*, 0x48) = q + 0x2000;
    F(o, u8*, 0x4C) = q + 0x3000;
    wordFill8(q, 0, 0x4000);
    for (j = 0, row = 0; j < 0x20; j++, row += 0x20) {
        for (i = 0; i < 0x20; i++) {
            k = (i + row) * 4;
            *(f32*)(F(o, u8*, 0x40) + k) = ((f32)(randStir() % 100) - 50.0f) / 200.0f;
            *(f32*)(F(o, u8*, 0x44) + k) = ((f32)(randStir() % 100) - 50.0f) / 200.0f;
            *(f32*)(F(o, u8*, 0x48) + k) = ((f32)(randStir() % 100) - 50.0f) / 200.0f;
            *(f32*)(F(o, u8*, 0x4C) + k) = ((f32)(randStir() % 100) - 50.0f) / 200.0f;
        }
    }
    gModelMaterialHookAddByName(gActorOwnerMeshData(F(o, void*, 0x30)), "waveB", waveWaterEntryDraw, 2);
}

void waveWaterEntryDraw(void* a) {
    f32 s[3][4];
    u8 m[0x18];
    u8 t[0x20];
    u8* o = (u8*)nodeTableFirstResultForScript(lbl_80387B88, waveWaterFindByKey, a);
    if (o != 0) {
        f32 scale = F(o, f32, 0x38);
        int e = F(o, int, 0x34);
        void* tex = F(o, void*, 0x58);
        int coord = gMaterialTexCoordAlloc();
        int map = gMaterialTexMapAlloc();
        int mtx = gMaterialTexMatrixAlloc();
        int ind = gMaterialIndStageAlloc();
        fn_80305A40(t, tex, 0x20, 0x20, 3, 1, 1, 0);
        fn_80305C94(t, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        mat23Identity(m);
        fn_803067E0(2, m, e);
        fn_8031292C(s, scale, scale, scale);
        fn_80307F10(s, mtx, 1);
        gfxSetTextureCoordGenCached(coord, 1, 4, mtx);
        gfxLoadTextureObjectCached(t, map);
        fn_80306A38(ind, coord, map);
        fn_80306934(ind, 0, 0);
        fn_80306B6C(0, ind, 1, 0, 2);
    }
}

void procPreLoadSpawn(const char* name, int a, void* parent, int b) {
    u8* p = (u8*)spriteCreateActive(lbl_80387BB0, parent);
    F(p, int, 0x78) = a;
    F(p, int, 0x74) = b;
    strcpy((char*)(p + 0x30), name);
}

void valueSliderDraw(f32 r, f32 g, f32 t, int lo, int hi) {
    gfxStateBegin();
    transformSetTranslateScale(r, g, 0.0f, 1.0f);
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    textDrawFormattedSimple(0x1E0, 0, 1, "%3d/%3d", (int)t, hi);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    C4 c1 = {0x80, 0x80, 0x20, 0xFF};
    int x = 475.0f * (t - lo) / (hi - lo);
    gfxDrawBegin(3);
    gfxSetQuadRect(x, 10.0f, 5.0f, 10.0f);
    drawStateQuadFinish(0);
    gfxSetVertexColours(c1, c1, c1, c1);
    gfxDrawEnd();
    C4 c2 = {0x20, 0x20, 0xFF, 0x80};
    gfxDrawBegin(3);
    gfxSetQuadRect(0.0f, 13.0f, 480.0f, 4.0f);
    drawStateQuadFinish(0);
    gfxSetVertexColours(c2, c2, c2, c2);
    gfxDrawEnd();
}

void procPointLightStep(u8* o) {
    u8* a = (u8*)gLightAt(F(o, void*, 0x50));
    F(o, u8*, 0x64) = a;
    if (a != 0) {
        o[0x59] = a[2];
        o[0x5A] = a[3];
        o[0x5B] = a[4];
        o[0x5C] = a[5];
        a = (u8*)gLightFindByKind(a, 1);
        F(o, u8*, 0x6C) = a;
        if (a != 0) {
            o[0x5D] = a[4];
            o[0x5E] = a[5];
            o[0x5F] = a[6];
            o[0x60] = a[7];
        }
        a = (u8*)gLightAllocate(F(o, void*, 0x64), 5);
        F(o, u8*, 0x68) = a;
        if (a != 0) return;
    }
    nodeDestroy(o);
}

void procLightChangeDtor(u8* o) {
    u8* a = (u8*)gLightAt((void*)F(o, s16, 0x30));
    a[2] = o[0x44];
    a[3] = o[0x45];
    a[4] = o[0x46];
    a[5] = o[0x47];
    a = (u8*)gLightFindByKind(a, 1);
    if (a != 0) {
        a[4] = o[0x54];
        a[5] = o[0x55];
        a[6] = o[0x56];
        a[7] = o[0x57];
    }
}
}
