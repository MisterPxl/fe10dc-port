#include "game/names.h"
#include "game/rA_800068A0/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif

/* GActor continuation: animation drivers, display-list hooks, and the
 * resource loaders that relocate GMatSet pointers. */

typedef struct GColor { u8 r, g, b, a; } GColor;

typedef struct GChan {
    f32 a, b;
    u8 pad[0xC];
} GChan;

typedef struct GAnimInfo {
    u8 pad[6];
    u16 n;
} GAnimInfo;

#if TARGET_PC
typedef struct GAnimState {
    u8 pad[0x30];
    FE10_P32(GAnimInfo) info;
    FE10_P32(GChan) chans;
} GAnimState;
#else
typedef struct GAnimState {
    u8 pad[0x30];
    GAnimInfo* info;
    GChan* chans;
} GAnimState;
#endif

#if TARGET_PC
typedef struct GA {
    u32 flags;       /* 0x00 */
    u32 x4;
    u8 r, g, b, a;   /* 0x08 */
    u8 pad0C[0x54 - 0xC];
    FE10_P32(GAnimState) x54; /* 0x54 */
    u8 pad58[4];
    f32 x5C;         /* 0x5C */
    u8 pad60[0x7C - 0x60];
    FE10_P32(void) x7C;       /* 0x7C */
    u8 pad80[2];
    u8 x82;          /* 0x82 */
} GA;
#else
typedef struct GA {
    u32 flags;       /* 0x00 */
    u32 x4;
    u8 r, g, b, a;   /* 0x08 */
    u8 pad0C[0x54 - 0xC];
    GAnimState* x54; /* 0x54 */
    u8 pad58[4];
    f32 x5C;         /* 0x5C */
    u8 pad60[0x7C - 0x60];
    void* x7C;       /* 0x7C */
    u8 pad80[2];
    u8 x82;          /* 0x82 */
} GA;
#endif

extern void sceneCallbackRegister(int, u8, void*, void*);
extern void gParticleSystemDraw(GA*);

#pragma push
#pragma auto_inline off
void gParticleSystemQueueDraw(GA* a) {
    if (a->x54 != 0) {
        sceneCallbackRegister(3, a->x82, gParticleSystemDraw, a);
    }
}


void gParticleSystemDrawIfPresent(GA* a) {
    if (a->x54 != 0) {
        gParticleSystemDraw(a);
    }
}
#pragma pop

void gParticleEmittersSetTime(GA* a, f32 v) {
    GAnimState* s = a->x54;
    int i;
    GAnimInfo* info;
    GChan* c;
    if (s == 0) {
        return;
    }
    c = s->chans;
    if (c == 0) {
        return;
    }
    info = s->info;
    for (i = 0; i < info->n; i++) {
        c->a = v;
        c->b = 0.0f;
        c++;
    }
}

typedef struct GRes44 {
    u8 x0[0x14];
    s32 start;
    s32 end;
} GRes44;

extern GRes44* gActorOwnerClip(GA*);
extern f32 gAnimGetTime(GA*);
extern f32 gAnimScaledSpeed(GA*);
extern void gAnimClockAdvance(GA*);
extern void gParticleAnimStep(GA*);
extern void gAnimSetSpeed(GA*, f32);
extern void gAnimSetTime(GA*, f32);

void gParticleSystemFastForward(GA* a) {
    GRes44* r;
    f32 frame, scale;
    int i;
    u32 flags;
    int n;
    if (a->x54 == 0) {
        return;
    }
    r = gActorOwnerClip(a);
    if (r == 0) {
        return;
    }
    frame = gAnimGetTime(a);
    scale = gAnimScaledSpeed(a);
    flags = a->flags;
    i = 0;
    n = r->end - r->start;
    a->flags = flags | 0x18;
    a->x5C = 4.0f;
    while (i < n) {
        gAnimClockAdvance(a);
        gParticleAnimStep(a);
        i = (f32)i + a->x5C;
    }
    a->flags = flags;
    gAnimSetSpeed(a, scale);
    gAnimSetTime(a, frame);
}

typedef struct GReloc {
    u32 a, b;
} GReloc;

#if TARGET_PC
typedef struct GMatSet {
    u8 pad[0x34];
    FE10_P32(u8) entries;
    u8 pad38[0x48 - 0x38];
    FE10_P32(GReloc) reloc;
    u8 pad4C[0x54 - 0x4C];
    u16 count;
} GMatSet;
#else
typedef struct GMatSet {
    u8 pad[0x34];
    u8* entries;
    u8 pad38[0x48 - 0x38];
    GReloc* reloc;
    u8 pad4C[0x54 - 0x4C];
    u16 count;
} GMatSet;
#endif

extern u32 fileTableGetFlags(void*);
extern GMatSet* residentFileLoadLinkedFlags(void*, int);
extern void materialNodeFinalize(void*);
extern void gModelMaterialCaptureBuffersReserve(GMatSet*);

#if TARGET_PC
void fe10_gs_native(void* model);
#endif
GMatSet* gModelResourceOpen(void* id) {
    GReloc* rl;
    int i;
    GMatSet* m;
    int doit;
    int off;
    doit = 1;
    if (fileTableGetFlags(id) & 0x400000) {
        doit = 0;
    }
    m = residentFileLoadLinkedFlags(id, 0);
#if TARGET_PC
    fe10_gs_native(m);   /* host: .gs records to native order once per file (port/rvl-extra/fmt_gs.cpp) */
#endif
    if (doit) {
        for (i = 0, off = 0; i < m->count; off += 0x20, i++) {
            materialNodeFinalize(m->entries + off);
        }
        rl = m->reloc;
        if (rl != 0) {
            rl->a += (u32)rl;
            rl->b += (u32)rl;
        }
    }
    gModelMaterialCaptureBuffersReserve(m);
    return m;
}

GMatSet* gModelResourceOpenMode(void* id, int f) {
    int doit = 1;
    GMatSet* m;
    if (fileTableGetFlags(id) & 0x400000) {
        doit = 0;
    }
    m = residentFileLoadLinkedFlags(id, f);
#if TARGET_PC
    fe10_gs_native(m);   /* host: .gs records to native order once per file (port/rvl-extra/fmt_gs.cpp) */
#endif
    if (doit) {
        int i;
        GReloc* rl;
        for (i = 0; i < m->count; i++) {
            materialNodeFinalize(m->entries + i * 0x20);
        }
        rl = m->reloc;
        if (rl != 0) {
            rl->a += (u32)rl;
            rl->b += (u32)rl;
        }
    }
    gModelMaterialCaptureBuffersReserve(m);
    return m;
}

#if TARGET_PC
typedef struct GRes48 {
    u8 pad[0x3C];
    FE10_P32(void) x3C;
    FE10_P32(void) x40;
    FE10_P32(void) x44;
} GRes48;
#else
typedef struct GRes48 {
    u8 pad[0x3C];
    void* x3C;
    void* x40;
    void* x44;
} GRes48;
#endif

extern GRes48* gActorOwnerMeshData(GA*);
extern void gModelOpaqueLayerCallback(GA*);
extern void gModelTranslucentLayerCallback(GA*);
extern void gModelOverlayLayerCallback(GA*);

void gModelQueueLayers(GA* a) {
    int l0, l1, l2;
    GRes48* m;
    u32 fl;
    if (a->a == 0) {
        return;
    }
    m = gActorOwnerMeshData(a);
    fl = a->flags;
    l0 = 1;
    l1 = 2;
    l2 = 3;
    if (fl & 0xE00273C0) {
        if (fl & 0x40) {
            l1 = 2;
            l0 = 2;
        }
        if (fl & 0x180) {
            l2 = 3;
            l1 = 3;
            l0 = 3;
        }
    }
    if (m->x3C != 0) {
        sceneCallbackRegister(l0, a->x82, gModelOpaqueLayerCallback, a);
    }
    if (m->x40 != 0) {
        sceneCallbackRegister(l1, a->x82, gModelTranslucentLayerCallback, a);
    }
    if (m->x44 != 0) {
        sceneCallbackRegister(l2, a->x82, gModelOverlayLayerCallback, a);
    }
    if (a->x54 != 0) {
        gParticleSystemQueueDraw(a);
    }
}

extern void gModelAttachmentChainDraw(GA*);
extern void gModelFlatGreyLayerDraw(GA*);
extern void gModelFlatGreyOverlayDraw(GA*);
extern int gParticleFirstPartDraw(GA*, int);
extern void gModelLayerDraw(GA*, int);
extern void gModelLayerDrawByMode(int, GA*);

void gModelQueueAttachmentDraw(GA* a) {
    if (a->x7C != 0 && a->a != 0) {
        sceneCallbackRegister(3, a->x82, gModelAttachmentChainDraw, a);
    }
}

void gModelFlatGreyLayerDraw(GA* a) {
    GRes48* m = gActorOwnerMeshData(a);
    u32 fl = a->flags;
    GColor c = *(GColor*)&a->r;
    a->flags = (fl & 0x200000) | 0x6001B800;
    a->r = 0x80;
    a->g = 0x80;
    a->b = 0x80;
    a->a = 0xFF;
    if (m->x40 != 0 && gParticleFirstPartDraw(a, 2) == 0) {
        gModelLayerDraw(a, 2);
    }
    a->flags = fl;
    *(GColor*)&a->r = c;
}

void gModelFlatGreyLayerQueue(GA* a) {
    if (a != 0 && a->a == 0xFF) {
        sceneCallbackRegister(2, a->x82, gModelFlatGreyLayerDraw, a);
    }
}

void gModelFlatGreyOverlayDraw(GA* a) {
    if (a->a != 0) {
        u32 fl = a->flags;
        GColor c = *(GColor*)&a->r;
        a->flags = (fl & 0x200000) | 0xE0039000;
        a->r = 0x80;
        a->g = 0x80;
        a->b = 0x80;
        a->a = 0xFF;
        gModelLayerDrawByMode(1, a);
        gModelLayerDrawByMode(2, a);
        a->flags = fl;
        *(GColor*)&a->r = c;
    }
}

void gModelFlatGreyOverlayQueue(GA* a) {
    if (a->a != 0 && a->a != 0xFF) {
        sceneCallbackRegister(3, a->x82, gModelFlatGreyOverlayDraw, a);
    }
}

#if TARGET_PC
/* Host: mtspr GQR6 */
void gqrSetSix(u32 x) {
    fe10_gqr[6] = x;
}
#else
asm void gqrSetSix(u32 x) {
    nofralloc
    mtspr 0x396, r3
    blr
}
#endif

#if TARGET_PC
/* Host: mtspr GQR7 */
void gqrSetSeven(u32 x) {
    fe10_gqr[7] = x;
}
#else
asm void gqrSetSeven(u32 x) {
    nofralloc
    mtspr 0x397, r3
    blr
}
#endif

f32 fixedS8ToFloat(s8 x) {
    return 0.0625f * x;
}

int floatToFixedS8(f32 x) {
    return 16.0f * x;
}

int floatToFixedS16(f32 x) {
    return 128.0f * x;
}

typedef struct FVec { f32 x, y, z; } FVec;
typedef struct SVec { s16 x, y, z; } SVec;

static inline f32 fx2f(s16 v) { return 0.0078125f * v; }

void fixedS16TripleToFloat(FVec* o, const SVec* s) {
    FVec v;
    v.x = fx2f(s->x);
    v.y = fx2f(s->y);
    v.z = fx2f(s->z);
    *o = v;
}

typedef unsigned long long u64;
typedef union U { struct { s16 x, y, z; } s; u64 v; } U;
typedef struct S6 { s16 x, y, z; } S6;
static inline s16 f2fx(f32 v) { return 128.0f * v; }
S6 floatTripleToFixedS16(const FVec* p) {
    S6 u;
    u.x = f2fx(p->x);
    u.y = f2fx(p->y);
    u.z = f2fx(p->z);
    return u;
}

#if TARGET_PC
extern u32 lbl_804CB0A8;   /* 32-bit slot */
#else
extern int lbl_804CB0A8;
#endif
extern int lbl_804CB0AC;
extern int lbl_804CB0B0;
#if TARGET_PC
extern FE10_PROTO void heapFreeAligned(void *);
extern FE10_PROTO void * heapAllocAligned(int, int);
#else
extern void heapFreeAligned(int);
extern int heapAllocAligned(int, int);
#endif
extern void DCFlushRange(int, int);

void gSceneCaptureBufferReserve(int size);

#if TARGET_PC
extern FE10_PROTO void gCameraTransformPoint(void *, FVec*, FVec*);
#else
extern void gCameraTransformPoint(int, FVec*, FVec*);
#endif

int boxProjectScreenBounds(const FVec* a, const FVec* b, FVec* mn, FVec* mx) {
    FVec p[8];
    FVec o;
    FVec* q;
    int i;
    p[0].x = a->x; p[0].y = a->y; p[0].z = a->z;
    p[1].x = b->x; p[1].y = a->y; p[1].z = a->z;
    p[2].x = b->x; p[2].y = b->y; p[2].z = a->z;
    p[3].x = a->x; p[3].y = b->y; p[3].z = a->z;
    p[4].x = a->x; p[4].y = a->y; p[4].z = b->z;
    p[5].x = b->x; p[5].y = a->y; p[5].z = b->z;
    p[6].x = b->x; p[6].y = b->y; p[6].z = b->z;
    p[7].x = a->x; p[7].y = b->y; p[7].z = b->z;
    mn->x = 10000.0f;
    mn->y = 10000.0f;
    mn->z = 10000.0f;
    mx->x = -10000.0f;
    mx->y = -10000.0f;
    mx->z = -10000.0f;
    q = p;
    for (i = 0; i < 8; i++) {
        gCameraTransformPoint(0, q, &o);
        if (o.x < mn->x) mn->x = o.x;
        if (o.y < mn->y) mn->y = o.y;
        if (o.z < mn->z) mn->z = o.z;
        if (o.x > mx->x) mx->x = o.x;
        if (o.y > mx->y) mx->y = o.y;
        if (o.z > mx->z) mx->z = o.z;
        q++;
    }
    return 1;
}

extern void fn_803031CC(void);
extern void fn_80302B80(int, int);
extern void fn_80303200(int, int, int, int, int);
extern void gfxSetNumChansCached(int);
extern void gfxSetChannelControlCached(int, int, int, int, int, int, int);
extern void gfxSetChannelMaterialColorCached(int, GColor);
extern void gfxSetCombinerStageCountCached(int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerOpCached(int, int);
extern void gfxSetTextureGeneratorCountCached(int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetIndirectStageCountCached(int);
extern void fn_80306B24(int);
extern void fn_80304314(int, int, int);

#if TARGET_PC
#define GXFIFO_S16 fe10_wgpipe.s16
#else
#define GXFIFO_S16 (*(volatile s16*)0xCC008000)
#endif

void discErrorBackdropDraw(s16 z, int w, int h) {
    static const GColor black = {0, 0, 0, 0xFF};
    fn_803031CC();
    fn_80302B80(9, 1);
    fn_80303200(0, 9, 1, 3, 0);
    gfxSetNumChansCached(1);
    gfxSetChannelControlCached(4, 0, 0, 0, 0, 0, 2);
    gfxSetChannelMaterialColorCached(4, black);
    gfxSetCombinerStageCountCached(1);
    gfxSetCombinerOrderCached(0, 0, 0, 4);
    gfxSetCombinerOpCached(0, 4);
    gfxSetTextureGeneratorCountCached(1);
    gfxSetTextureCoordGenCached(0, 1, 4, 0x3C);
    gfxSetIndirectStageCountCached(0);
    fn_80306B24(0);
    fn_80304314(0x80, 0, 4);
    {
    int x;
    int y;
    int my;
    int mx;
    x = w >> 1;
    y = h >> 1;
    mx = -x;
    my = -y;
    GXFIFO_S16 = mx;
    GXFIFO_S16 = my;
    GXFIFO_S16 = z;
    GXFIFO_S16 = x;
    GXFIFO_S16 = my;
    GXFIFO_S16 = z;
    GXFIFO_S16 = x;
    GXFIFO_S16 = y;
    GXFIFO_S16 = z;
    GXFIFO_S16 = mx;
    GXFIFO_S16 = y;
    GXFIFO_S16 = z;
    }
}

#if TARGET_PC
typedef struct LinkList { u8 x0; u8 pad; u8 n; u8 pad3[5]; FE10_P32(FE10_P32(GA)) items; } LinkList;   /* array of 32-bit slots */
#else
typedef struct LinkList { u8 x0; u8 pad; u8 n; u8 pad3[5]; GA** items; } LinkList;
#endif
#if TARGET_PC
typedef struct GA7C { u8 pad[0x7C]; FE10_P32(LinkList) list; } GA7C;
#else
typedef struct GA7C { u8 pad[0x7C]; LinkList* list; } GA7C;
#endif
extern void gModelMaterialsSelect(GRes48*, int, int);

#pragma use_lmw_stmw on
void gModelAttachmentChainDraw(GA* a) {
    GRes48* m;
    LinkList* l;
    int i;
    if (a->x7C == 0) {
        return;
    }
    m = gActorOwnerMeshData(a);
    l = (LinkList*)a->x7C;
    if (!(l->x0 & 1)) {
        gModelMaterialsSelect(m, 0x200, 0);
    }
    for (i = 0; i < l->n; i++) {
        GA* c = l->items[i];
        if (m->x3C != 0 && gParticleFirstPartDraw(c, 1) == 0) {
            gModelLayerDraw(c, 1);
        }
        if (m->x40 != 0 && gParticleFirstPartDraw(c, 2) == 0) {
            gModelLayerDraw(c, 2);
        }
        if (m->x44 != 0 && gParticleFirstPartDraw(c, 3) == 0) {
            gModelLayerDraw(c, 3);
        }
        if (a->x54 != 0) {
            gParticleSystemDrawIfPresent(c);
        }
    }
    gModelMaterialsSelect(m, 0, 4);
}
#pragma use_lmw_stmw off

extern u8* gSceneCaptureBufferGet(void);
extern int fn_8030585C(int, int, int, int, int);
extern int gSceneCaptureBufferSize(void);
#if TARGET_PC
FE10_PROTO void fn_80304C74(fe10_rgba, u32);
#else
extern void fn_80304C74(GColor*, u32);
#endif
extern void screenRectCopyToTexture(int, int, int, int, int, int, void*, int, u8);
extern u32 gfxClearColourGet(void);

static inline void setClear(u32 v) {
    GColor c;
    c.a = v;
    c.r = v >> 24;
    c.g = v >> 16;
    c.b = v >> 8;
#if TARGET_PC
    fn_80304C74(*(fe10_rgba*)&c, 0xFFFFFF);
#else
    fn_80304C74(&c, 0xFFFFFF);
#endif
}

int gSceneCaptureScreen(void);
