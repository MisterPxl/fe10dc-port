#include "game/names.h"
/* Round 21 draft of scriptPastMapCamera, level `other`, now COMPLETE (the r20 file lacked the
   camera look-at block). What differs from the original: three `frsp`
   instructions (105 vs 108 instructions in scriptPastMapCamera). The original copies the
   saved point to cam+0x44 and then stores frsp(x), frsp(y), frsp(z) to
   cam+0x38; this compiler drops the float->double->float round trip for every
   spelling tried (double parameters, long double, a double-returning inline,
   opt_propagation off, a double temporary struct). frsp of a single-precision
   value is the identity, so behaviour is the same. */
/* Event commands not reached in fn_800D7D74.cpp: map camera save and restore,
 * rescue/drop/child-send, hide point, tile highlight and post effect colour. */
#include "game/rK_800CF8BC/types.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif

struct UColor {
    u8 r, g, b, a;
};
struct Mtx34 {
    f32 m[12];
};
struct Cam {
    u8 pad0[4];
    f32 x4, x8, xC;
    f32 x10, x14;
    u8 pad18[0x20];
    Vec v38;
    Vec v44;
};
struct SavedCam {
    u8 valid;
    u8 pad1[3];
    f32 x4, x8, xC;
    Vec v;
    s16 tx;
    s16 ty;
};
struct CurData {
    u8 pad[0x93C];
    f32 x;
    f32 y;
};
#if TARGET_PC
struct UX {
    u8 pad0[0x28];
    u8 o28[0x9C];
    s16 xC4;
    u8 padC6[0x32];
    FE10_P32(UX) rescue;  /* 0xF8 */
    u8 padFC[6];
    s8 x;        /* 0x102 */
    s8 y;        /* 0x103 */
    u8 pad104[8];
    u32 fl;      /* 0x10C */
    u8 pad110[0x3F0 - 0x110];
};
#else
struct UX {
    u8 pad0[0x28];
    u8 o28[0x9C];
    s16 xC4;
    u8 padC6[0x32];
    UX* rescue;  /* 0xF8 */
    u8 padFC[6];
    s8 x;        /* 0x102 */
    s8 y;        /* 0x103 */
    u8 pad104[8];
    u32 fl;      /* 0x10C */
    u8 pad110[0x3F0 - 0x110];
};
#endif
#if TARGET_PC
struct MData {
    u8 pad[0x18];
    u32 flags;
    Vec pos;
    u8 pad28[0x40];
    Mtx34 m68;
    u8 pad98[0xC];
    FE10_P32(UX) xA4;
    int xA8;
    int xAC;
};
#else
struct MData {
    u8 pad[0x18];
    u32 flags;
    Vec pos;
    u8 pad28[0x40];
    Mtx34 m68;
    u8 pad98[0xC];
    UX* xA4;
    int xA8;
    int xAC;
};
#endif
#if TARGET_PC
struct MProc {
    u8 pad[0x30];
    FE10_P32(MData) d;
};
#else
struct MProc {
    u8 pad[0x30];
    MData* d;
};
#endif
struct XForm {
    u8 pad[0xD4];
    f32 xD4;
    f32 xD8;
};
struct HideArg {
    f32 x, y, z;
};
struct HideProc {
    u8 pad[0x30];
    s16 x;
    s16 y;
};
struct TileFx {
    u8 pad[0x30];
    s16 x;       /* 0x30 */
    s16 y;       /* 0x32 */
    u8 r, g, b, a; /* 0x34 */
    int t;       /* 0x38 */
    u8 on;       /* 0x3C */
    u8 pad3D[3];
    f32 h[4];    /* 0x40 */
};
#if TARGET_PC
struct Pair {
    u8 pad[0x54];
    FE10_P32(UX) a;
    FE10_P32(UX) b;
    FE10_P32(UX) c;
};
#else
struct Pair {
    u8 pad[0x54];
    UX* a;
    UX* b;
    UX* c;
};
#endif
struct PostD {
    u8 pad[0x2B];
    UColor c;
};
#if TARGET_PC
struct PostObj {
    u8 pad[0x30];
    FE10_P32(PostD) d;
};
#else
struct PostObj {
    u8 pad[0x30];
    PostD* d;
};
#endif

extern SavedCam lbl_803E8F78;
extern CurData lbl_803CAB38;
extern u32 lbl_804CB700;
extern UX* lbl_804CB810;
extern u8 lbl_803EC898[];
extern u8 lbl_80384030[];
extern u8 lbl_80384188[];
extern u8 lbl_803841E8[];
extern u8 lbl_80384200[];

extern "C" {
Cam* cameraGetActive();
void cameraSnapDistance(Cam*, f32);
void mapCursorSetTilePos(CurData*, f32, f32);
void nodeTableFirstResultForScript(void*, void*, void*);
void nodeDestroy(void*);
void nodeUnblock(void*);
PostObj* postEffectFindByTagNumber(u16);
XForm* gCameraGetActive(MProc*);
void effectSetPositionFromVec(MProc*, const Vec*);
void effectSetAngleYOrRandom(MProc*, f32);
int unitIsScriptMovable(UX*);
void* gActorBoneAt(void*, int);
void gActorBoneSocketWorldPlace(void*, int, Mtx34*);
void gAnimNodeAncestorRotationInverse(void*, Mtx34*);
void fn_80312378(const Mtx34*, const Mtx34*, Mtx34*);
void fn_80312344(const Mtx34*, Mtx34*);
int unitBoneWorldPosition(UX*, int, Vec*);
f32 lerpFloat(f32, f32, f32, f32);
f32 lerpPingPongFloat(int, int, f32, f32);
f32 mapGridCornerHeightChecked(void*, s8, s8, int);
void gCameraRenderCommandAppend(int, void*, void*);
extern u8 scriptPointMarkerDraw[];
void fn_803031CC();
void fn_80302B80(int, int);
void fn_80303200(int, int, int, int, int);
void gfxSetNumChansCached(int);
void gfxSetChannelControlCached(int, int, int, int, int, int, int);
void gfxSetCombinerStageCountCached(int);
void gfxSetCombinerOpCached(int, int);
void gfxSetCombinerOrderCached(int, int, int, int);
void gfxSetTextureGeneratorCountCached(int);
void gfxSetTextureCoordGenCached(int, int, int, int);
void gfxSetCullModeCached(int);
void fn_803128AC(Mtx34*, f32, f32, f32);
Mtx34* sharedCameraViewMtx();
void fn_80307E48(Mtx34*, int);
void gfxSetCurrentMatrixCached(int);
void gfxSetBlendModeCached(int, int, int, int);
void fn_80304314(int, int, int);
void gSceneDrawPassSet(int);
f32 unitHeadingToUnit(UX*, UX*);
void unitLinkCarryPair(UX*, UX*);
void unitMapPositionRefresh(UX*);
void mapUnitsAndFogRefresh(void*);
void* procFindByScript(void*);
void* procTutEventFind();
void* eventParentGet();
void* procCreate(void*, void*);
void* muRescueSpawnAlt(UX*, UX*, void*);
void unitFindDropTile(UX*, s8*, s8*);
void unitDropCarriedPartner(UX*, int, int, int);
void muThrowSpawn(UX*, int, int, int, int, void*);
void unitModelSetHeadingFromDir(UX*, u8);
void muDropSpawn(UX*, UX*, int, int, void*);
void* muSendSpawn(UX*, UX*, UX*, void*);

static inline UX* unitGet(u8 id) {
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
static inline void* Get30() {
    void* p = procFindByScript(lbl_80384030);
    if (p) {
        return p;
    }
    {
        void* q = procTutEventFind();
        if (!q) {
            q = eventParentGet();
        }
        return procCreate(lbl_80384030, q);
    }
}
void effectFollowUnitBoneStep(MProc* p);

void effectFollowCameraStep(MProc* p);

void scriptPointProcUpdate(TileFx* p);

int scriptPointHideMatch(HideProc* p, HideArg* a);

int scriptHidePoint(int x, int y);

int scriptUnitRescue(int ia, int ib);


static inline int dirX(u8 d) {
    switch (d) {
    case 1:
        return -1;
    case 2:
        return 1;
    }
    return 0;
}
static inline int dirY(u8 d) {
    switch (d) {
    case 4:
        return 1;
    case 8:
        return -1;
    }
    return 0;
}

#pragma use_lmw_stmw on

int scriptUnitDropOff(int id, int dir);

#pragma use_lmw_stmw off

int scriptUnitChildSend(int ia, int ib);

int scriptPostEffectColor(int id, u8 r, u8 g, u8 b);

}

#pragma use_lmw_stmw off
/* ---- from rK_800CF8BC/wip/fn_800DC770.cpp ---- */
extern "C" {
/* Near misses from fn_800DC770.cpp. Same declarations as that file.
 * scriptCopyMapCamera (CopyMapCamera): 5 words, f0/f2 colouring of two float loads.
 * scriptPastMapCamera (PastMapCamera), scriptInstantPastMapCamera (InstantPastMapCamera): the look-at
 *   copy wants `lfs f1; frsp f3,f1; stfs f1,0x44; stfs f3,0x38`. No spelling tried
 *   emits the frsp, so they are 12 bytes short. camSet below is empty on purpose:
 *   its body was being varied by script.
 * scriptPointMarkerDraw: 44 words, only the FIFO base: lis 0xCC01 should be r6 above the
 *   four colour bytes, but it lands in r5 and the alpha byte takes r6. */
#if TARGET_PC
#define WGF fe10_wgpipe.f32
#else
#define WGF (*(volatile f32*)0xCC008000)
#endif
#if TARGET_PC
#define WGB fe10_wgpipe.u8
#else
#define WGB (*(volatile u8*)0xCC008000)
#endif


/* Look-at: the point goes to +0x44 and, through a double-typed path, to +0x38. */
static inline void vset(Vec* d, f64 x, f64 y, f64 z) { d->x = x; d->y = y; d->z = z; }
static inline void camLook(Cam* c, const Vec& v) {
    c->v44 = v;
    vset(&c->v38, v.x, v.y, v.z);
}

#define RESTORE_A(c, s)                     \
    c->x4 = s->x4;                          \
    c->x10 = c->x4;                         \
    c->x8 = s->x8;                          \
    c->x14 = c->x8;                         \
    cameraSnapDistance(c, s->xC);                  \
    {                                       \
        Vec t = s->v;                       \
        camLook(c, t);                      \
    }                                       \
    mapCursorSetTilePos(&lbl_803CAB38, s->tx, s->ty);

static inline void restoreB(Cam* c, SavedCam* s) {
    c->x4 = s->x4;
    c->x8 = s->x8;
    c->xC = s->xC;
    {
        Vec t = s->v;
        c->v44 = t;
    }
    mapCursorSetTilePos(&lbl_803CAB38, s->tx, s->ty);
}

int scriptPastMapCamera() {
    if (lbl_804CB700 & 0x8001) {
        if (lbl_803E8F78.valid) {
            Cam* c = cameraGetActive();
            if (c) {
                SavedCam* s = &lbl_803E8F78;
                RESTORE_A(c, s)
            }
        }
    } else {
        if (lbl_803E8F78.valid) {
            Cam* c = cameraGetActive();
            if (c) {
                restoreB(c, &lbl_803E8F78);
            }
        }
    }
    return 1;
}

static inline void pos3(f32 x, f32 y, f32 z) {
    WGF = x;
    WGF = y;
    WGF = z;
}
static inline void col4(TileFx* p) {}
}
