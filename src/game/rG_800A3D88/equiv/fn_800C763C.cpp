#include "game/names.h"
/* faceBrightProcInit: functionally equal (regs, 9 of 17 words differ in registers only). Helpers from fn_800C725C.cpp (exported bodies removed), body from wip/fn_800C7850.cpp. */
#include "game/rG_800A3D88/types.h"

// Face fade processes and the shared face resource cache (lbl_803E7200).

#pragma auto_inline off

extern "C" {

extern u8 lbl_803828B0[];
extern u8 lbl_803828D0[];
extern u8 lbl_803828F8[];
extern u8 lbl_80382918[];
extern void* lbl_803E50D0[8];
extern u32 lbl_804CB700;
extern const f32 lbl_804CD560;
extern const f32 lbl_804CD588;

f32 easeValue(int, f32, f32, f32, f32);
void nodeUnblock(void*);
void* procCreate(void*, void*);
void* spriteCreateActive(void*, void*);
void nodeDestroy(void*);
void facePathForSheet(void*, char*);
void tplRelease(void*);
void* faceIdDummy(void*);
void tplLoadAndBindFlags(void*, char*, int);
void faceFilePreloadForKey(void*, u16);
void faceImageNameBuild(void*);

struct FaceX {
    u8 pad[0x40];
    u8 id;
    u8 m41;
    u8 m42;
};

struct FadeP {
    u8 pad[0x60];
    int idx;
    int n;
    int t;
    int from;
};
void faceFadeInUpdate(FadeP* p);

FadeP* faceFadeInStart(int idx, int n, void* parent);

void faceFadeOutInit(FadeP* p);

void faceFadeOutUpdate(FadeP* p);


static inline void FaceFree(FaceX* f) {
    if (f != NULL) {
        void** s = &lbl_803E50D0[f->id];
        if (*s != NULL) {
            nodeDestroy(*s);
        }
        *s = NULL;
    }
}
void faceFadeReleaseHook(FadeP* p);

FadeP* faceFadeOutStart(int idx, int n, void* parent);


struct DimP {
    u8 pad[0x30];
    int idx;
    int t;
    int n;
    int from;
    int to;
    int mode;
};
void faceBrightProcUpdate(DimP* p);

DimP* faceBrightSpawn(int idx, int to, int n, void* parent);


/* Face resource cache: up to 8 loaded faces */
#if TARGET_PC
struct FaceCache {
    FE10_P32(void) res[8];
    FE10_P32(void) key[8];
    s16 del[8];
    s16 ref[8];
};
#else
struct FaceCache {
    void* res[8];
    void* key[8];
    s16 del[8];
    s16 ref[8];
};
#endif

extern FaceCache lbl_803E7200;


#pragma push
#pragma use_lmw_stmw on

#pragma pop

void heapReleaseHookNop();

void facePreloadForId(void* name, int f);

void faceFileIsReadyForId(void* name);


/* lbl_804CB6D4: pad/input state object */
struct PadS {
    u8 pad[0x30];
    u8 m30;
    u8 pad31;
    u16 m32;
};

extern PadS* lbl_804CB6D4;
u32 fadeOverlayIsRunning();

BOOL scriptFadeIsBlackHolding();

BOOL scriptFadeIsWhiteHolding();

u16 fadeOverlayGetStateBits();

u8 fadeOverlayGetKind();


} // extern "C"


/* ---- from rG_800A3D88/wip/fn_800C7850.cpp ---- */
extern "C" {
// faceBrightProcInit 7/17 (r4/r5/r6 colours). faceSystemInit size 0x9C vs 0xAC: loop unrolled over per-array base registers r5..r9.
// sheetCacheAge 36/40 and sheetCacheAcquire 50/59: need stmw and per-array induction pointers; structure right, registers not.
void faceBrightProcInit(DimP* p) {
    FaceX* f = (FaceX*)lbl_803E50D0[p->idx];
    p->t = 0;
    int v = f->m41;
    p->from = v;
    if (v < p->to) {
        p->mode = 0;
        return;
    }
    p->mode = 4;
}
}
