#include "game/names.h"
#if TARGET_PC
#include "fe10/effect_replay.h"
#endif
/* Screen effects drawn with GX: fades, weather overlay, sunlight, reflections. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

struct Color { u8 r, g, b, a; };

extern u8 lbl_80386490[];
extern u8 lbl_80386540[];
extern u8 lbl_80369AF8[];
extern u8 lbl_803CAB38[];
extern u8 lbl_80413EA0[];
extern void* lbl_80413F00[3];
extern u8 lbl_804CB870;
extern u8 lbl_804CB871;
extern u16 lbl_804CB872;
extern u16 lbl_804CB874;
extern char lbl_80369BA8[];

extern MapModel* sceneryRootGet(void);
extern void* procFindByScript(void*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTevStageAlloc(void);
#else
extern void* gMaterialTevStageAlloc(void);
#endif
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialKonstRegisterAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialKonstColourSelect(ptr32<const void>);
#else
extern void* gMaterialKonstRegisterAlloc(void);
extern void* gMaterialKonstColourSelect(void*);
#endif
#if TARGET_PC
extern FE10_PROTO void fn_80306EA0(ptr32<const void>, fe10_rgba);   /* Aurora GXSetTevKColor: colour by value */
#else
extern void fn_80306EA0(void*, Color*);
#endif
#if TARGET_PC
extern FE10_PROTO void gfxSetCombinerKColorSelCached(ptr32<const void>, ptr32<const void>);
extern FE10_PROTO void gfxSetCombinerOrderCached(ptr32<const void>, ptr32<const void>, ptr32<const void>, int);
extern FE10_PROTO void gfxSetCombinerColorInputCached(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerColorOpCached(ptr32<const void>, int, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerAlphaInputCached(ptr32<const void>, int, int, int, int);
extern FE10_PROTO void gfxSetCombinerAlphaOpCached(ptr32<const void>, int, int, int, int, int);
#else
extern void gfxSetCombinerKColorSelCached(void*, void*);
extern void gfxSetCombinerOrderCached(void*, void*, void*, int);
extern void gfxSetCombinerColorInputCached(void*, int, int, int, int);
extern void gfxSetCombinerColorOpCached(void*, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(void*, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(void*, int, int, int, int, int);
#endif
extern void gModelBoneMatrixBuild(void*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTexCoordAlloc(void);
extern FE10_PROTO ptr32<void> gMaterialTexMapAlloc(void);
#else
extern void* gMaterialTexCoordAlloc(void);
extern void* gMaterialTexMapAlloc(void);
#endif
#if TARGET_PC
extern FE10_PROTO ptr32<void> gMaterialTexMatrixAlloc(void);
#else
extern void* gMaterialTexMatrixAlloc(void);
#endif
extern void fn_80312378(void*, void*, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80307F10(void*, ptr32<const void>, int);
#else
extern void fn_80307F10(void*, void*, int);
#endif
extern void tplGetTextureObject(void*, void*, int);
#if TARGET_PC
extern FE10_PROTO void gfxLoadTextureObjectCached(void*, ptr32<const void>);
extern FE10_PROTO void gfxSetTextureCoordGenCached(ptr32<const void>, int, int, ptr32<const void>);
#else
extern void gfxLoadTextureObjectCached(void*, void*);
extern void gfxSetTextureCoordGenCached(void*, int, int, void*);
#endif
extern void fn_80312D2C(void*, f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_803128AC(void*, f32, f32, f32);
extern void fn_80312318(void*);
extern void* heapAllocActive(int, const char*, int);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
extern void DCFlushRange(void*, u32);
extern void fogBufferRebuild(void);

void mapTintStageSetup(void) {
    MapModel* mm = sceneryRootGet();
    if (mm) {
        void* a = gMaterialTevStageAlloc();
        void* b = gMaterialKonstRegisterAlloc();
        void* c = gMaterialKonstColourSelect(b);
        Color col;
        col = *(Color*)((u8*)mm + 0x66);
#if TARGET_PC
        fn_80306EA0(b, *(fe10_rgba*)&col);
#else
        fn_80306EA0(b, &col);
#endif
        gfxSetCombinerKColorSelCached(a, c);
        gfxSetCombinerOrderCached(a, (void*)0xFF, (void*)0xFF, 4);
        gfxSetCombinerColorInputCached(a, 0xC, 0, 0xE, 0xF);
        gfxSetCombinerColorOpCached(a, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(a, 7, 7, 7, 0);
        gfxSetCombinerAlphaOpCached(a, 0, 0, 0, 1, 0);
    }
}

void mapCloudDraw(void) {
    u8* o = (u8*)procFindByScript(lbl_80386490);
    if (o) {
        u8 tex[0x20];
        u8 m1[0x30];
        u8 m0[0x30];
        void* a;
        void* b;
        void* c;
        void* d;
        gModelBoneMatrixBuild(m0);
        b = gMaterialTexCoordAlloc();
        a = gMaterialTevStageAlloc();
        c = gMaterialTexMapAlloc();
        d = gMaterialTexMatrixAlloc();
        fn_80312378(o + 0x3C, m0, m1);
        fn_80307F10(m1, d, 0);
#if TARGET_PC
        fe10_cloud_projection(o, o + 0x3C, m1, (u32)(uintptr_t)d);
#endif
#if TARGET_PC
        tplGetTextureObject(((void*)fe10_p32(*(u32*)(o + 0x38))), tex, 4);
#else
        tplGetTextureObject(*(void**)(o + 0x38), tex, 4);
#endif
        gfxLoadTextureObjectCached(tex, c);
        gfxSetTextureCoordGenCached(b, 0, 0, d);
        gfxSetCombinerOrderCached(a, b, c, 4);
        gfxSetCombinerColorInputCached(a, 0xF, 0, 8, 0xF);
        gfxSetCombinerColorOpCached(a, 0, 0, 0, 1, 0);
        gfxSetCombinerAlphaInputCached(a, 7, 7, 7, 0);
        gfxSetCombinerAlphaOpCached(a, 1, 0, 0, 1, 0);
    }
}

void renderRingInit(void) {
    void** q = lbl_80413F00;
    u8* t = lbl_80413EA0;
    int i;
    lbl_804CB870 = 1;
    lbl_804CB871 = 0;
    lbl_804CB872 = 0x80;
    lbl_804CB874 = 0x80;
    for (i = 0; i < 3; i++, q++, t += 0x20) {
        *q = heapAllocActive(0x2000, lbl_80369BA8, 0);
        fn_80305A40(t, *q, 0x80, 0x80, 0, 0, 0, 0);
        fn_80305C94(t, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        DCFlushRange(*q, 0x2000);
    }
    fogBufferRebuild();
}

void effectLayerMatricesBind(void) {
    u8 c[0x30];
    u8 b[0x30];
    u8 a[0x30];
    void* t0;
    void* t1;
    void* t2;
    void* t3;
    fn_80312D2C(b, 64.0f, -64.0f, -64.0f, 64.0f, 0.5f, 0.5f, 0.5f, 0.5f);
    fn_803128AC(c, -63.0f, -63.0f, 0.0f);
    fn_80312318(a);
    fn_80312378(c, a, a);
    fn_80312378(b, a, a);
    t0 = gMaterialTevStageAlloc();
    t1 = gMaterialTexCoordAlloc();
    t2 = gMaterialTexMapAlloc();
    gfxLoadTextureObjectCached(lbl_80413EA0 + lbl_804CB871 * 0x20, t2);
    t3 = gMaterialTexMatrixAlloc();
    fn_80307F10(a, t3, 1);
    gfxSetTextureCoordGenCached(t1, 1, 0, t3);
    gfxSetCombinerOrderCached(t0, t1, t2, 0xFF);
    gfxSetCombinerColorInputCached(t0, 0xF, 0, 8, 0xF);
    gfxSetCombinerColorOpCached(t0, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(t0, 7, 7, 7, 0);
    gfxSetCombinerAlphaOpCached(t0, 0, 0, 0, 1, 0);
}

extern u8* gLightAt(int);
extern u8* gLightFindByKind(u8*, int);
extern u8* gCameraGetActive(void);
extern void fn_80313484(void*, void*, void*);
extern void gLightsUploadCacheInvalidate(void);
extern void gLightsUpload(u8*);
#if TARGET_PC
extern FE10_PROTO void gfxSetChannelAmbientColorCached(int, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800218A8(a0, a1) gfxSetChannelAmbientColorCached(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
extern void gfxSetChannelAmbientColorCached(int, void*);
#endif
extern void* sheetLoad(void*);

void mapFieldLightSwapAmbient(void) {
    u8* l = gLightAt(0);
    u8* d;
    if (l && (d = gLightFindByKind(l, 1)) != 0) {
        Vec save = *(Vec*)(d + 8);
        u8* cam;
        Vec dir;
        u32 z;
        cam = gCameraGetActive();
        fn_80313484(cam + 0xE0, cam + 0xD4, &dir);
        *(Vec*)(d + 8) = dir;
        gLightsUploadCacheInvalidate();
        gLightsUpload(l);
        z = 0;
        gfxSetChannelAmbientColorCached(4, &z);
        *(Vec*)(d + 8) = save;
    }
}

struct WP {
    u8 pad0[0x30];
    u8 x30;
    u8 x31;
    u8 x32;
    u8 pad33;
    u8 x34;
    u8 pad35[0x6C - 0x35];
    f32 x6c;
    f32 x70;
};
#if TARGET_PC
struct RP {
    u8 pad0[0x31];
    s8 x31;
    u8 pad32[2];
    f32 x34;
    f32 x38;
    f32 x3c;
    f32 x40;
    f32 x44;
    f32 x48;
    f32 x4c;
    FE10_P32(void) x50;
};
#else
struct RP {
    u8 pad0[0x31];
    s8 x31;
    u8 pad32[2];
    f32 x34;
    f32 x38;
    f32 x3c;
    f32 x40;
    f32 x44;
    f32 x48;
    f32 x4c;
    void* x50;
};
#endif

void sandStormLayersInit(RP* p) {
    WP* w = (WP*)procFindByScript(lbl_80386540);
    w->x34 = 0x40;
    p->x50 = sheetLoad(lbl_80369AF8);
    p->x44 = 0.0f;
    p->x48 = 0.0f;
    p->x4c = 0.0f;
    p->x31 = -1;
    p->x34 = 0.0f;
    p->x3c = 0.0f;
    p->x38 = 0.0f;
    p->x40 = 0.0f;
    if (w->x32 == 0) {
        w->x6c = 2.0f;
        w->x70 = 1.0f;
    } else {
        w->x6c = 3.0f;
        w->x70 = 0.5f;
    }
}

extern int sceneryLampsLitPercent(MapModel*);
struct WQ { u8 pad0[0x31]; u8 x31; u8 pad32[2]; u8 x34; };

void weatherSparksFromLamps(WQ* w) {
    MapModel* mm = sceneryRootGet();
    if (mm) {
        int n = sceneryLampsLitPercent(mm);
        switch (w->x31) {
        case 0x13:
            w->x34 = n * 0xFF / 100;
        }
    }
}

} /* extern "C" */
