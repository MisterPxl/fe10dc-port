#include "game/names.h"
/* Event commands not reached in fn_800D7D74.cpp: map camera save and restore,
 * rescue/drop/child-send, hide point, tile highlight and post effect colour. */
#include "game/rK_800CF8BC/types.h"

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

void effectFollowUnitBoneStep(MProc* p) {
    /*P*/
    u8* o;
    u32 has;
    UX* u;
    void* n;
    int k;
/*E*/
    MData* d = p->d;
    u = d->xA4;
    k = d->xA8;
    has = (u32)(-d->xAC | d->xAC) >> 31;
    if (u && unitIsScriptMovable(u)) {
        if (has) {
            Mtx34 a;
            Mtx34 b;
            o = u->o28;
            n = gActorBoneAt(o, k);
            gActorBoneSocketWorldPlace(o, k, &a);
            gAnimNodeAncestorRotationInverse(n, &b);
            fn_80312378(&a, &b, &a);
            fn_80312344(&a, &p->d->m68);
            p->d->flags |= 0x10000;
        } else {
            Vec v;
            if (unitBoneWorldPosition(u, k, &v)) {
                Vec t = v;
                effectSetPositionFromVec(p, &t);
            }
            effectSetAngleYOrRandom(p, 0.015625f * u->xC4);
        }
    }
}

void effectFollowCameraStep(MProc* p) {
    XForm* x = gCameraGetActive(p);
    Vec t = p->d->pos;
    t.x = x->xD4;
    t.y = x->xD8;
    {
        Vec a = t;
        effectSetPositionFromVec(p, &a);
    }
}

void scriptPointProcUpdate(TileFx* p) {
    int t = p->t + 1;
    u8 on = p->on;
    p->t = t;
    if (on) {
        int a = lerpFloat(0.0f, 96.0f, 60.0f, t);
        p->a = a;
        if (p->t >= 0x3C) {
            p->on = 0;
        }
    } else {
        p->t = t % 0x78;
        {
            int a = lerpPingPongFloat(0x78, p->t, 32.0f, 96.0f);
            p->a = a;
        }
    }
    p->h[0] = mapGridCornerHeightChecked(lbl_803EC898, p->x, p->y, 0);
    p->h[1] = mapGridCornerHeightChecked(lbl_803EC898, p->x, p->y, 1);
    p->h[2] = mapGridCornerHeightChecked(lbl_803EC898, p->x, p->y, 2);
    p->h[3] = mapGridCornerHeightChecked(lbl_803EC898, p->x, p->y, 3);
    gCameraRenderCommandAppend(3, scriptPointMarkerDraw, p);
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* lbl_80366600: class name of lbl_80384188; the TU's .rodata has it ahead of
 * scriptHidePoint's constants. */
extern const char lbl_80366600[10];
const char lbl_80366600[10] = "PointProc";
#endif

int scriptPointHideMatch(HideProc* p, HideArg* a) {
    if (a->x < 0.0f || ((f32)p->x == a->x && (f32)p->y == a->y)) {
        if (a->z < 0.0f) {
            nodeDestroy(p);
        } else {
            nodeUnblock(p);
        }
    }
    return 0;
}

int scriptHidePoint(int x, int y) {
    HideArg a = {(f32)x, (f32)y, 1.0f};
    if (lbl_804CB700 & 0x8001) {
        a.z = -1.0f;
    }
    nodeTableFirstResultForScript(lbl_80384188, scriptPointHideMatch, &a);
    return 0;
}

int scriptUnitRescue(int ia, int ib) {
    UX* a = unitGet(ia);
    UX* b = unitGet(ib);
    if (!a || !unitIsScriptMovable(a) || (a->fl & 6)) {
        return 0;
    }
    if (!b || !unitIsScriptMovable(b) || (b->fl & 6)) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        int f = unitHeadingToUnit(a, b);
        a->xC4 = 64.0f * f;
        unitLinkCarryPair(a, b);
        unitMapPositionRefresh(b);
        mapUnitsAndFogRefresh(lbl_803EC898);
    } else {
        Pair* q = (Pair*)procCreate(lbl_803841E8, muRescueSpawnAlt(a, b, Get30()));
        q->a = a;
        q->b = b;
    }
    return 1;
}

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
int scriptUnitDropOff(int id, int dir) {
    UX* u = unitGet(id);
    UX* r;
    if (!u || !unitIsScriptMovable(u) || !(u->fl & 2)) {
        return 0;
    }
    r = u->rescue;
    if (dir < 0) {
        s8 x;
        s8 y;
        unitFindDropTile(u, &x, &y);
        unitDropCarriedPartner(u, x, (s8)*(u8*)&y, 0);
        if (lbl_804CB700 & 0x8001) {
            unitMapPositionRefresh(r);
        } else {
            muThrowSpawn(r, r->x, r->y, x, y, Get30());
        }
    } else {
        int nx = (s8)(*(u8*)&u->x + dirX(dir));
        int ny = (s8)(*(u8*)&u->y + dirY(dir));
        unitDropCarriedPartner(u, nx, ny, 0);
        if (lbl_804CB700 & 0x8001) {
            unitModelSetHeadingFromDir(u, dir);
            unitModelSetHeadingFromDir(r, dir);
            unitMapPositionRefresh(r);
        } else {
            muDropSpawn(u, r, nx, ny, Get30());
        }
    }
    mapUnitsAndFogRefresh(lbl_803EC898);
    return 1;
}
#pragma use_lmw_stmw off

int scriptUnitChildSend(int ia, int ib) {
    UX* a = unitGet(ia);
    UX* b = unitGet(ib);
    UX* c;
    if (!a || !unitIsScriptMovable(a) || !(a->fl & 2)) {
        return 0;
    }
    if (!b || !unitIsScriptMovable(b) || (b->fl & 6)) {
        return 0;
    }
    c = a->rescue;
    unitDropCarriedPartner(a, a->x, (s8)*(u8*)&a->y, 0);
    if (lbl_804CB700 & 0x8001) {
        int f = unitHeadingToUnit(a, b);
        a->xC4 = 64.0f * f;
        unitLinkCarryPair(b, c);
        mapUnitsAndFogRefresh(lbl_803EC898);
    } else {
        Pair* q = (Pair*)procCreate(lbl_80384200, muSendSpawn(a, b, c, Get30()));
        q->a = a;
        q->b = b;
        q->c = c;
    }
    return 1;
}

int scriptPostEffectColor(int id, u8 r, u8 g, u8 b) {
    PostObj* o = postEffectFindByTagNumber((u16)id);
    if (o) {
        UColor c = {r, g, b, 0xFF};
        PostD* d = o->d;
        UColor t = c;
        d->c.r = t.r;
        d->c.g = t.g;
        d->c.b = t.b;
        d->c.a = t.a;
        return 1;
    }
    return 0;
}
}
