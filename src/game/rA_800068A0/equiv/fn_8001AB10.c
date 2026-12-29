#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. gSceneCaptureScreen: (a) stale r5 before fn_80304C74 (reads r3, r4). See
   docs/SCHED_REVIEW.md. */
/* Round 20, functionally equal (check_regs.py: sched): gSceneCaptureScreen. Self-contained. fn_80017D6C.c with exported bodies removed plus the draft from wip/fn_8001AB10.c. Moved (harmless): the four byte stores that unpack the colour word into a stack GXColor and the argument setup (subi r4, addi r3) between them are interleaved differently. */
#include "game/rA_800068A0/types.h"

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

typedef struct GAnimState {
    u8 pad[0x30];
    GAnimInfo* info;
    GChan* chans;
} GAnimState;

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

extern void sceneCallbackRegister(int, u8, void*, void*);
extern void gParticleSystemDraw(GA*);

#pragma push
#pragma auto_inline off

void gParticleSystemQueueDraw(GA* a);

void gParticleSystemDrawIfPresent(GA* a);

#pragma pop

void gParticleEmittersSetTime(GA* a, f32 v);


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
void gParticleSystemFastForward(GA* a);


typedef struct GReloc {
    u32 a, b;
} GReloc;

typedef struct GMatSet {
    u8 pad[0x34];
    u8* entries;
    u8 pad38[0x48 - 0x38];
    GReloc* reloc;
    u8 pad4C[0x54 - 0x4C];
    u16 count;
} GMatSet;

extern u32 fileTableGetFlags(void*);
extern GMatSet* residentFileLoadLinkedFlags(void*, int);
extern void materialNodeFinalize(void*);
extern void gModelMaterialCaptureBuffersReserve(GMatSet*);
GMatSet* gModelResourceOpen(void* id);

GMatSet* gModelResourceOpenMode(void* id, int f);


typedef struct GRes48 {
    u8 pad[0x3C];
    void* x3C;
    void* x40;
    void* x44;
} GRes48;

extern GRes48* gActorOwnerMeshData(GA*);
extern void gModelOpaqueLayerCallback(GA*);
extern void gModelTranslucentLayerCallback(GA*);
extern void gModelOverlayLayerCallback(GA*);
void gModelQueueLayers(GA* a);


extern void gModelAttachmentChainDraw(GA*);
extern void gModelFlatGreyLayerDraw(GA*);
extern void gModelFlatGreyOverlayDraw(GA*);
extern int gParticleFirstPartDraw(GA*, int);
extern void gModelLayerDraw(GA*, int);
extern void gModelLayerDrawByMode(int, GA*);
void gModelQueueAttachmentDraw(GA* a);

void gModelFlatGreyLayerDraw(GA* a);

void gModelFlatGreyLayerQueue(GA* a);

void gModelFlatGreyOverlayDraw(GA* a);

void gModelFlatGreyOverlayQueue(GA* a);

asm void gqrSetSix(u32 x);

asm void gqrSetSeven(u32 x);

f32 fixedS8ToFloat(s8 x);

int floatToFixedS8(f32 x);

int floatToFixedS16(f32 x);


typedef struct FVec { f32 x, y, z; } FVec;
typedef struct SVec { s16 x, y, z; } SVec;

static inline f32 fx2f(s16 v) { return 0.0078125f * v; }
void fixedS16TripleToFloat(FVec* o, const SVec* s);


typedef unsigned long long u64;
typedef union U { struct { s16 x, y, z; } s; u64 v; } U;
typedef struct S6 { s16 x, y, z; } S6;
static inline s16 f2fx(f32 v) { return 128.0f * v; }
S6 floatTripleToFixedS16(const FVec* p);


extern int lbl_804CB0A8;
extern int lbl_804CB0AC;
extern int lbl_804CB0B0;
extern void heapFreeAligned(int);
extern int heapAllocAligned(int, int);
extern void DCFlushRange(int, int);

void gSceneCaptureBufferReserve(int size);

extern void gCameraTransformPoint(int, FVec*, FVec*);
int boxProjectScreenBounds(const FVec* a, const FVec* b, FVec* mn, FVec* mx);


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

#define GXFIFO_S16 (*(volatile s16*)0xCC008000)

void discErrorBackdropDraw(s16 z, int w, int h);


typedef struct LinkList { u8 x0; u8 pad; u8 n; u8 pad3[5]; GA** items; } LinkList;
typedef struct GA7C { u8 pad[0x7C]; LinkList* list; } GA7C;
extern void gModelMaterialsSelect(GRes48*, int, int);

#pragma use_lmw_stmw on

void gModelAttachmentChainDraw(GA* a);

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

#pragma use_lmw_stmw off
/* ---- from rA_800068A0/wip/fn_8001AB10.c ---- */
/* gSceneCaptureScreen: near miss, 8 of 72 words differ. Depends on types and helpers from ../fn_80017D6C.c; goes there in address order. */
int gSceneCaptureScreen(void) {
    u8* buf = gSceneCaptureBufferGet();
    u8* p = buf + fn_8030585C(0x130, 0xE0, 6, 0, 0);
    if (buf == 0) {
        return 0;
    }
    {
        int sz = fn_8030585C(0x130, 0xE0, 6, 0, 0);
        sz += fn_8030585C(0x260, 0x1C0, 6, 0, 0);
        if (sz > gSceneCaptureBufferSize()) {
            return 0;
        }
    }
    {
        u32 z = 0;
#if TARGET_PC
        fn_80304C74(*(fe10_rgba*)&z, 0xFFFFFF);
#else
        fn_80304C74((GColor*)&z, 0xFFFFFF);
#endif
    }
    screenRectCopyToTexture(0, 0, 0x260, 0x1C0, -1, -1, p, 6, 1);
    setClear(gfxClearColourGet());
    return 1;
}