#include "game/names.h"
/* Round 23 (r23b), exact: sheetCacheRelease. From equiv/fn_800C7A98.cpp with the `sDel[i] = 2;` store moved one statement
   later (found by a statement-move search). Check with --symbol-map sheetCacheRelease.symbols.json (copy of faceSystemInit's). */
/* Round 20, functionally equal (check_regs.py: regs): sheetCacheRelease. Self-contained: fn_800C725C.cpp with its exported bodies removed plus the function.
   Uses the four pooled file statics of fn_800C7850.cpp (same translation unit in the original; base ...bss.0 = lbl_803E7200,
   check_regs.py cannot verify that one reference, check_func.py --symbol-map ../fn_800C7850.symbols.json does). */
/* symcheck: (a) block 3: temporaries in other volatile registers, both sthx stores equal; leftover r3 at blr of a void function (clean with --ret=none). */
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


#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800C7850.cpp ---- */
/* The face cache at lbl_803E7200 is four file statics in the original (one pooled .bss base, per-array addi):
   res +0x00, key +0x20, del +0x40, ref +0x50. */
#if TARGET_PC
/* host: the face cache itself (lbl_803E7200, FaceCache in the other files: 32-bit slots) */
#define sRes ((ptr32<void>*)((u8*)&lbl_803E7200))
#define sKey ((ptr32<void>*)((u8*)&lbl_803E7200 + 0x20))
#define sDel ((s16*)((u8*)&lbl_803E7200 + 0x40))
#define sRef ((s16*)((u8*)&lbl_803E7200 + 0x50))
#else
static void* sRes[8];
static void* sKey[8];
static s16 sDel[8];
static s16 sRef[8];
#endif
extern "C" {
void sheetCacheRelease(void* name) {
    void* k = faceIdDummy(name);
    for (int i = 0; i < 8; i++) {
        if (k == sKey[i]) {
            sRef[i]--;
            sDel[i] = 2;
            return;
        }
    }
}
}
