#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif


#if TARGET_PC
/* host: Wii layout (pool allocated with Wii sizes in unitAnimSystemInit): 32-bit slots, P(x) = pointer */
typedef struct PoolNode {   /* FE10_PROTO: host-only declaration */
    u32 a;              /* 0x00 next */
    u32 b;              /* 0x04 prev */
    u8 timer;           /* 0x08 */
    u8 pad9;
    s16 id;             /* 0x0A */
    s16 x;              /* 0x0C */
    s16 y;              /* 0x0E */
} PoolNode;
typedef struct ObjPair {   /* FE10_PROTO: host-only declaration */
    u32 a;            /* 0x00 nodes */
    u32 b;            /* 0x04 free list (u32 slots) */
    u32 cur;          /* 0x08 */
    u32 head;         /* 0x0C */
    u32 tail;         /* 0x10 */
    s32 used;         /* 0x14 */
    s32 count;        /* 0x18 */
} ObjPair;
#define PN(v) ((PoolNode*)fe10_p32(v))
#define PS(v) ((u32*)fe10_p32(v))
#define PC(p) fe10_c32((const void*)(p))
#else
typedef struct PoolNode {
    struct PoolNode* a; /* 0x00 next */
    struct PoolNode* b; /* 0x04 prev */
    u8 timer;           /* 0x08 */
    u8 pad9;
    s16 id;             /* 0x0A */
    s16 x;              /* 0x0C */
    s16 y;              /* 0x0E */
} PoolNode;

/* Fixed-size node pool: node array, free list, cursor. */
typedef struct ObjPair {
    PoolNode* a;      /* 0x00 nodes */
    PoolNode** b;     /* 0x04 free list */
    PoolNode** cur;   /* 0x08 */
    PoolNode* head;   /* 0x0C */
    PoolNode* tail;   /* 0x10 */
    s32 used;         /* 0x14 */
    s32 count;        /* 0x18 */
} ObjPair;
#endif

extern void mapSplatColourAt(GXColor c, f32 x, f32 y, int z);
extern void unitsStopModelsAllArmies(void);
extern void heapFreeAligned(void*);
extern void gameHeapFree(void*);
extern void sheetHandleRelease(void*);
extern void* lbl_804CB730;
extern void* lbl_804CB734;
extern void* lbl_804CB738;
extern ObjPair* lbl_804CB748;
extern u8 lbl_804CB743;
extern GXColor lbl_804CB744;
extern void screenCopyToTexture(int, int, int, int, void*);
extern void textureRectBlurDraw(f32, int, int, int, int, u8, void*, void*);
extern u8 lbl_804CB740;
extern f32 lbl_803E8FD8[3];
extern f32 lbl_803E8FE4[3];
extern u8 lbl_803CAB38[];
extern void matrixGetTranslation(void*, Vec*);
extern void fn_80313460(Vec*, Vec*, Vec*);
extern void gAnimClockAdvance(void*);
#if TARGET_PC
extern FE10_PROTO f32 animTimeScaleGet(void);   /* frame step of all model animations (normally 1) */
extern FE10_PROTO void animTimeScaleSet(f32);
#ifdef __cplusplus
extern "C"
#endif
FE10_PROTO f32 fe10_map_idle_step(int kind);  /* port/rvl-extra/gameplay.cpp */
#endif
extern void gActorPoseUpdate(void*);
extern u64 savedTimestampGetStub(u64);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxStateLoadTexture(void*, u16);
extern void gfxSetAlphaScale(u8);
extern void gfxDrawBegin(int);
#if TARGET_PC
extern FE10_PROTO void drawStateCallbackSet(const void *, const void *);
#else
extern void drawStateCallbackSet(void*, int);
#endif
extern void gfxDrawEnd(void);
extern void gfxResetState(void);
#if TARGET_PC
extern FE10_PROTO void gCameraSetScissorBox(void *, u16, u16, u16, u16);
#else
extern void gCameraSetScissorBox(int, u16, u16, u16, u16);
#endif
extern void gCameraSetScreenSpace(void*);
#if TARGET_PC
extern FE10_PROTO void gCameraResetScreenRect(void *);
extern FE10_PROTO void sceneCallbackRegister(void*, int, void*, int);   /* (int, int, void*, void*) in the definition: same registers */
#else
extern void gCameraResetScreenRect(int);
extern void sceneCallbackRegister(void*, int, void*, int);
#endif
typedef struct MapState {
    u8 pad0[0xB4];
    u32 flags; /* 0xB4 */
} MapState;
extern void minimapPaneRender(void);
#if TARGET_PC && defined(__cplusplus)
typedef struct AnimState {   /* FE10_PROTO: host-only declaration;  Wii layout: 32-bit pointer slots */
    u8 pad0[0x3C];
    FE10_P32(void) unk3C; /* 0x3C */
    FE10_P32(void) unk40; /* 0x40 */
    FE10_P32(void) unk44; /* 0x44 */
} AnimState;
#else
typedef struct AnimState {
    u8 pad0[0x3C];
    void* unk3C; /* 0x3C */
    void* unk40; /* 0x40 */
    void* unk44; /* 0x44 */
} AnimState;
#endif
extern void gModelFlatGreyOverlayQueue(void*);
#if TARGET_PC && defined(__cplusplus)
typedef struct GameFlags {   /* FE10_PROTO: host-only declaration;  clang allocates bit-fields from the LSB, MWCC from the MSB: reversed */
    u32 rest : 25;
    u32 b6 : 1; /* 0x02000000 */
    u32 b26 : 1;
    u32 b27 : 1;
    u32 b28 : 1;
    u32 b29 : 1;
    u32 b30 : 1;
    u32 b31 : 1;
} GameFlags;
#else
typedef struct GameFlags {
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 b26 : 1;
    u32 b6 : 1; /* 0x02000000 */
    u32 rest : 25;
} GameFlags;
#endif
#if TARGET_PC && defined(__cplusplus)
typedef struct ModelHdr {   /* FE10_PROTO: host-only declaration;  clang allocates bit-fields from the LSB, MWCC from the MSB: reversed */
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 hi : 26;
} ModelHdr;
#else
typedef struct ModelHdr {
    u32 hi : 26;
    u32 b5 : 1;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
} ModelHdr;
#endif
typedef struct AnimInfo {
    u8 pad0[0x10];
    s32 unk10; /* 0x10 */
} AnimInfo;
extern void* gameDataSettingsPtr(void*);
extern u8 lbl_804CB73C;
extern void unitMarkerOverlayRender(void);
extern AnimInfo* gActorOwnerClip(void*);
extern void gAnimSetTime(void*, f32);
extern int gActorHasEventId(void*, int);
#if TARGET_PC
extern FE10_PROTO void mapCursorSetTilePos(void*, f32, f32);
#else
extern void* mapCursorSetTilePos(void*, f32, f32);
#endif
extern void cameraSnapFocusToTarget(void*);
extern f32 angleBetween(f32, f32, f32, f32);
#if TARGET_PC && defined(__cplusplus)   /* process: Wii layout */
typedef struct MUProc {   /* FE10_PROTO: host-only declaration */
    u8 pad0[0x18];
    u32 unk18;       /* 0x18 */
    u8 pad1C[0x14];
    FE10_P32(MapUnit) unit;   /* 0x30 */
    s32 unk34;       /* 0x34 */
    s32 unk38;       /* 0x38 */
    u8 pad3C[4];
    u16 flags40;     /* 0x40 */
} MUProc;
#else
typedef struct MUProc {
    u8 pad0[0x18];
    u32 unk18;       /* 0x18 */
    u8 pad1C[0x14];
    MapUnit* unit;   /* 0x30 */
    s32 unk34;       /* 0x34 */
    s32 unk38;       /* 0x38 */
    u8 pad3C[4];
    u16 flags40;     /* 0x40 */
} MUProc;
#endif
extern void unitShadowBlobDraw(void);
extern s16 floatToFixedS16(f32);
extern void gActorBlendDelete(void*);
extern void nodeUnblock(void*);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, s32, s32, u16, void *);
#else
extern void unitAnimRecordStart(MapUnit*, s32, s32, u16, u32);
#endif
extern void streamWriteU16(void*, u16);
extern void streamWriteU8(void*, int);
extern s16 streamReadU16Be(void*);
extern void streamReadU8(void*);
extern void gModelQueueLayers(void*);
extern void gActorSetAltAlpha(void*, u8);
extern int mapCellIsOutside(void*, int, int);
extern void unitStatusIconCycleDraw(MapUnit*);
extern void unitHpBarDraw(MapUnit*);
typedef union WGPipe {
    u8 u8;
    s8 s8;
    u16 u16;
    s16 s16;
    u32 u32;
    s32 s32;
    f32 f32;
} WGPipe;
#if TARGET_PC
#define GXWGFifo fe10_wgpipe
#else
#define GXWGFifo (*(volatile WGPipe*)0xCC008000)
#endif

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}

static inline void GXTexCoord2f32(f32 s, f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

typedef f32 Mtx[3][4];
extern double mapSurfaceHeightAt(void*, f32, f32);
extern void fn_803128AC(Mtx, f32, f32, f32);
extern void fn_80312444(void*, Mtx);
extern void fn_80312378(void*, Mtx, Mtx);
extern void* sharedCameraViewMtx(void);
extern void fn_80307E48(Mtx, int);
extern void gfxSetCurrentMatrixCached(int);
extern void fn_80304314(int, int, int);
extern void unitShadowsRender(void);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
extern s8 lbl_804CB742;
extern u8 lbl_804CB741;
extern u8 lbl_803EC898[];
extern f32 mapHeightAt(void*, f32, f32);
extern int sceneryIsLoaded(void);
extern void* sceneryRootGet(void);
extern int sceneryEntryCoversTile(void*, int, int);
extern int unitIsHiddenInFog(MapUnit*);
extern void gActorSetRgb(void*, u8, u8, u8);
extern void gActorSetAlpha(void*, u8);
extern void gActorLightGroupSet(void*, u8);
extern int skillTableHasName(void*, void*);
extern void* lbl_804CA4E0;
extern void* lbl_804CA4E4;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern u8 lbl_80367BA4[];
#if TARGET_PC
extern FE10_PROTO int gActorFindBoneByName(void*, char *);
#else
extern int gActorFindBoneByName(void*, int);
#endif
extern Vec gActorBoneWorldPosition(void*, int);

#if TARGET_PC
extern FE10_PROTO int gActorBoneIndexByName(void*, char *);
#else
extern int gActorBoneIndexByName(void*, int);
#endif
extern void* unitEquippedWeaponSlot(MapUnit*);
extern int unitWeaponAnimKindId(void*, int);
extern void* animRecordAt(int);
extern void* residentRecordFindByName(void*);
extern int animModeIndexByName(char*);
extern int unitAnimSlotHasEntry(void*, int, int);
extern void* unitAnimFilePathResolve(void*, int, int);
extern char* unitModelTexturePathBuild(void*, int);
extern u32 fileTableFlagsOfName(char*);
extern char* lbl_804CA4A8;
extern void unitAnimStateRebuild(MapUnit*);
extern void fn_8031292C(f32*, f32, f32, f32);
extern void* gActorInheritedPoseMatrices(void*);
extern void* gActorBoneAt(void*, int);
extern void gAnimNodeSubtreeHide(void*, void*);
extern void* gActorOwnerMeshData(void*);
#if TARGET_PC
extern FE10_PROTO void gModelMaterialHookAddByName(void*, char*, void*, void *);
#else
extern void gModelMaterialHookAddByName(void*, char*, void*, int);
#endif
extern void gModelMaterialHookRemoveByName(void*, char*, void*);
#if TARGET_PC
extern FE10_PROTO void * gAnimAncestorFindEntry(void*, char*);
#else
extern int gAnimAncestorFindEntry(void*, char*);
#endif
extern void unitModelMaterialBuildPrimary(void* m, void* b, void* a, void* t);
extern void unitModelMaterialBuildSecondary(void* m, void* b, void* c, void* d);
#if TARGET_PC
extern FE10_PROTO int fileTableDataOfName(void*);
#else
extern void* fileTableDataOfName(void*);
#endif
extern void filePreloadByName(void*, int);
extern BOOL fileTableIsReady(void*);
extern char* unitModelFilePathBuild(void*, int);
extern void unitProcNodesDestroyForUnit(MapUnit*);
extern void gActorDestroy(void*);
#if TARGET_PC
extern FE10_PROTO void fileTableReleaseByHandle(void*);   /* u32 in the definition: w0 of a window pointer is the Wii address */
#else
extern void fileTableReleaseByHandle(void*);
#endif
extern void* gActorOwnerTexturePack(void*);
extern void unitModelStart(MapUnit*, int);
extern s16 unitEffectiveMaxHp(MapUnit*);
extern int unitStatusAnyActiveAlt(void*);
extern int unitAnimInfoHasFlag1(void*, int);

void mapSplatColourAtByRecord(GXColor c, f32 x, f32 y, int z) {
    mapSplatColourAt(c, x, y, z);
}

void unitAnimSystemTeardown(void) {
    ObjPair* p;
    unitsStopModelsAllArmies();
    heapFreeAligned(lbl_804CB738);
    heapFreeAligned(lbl_804CB734);
#if TARGET_PC
    p = lbl_804CB748;
    if (p) {
        gameHeapFree(PN(p->a));
        p->a = 0;
        gameHeapFree(PS(p->b));
        p->b = 0;
        gameHeapFree(p);
        lbl_804CB748 = NULL;
    }
#else
    p = lbl_804CB748;
    if (p) {
        if (p) {
            gameHeapFree(p->a);
            p->a = NULL;
            gameHeapFree(p->b);
            p->b = NULL;
            gameHeapFree(p);
        }
        lbl_804CB748 = NULL;
    }
#endif
    sheetHandleRelease(lbl_804CB730);
    lbl_804CB730 = NULL;
}

#if TARGET_PC
static inline void PoolReset(ObjPair* p) {
    int i;
    p->used = 0;
    for (i = 0; i < p->count; i++) {
        PoolNode* n = &PN(p->a)[i];
        n->a = 0;
        n->b = 0;
        PS(p->b)[i] = PC(n);
    }
    p->cur = p->b;
    PS(p->b)[p->count] = 0;
    p->head = 0;
    p->tail = 0;
}
#else
static inline void PoolReset(ObjPair* p) {
    int i;
    p->used = 0;
    for (i = 0; i < p->count; i++) {
        PoolNode* n = &p->a[i];
        n->a = NULL;
        n->b = NULL;
        p->b[i] = &p->a[i];
    }
    p->cur = p->b;
    p->b[p->count] = NULL;
    p->head = NULL;
    p->tail = NULL;
}
#endif

void unitAnimPoolReset(void) {
    if (lbl_804CB748) {
        PoolReset(lbl_804CB748);
    }
}

void glowScreenCopyBlit(void) {
    screenCopyToTexture(0, 0, 0x260, 0x1C0, lbl_804CB734);
    textureRectBlurDraw(0.0f, 0, 0, 0x260, 0x1C0, lbl_804CB743, &lbl_804CB744, lbl_804CB734);
}

void unitMapPositionRefresh(MapUnit* m) {
    int x;
    int y;
    if (sceneryIsLoaded()) {
        x = m->mapX;
        y = m->mapY;
        m->x = 0.5f + (f32)x;
        m->y = 0.5f + (f32)y;
        m->z = mapHeightAt(lbl_803EC898, 0.5f + (f32)x, 0.5f + (f32)y);
        m->flags2 &= ~0x240ULL;
        gActorSetAlpha(m->model, 0xFF);
        if (unitIsHiddenInFog(m)) {
            m->flags2 |= 0x40;
            gActorSetAlpha(m->model, 0);
        }
        if (sceneryEntryCoversTile(sceneryRootGet(), x, y)) {
            m->flags2 |= 0x80;
        } else {
            m->flags2 &= ~0x80ULL;
        }
    } else {
        gActorSetAlpha(m->model, 0xFF);
    }
}

void mapPositionSet(MapUnit* m, f32 x, f32 y) {
    m->x = x;
    m->y = y;
    m->z = mapHeightAt(lbl_803EC898, x, y);
}

void unitFigureTintSet(
#if TARGET_PC
MapUnit* m, fe10_rgba cv
#else
MapUnit* m, GXColor* c
#endif
) {
#if TARGET_PC
    GXColor* c = (GXColor*)&cv;
#endif
    void* mdl = m->model;
    if (mdl) {
        gActorSetRgb(mdl, c->r, c->g, c->b);
        gActorSetAlpha(mdl, c->a);
    }
}

void unitModelSetAlpha(MapUnit* m, int a) {
    gActorSetAlpha(m->model, a);
}

void unitModelSetAnimSpeed(MapUnit* m, f32 v) {
    m->unk84 = v;
}

void unitModelSetLightGroup(MapUnit* m, int a) {
    gActorLightGroupSet(m->model, a);
}

void unitModelSetAnimRecordId(MapUnit* m, s16 v) {
    m->unkDA = v;
}

#if TARGET_PC
void fe10_bm_weapon_hold(const void* m, int on);   /* battlemodels.cpp */
void fe10_bm_weapon_held(const void* m);
#endif
void unitModelSetWeaponAnimSlot(MapUnit* m, s8 v) {
#if TARGET_PC
    fe10_bm_weapon_hold(m, 0);
#endif
    m->unkD8 = v;
}

void unitModelSetHeadingFromDir(MapUnit* m, int dir) {
    int a;
    if (dir == 0) {
        return;
    }
    switch (dir) {
    case 4:
        a = 0;
        break;
    case 6:
        a = 45;
        break;
    case 2:
        a = 90;
        break;
    case 10:
        a = 135;
        break;
    case 8:
        a = 180;
        break;
    case 9:
        a = 225;
        break;
    case 1:
        a = 270;
        break;
    case 5:
        a = 315;
        break;
    default:
        a = 0;
        break;
    }
    m->angle = 64.0f * a;
}

u8 headingQuadrantBit(MapUnit* m) {
    f32 a = 0.015625f * m->angle;
    if (a < 0.0f) {
        a += 360.0f;
    }
    a = a - (int)(a / 360.0f) * 360;
    if (a > 315.0f || a <= 45.0f) {
        return 4;
    }
    if (a > 45.0f && a <= 135.0f) {
        return 2;
    }
    if (a > 135.0f && a <= 225.0f) {
        return 8;
    }
    if (a > 225.0f && a <= 315.0f) {
        return 1;
    }
    return 4;
}

u8 headingOppositeOctant(MapUnit* m) {
    switch (headingQuadrantBit(m)) {
    case 1:
        return 2;
    case 2:
        return 1;
    case 4:
        return 8;
    case 8:
        return 4;
    }
    return 0x40;
}

static inline BOOL InMidRange(int v) {
    return v >= 15 && v < 30;
}

#if TARGET_PC
/* Campaigns (port/editor/campaign_host.cpp): what a unit looks like, 0 for the game's own choice. `use`: 0 the
   AID_* of its map model, 1 the JID_* of its battle model, 2 any text if its class has several looks. */
FE10_PROTO const char *(*fe10_unit_look)(void *, int) = 0;
/* The disc's record that a character of a campaign copies, or the character itself. */
FE10_PROTO void *(*fe10_person_original)(void *) = 0;
#endif

char* unitAnimSetName(MapUnit* m) {
    MUData* d = m->data;
    int i;
    char* s;
#if TARGET_PC
    if (fe10_unit_look) {
        const char* look = fe10_unit_look(m, 0);
        if (look) return (char*)look;
    }
#endif
    if (m->flags & 4) {
        d = ((MUOwner*)d)->data;
    }
    i = 0;
    if (!skillTableHasName(d->unk24, lbl_804CA4E8)) {
        if (skillTableHasName(d->unk24, lbl_804CA4E0)) {
            i = 1;
        }
        if (skillTableHasName(d->unk24, lbl_804CA4E4)) {
            i = 2;
        }
    } else if (skillTableHasName(d->unk24, lbl_804CA4EC)) {
        if (m->unkFE >= 30) {
            i = 3;
        } else {
            i = InMidRange(m->unkFE) ? 2 : 1;
        }
    }
    s = m->tbl->names[i];
    if (s == NULL) {
        s = d->name20;
    }
    if (s == NULL) {
        s = (char*)lbl_80367BA4 + 0x10;
    }
    return s;
}

int unitModelFindBone(
#if TARGET_PC
MapUnit* m, char* k
#else
MapUnit* m, int k
#endif
) {
    if (m->flags & 2) {
        return gActorFindBoneByName(m->model, k);
    }
    return -1;
}

static inline int MU_Joint(MapUnit* m, int k) {
    if (m->flags & 2) {
#if TARGET_PC
        return gActorFindBoneByName(m->model, (char*)(uintptr_t)k);
#else
        return gActorFindBoneByName(m->model, k);
#endif
    }
    return -1;
}

static inline BOOL MU_JointPos(MapUnit* m, int j, Vec* out) {
    if (j >= 0) {
        Vec v;
        v = gActorBoneWorldPosition(m->model, j);
        out->x = v.x;
        out->y = v.y;
        out->z = v.z;
        return 1;
    }
    return 0;
}

BOOL unitModelBonePosition(MapUnit* m, int k, Vec* out) {
    return MU_JointPos(m, MU_Joint(m, k), out);
}

BOOL unitBoneWorldPosition(MapUnit* m, int j, Vec* out) {
    return MU_JointPos(m, j, out);
}

int unitModelBoneIndex(
#if TARGET_PC
MapUnit* m, char* k
#else
MapUnit* m, int k
#endif
) {
    if (m->flags & 2) {
        return gActorBoneIndexByName(m->model, k);
    }
    return -1;
}

int unitWeaponAnimSlot(MapUnit* m) {
    int r;
    if (m->unkD8 >= 0) {
        r = m->unkD8;
#if TARGET_PC   /* mod: in a fight the set is fixed, no lookup */
        fe10_bm_weapon_held(m);
#endif
    } else {
        r = unitWeaponAnimKindId(unitEquippedWeaponSlot(m), 0);
    }
    return r;
}

void* unitAnimRecordForUnit(MapUnit* m) {
    char* s;
    void* r;
    if (m->unkDA >= 0) {
        return animRecordAt(m->unkDA);
    }
    s = unitAnimSetName(m);
    if (s == NULL || *s == 0) {
        return residentRecordFindByName(lbl_80367BA4 + 0x11);
    }
    r = residentRecordFindByName(s);
    if (r == NULL) {
        r = residentRecordFindByName(lbl_80367BA4 + 0x11);
    }
    return r;
}

void
#if TARGET_PC
*
#endif
unitAnimFilePathLookup(MapUnit* m, int k) {
#if TARGET_PC
    return unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
#else
    unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
#endif
}

void
#if TARGET_PC
*
#endif
unitAnimFilePathLookupByName(MapUnit* m, char* name) {
    int k = animModeIndexByName(name);
#if TARGET_PC
    return unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
#else
    unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
#endif
}

int unitAnimRecordHasSlot(MapUnit* m, int k) {
    return unitAnimSlotHasEntry(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
}

int unitAnimRecordHasSlotByName(MapUnit* m, char* name) {
    int k;
    if (name == NULL) {
        return 0;
    }
    k = animModeIndexByName(name);
    return unitAnimSlotHasEntry(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
}

struct UnitRef* unitCurrentAnimRecord(MapUnit* m) {
    return m->unkDC;
}

char* unitVoiceSheetPath(MapUnit* m, int k) {
    void* c = unitAnimRecordForUnit(m);
    char* s;
    switch (k) {
    case 0:
        s = unitModelTexturePathBuild(c, 0);
        break;
    case 1:
        s = unitModelTexturePathBuild(c, 1);
        break;
    case 2:
        s = unitModelTexturePathBuild(c, 2);
        break;
    case 3:
        s = unitModelTexturePathBuild(c, 3);
        break;
    default:
        s = unitModelTexturePathBuild(c, 0);
        break;
    }
    if (s == NULL || fileTableFlagsOfName(s) == 0x40000) {
        s = lbl_804CA4A8;
    }
    return s;
}

void unitAnimModeSetAndRefresh(MapUnit* m, u8 v) {
    m->unkC7 = v;
    unitAnimStateRebuild(m);
}

#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
extern int fe10_battle_model_active(const void* charData);   /* port/rvl-extra/battlemodels.cpp */
#endif
void unitModelHideListedParts(MapUnit* m, void* mdl) {
    f32 mtx[12];
    void* r;
    int i;
#if TARGET_PC
    /* mod: battle models on the map. The joint list hides the map model's other weapons (nodes
       found by name pieces "sw", "ax", "ha", ... in unitAnimStateRebuild). On a battle skeleton those
       pieces hit unrelated bones (wyvern wings, hands): battle models carry no map weapons. */
    if (getenv("FE10_TRACE_BMW") && m->nJoints) {
        static int nt;
        int act = fe10_battle_model_active(unitAnimRecordForUnit(m));
        int hit = 0;
        for (int q = 0; q < m->nJoints; q++) hit |= m->joints[q] == 51 || m->joints[q] == 60;
        if ((act || hit) && nt++ < 40) {
            const u8* cd = (const u8*)unitAnimRecordForUnit(m);
            const u8* rec = cd ? (const u8*)fe10_p32(fe10_ld32(cd + 0x10)) : 0;
            fprintf(stderr, "fe10: bm hide unit %p joints %d [%d %d %d %d] active %d model %s tex %s\n", (void*)m, m->nJoints,
                    m->joints[0], m->joints[1], m->joints[2], m->joints[3], act, rec ? (const char*)fe10_p32(fe10_ld32(rec)) : "-",
                    cd ? (const char*)fe10_p32(fe10_ld32(cd + 0xC)) : "-");
        }
    }
    if (fe10_battle_model_active(unitAnimRecordForUnit(m))) return;
#endif
    if (m->nJoints != 0) {
        if (mdl == NULL) {
            mdl = m->model;
        }
        fn_8031292C(mtx, 0.0f, 0.0f, 0.0f);
        r = gActorInheritedPoseMatrices(mdl);
        for (i = 0; i < m->nJoints; i++) {
            gAnimNodeSubtreeHide(gActorBoneAt(mdl, m->joints[i]), r);
        }
    }
}


void unitAnimFieldsInit(MapUnit* m) {
    m->angle = 0;
    m->unkC6 = 100;
    m->unk2 = 0;
    m->unkDA = -1;
    m->unkD9 = -1;
    m->unkD8 = -1;
    m->f1C = 0.0f;
    m->f20 = 0.0f;
    m->f24 = 0.0f;
    m->unkE0 = 0;
    m->flags = 0;
    m->flags |= 0x3C0;
    m->unkDC = NULL;
}

void unitAnimFilesPreload(MapUnit* m, int k) {
    void* p = unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
    if (p) {
        filePreloadByName(p, 0);
    }
}

void unitAnimFilesPreloadByName(MapUnit* m, char* name) {
    int k = animModeIndexByName(name);
    void* p = unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
    if (p) {
        filePreloadByName(p, 0);
    }
}

BOOL unitAnimFilesReady(MapUnit* m, int k) {
    void* p = unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
    if (p == NULL) {
        return 1;
    }
    return fileTableIsReady(p);
}

BOOL unitAnimFilesReadyByName(MapUnit* m, char* name) {
    int k = animModeIndexByName(name);
    void* p = unitAnimFilePathResolve(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), k);
    if (p == NULL) {
        return 1;
    }
    return fileTableIsReady(p);
}

void unitModelFilesPreload(MapUnit* m, int k) {
    void* c = unitAnimRecordForUnit(m);
    u8 w;
    k |= 0x40;
    filePreloadByName(unitModelFilePathBuild(c, -1), k);
    w = m->unkF4->unk8;
    if (!unitAnimInfoHasFlag1(c, w)) {
        char* s = unitVoiceSheetPath(m, w);
        if (s != lbl_804CA4A8) {
            filePreloadByName(s, k);
        }
    }
    m->flags |= 1;
}

BOOL unitModelFilesReady(MapUnit* m) {
    void* c = unitAnimRecordForUnit(m);
    u8 w;
    if (!fileTableIsReady(unitModelFilePathBuild(c, -1))) {
        return 0;
    }
    w = m->unkF4->unk8;
    if (!unitAnimInfoHasFlag1(c, w)) {
        char* s = unitVoiceSheetPath(m, w);
        if (s != lbl_804CA4A8 && !fileTableIsReady(s)) {
            return 0;
        }
    }
    return 1;
}

/* The volatile read on the test is a workaround, not recovered source: the
 * original reloads flags for the clear and this is the only form found that
 * does so. A non-volatile test lets MWCC reuse the loaded value. */
#if TARGET_PC
extern void fe10_bm_weapon_release(MapUnit* m);   /* mod: battle models on the map */
extern void fe10_bm_weapon_draw(MapUnit* m);
extern int fe10_sprite_unit(MapUnit* m);             /* mod: 2.5D sprites, 1 = drawn instead of the model */
#endif
static inline void MU_Release(MapUnit* m) {
    if (*(volatile u16*)&m->flags & 2) {
        m->flags &= ~2;
#if TARGET_PC
        fe10_bm_weapon_release(m);
#endif
        unitProcNodesDestroyForUnit(m);
        gActorDestroy(m->model);
        if (m->unkE0) {
            fileTableReleaseByHandle(m->unkE0);
            m->unkE0 = NULL;
        }
        m->unkDC = NULL;
    }
}

void unitModelStop(MapUnit* m, int reinit) {
    if (*(volatile u16*)&m->flags & 2) {
        m->flags &= ~2;
#if TARGET_PC
        fe10_bm_weapon_release(m);
#endif
        unitProcNodesDestroyForUnit(m);
        gActorDestroy(m->model);
        if (m->unkE0) {
            fileTableReleaseByHandle(m->unkE0);
            m->unkE0 = NULL;
        }
        m->unkDC = NULL;
        if (reinit) {
            unitAnimFieldsInit(m);
        }
    }
}

void unitModelRestartIfChanged(MapUnit* m, int k) {
    if (!(m->flags & 2)) {
        return;
    }
#if TARGET_PC
    if (fe10_c32((void*)m->unkE0) == (u32)fileTableDataOfName(unitModelFilePathBuild(unitAnimRecordForUnit(m), -1))) {
#else
    if (m->unkE0 == fileTableDataOfName(unitModelFilePathBuild(unitAnimRecordForUnit(m), -1))) {
#endif
        void* r = gActorOwnerTexturePack(m->model);
#if TARGET_PC
        if (fe10_c32((void*)r) == (u32)fileTableDataOfName(unitVoiceSheetPath(m, m->unkF4->unk8))) {
#else
        if (r == fileTableDataOfName(unitVoiceSheetPath(m, m->unkF4->unk8))) {
#endif
            return;
        }
    }
    MU_Release(m);
    unitModelStart(m, k);
}

int unitAnimLowHpModeCheck(MapUnit* m) {
    int v = m->unk114;
    int ok;
    if (v * 100 < unitEffectiveMaxHp(m) * 20) {
        ok = 1;
    } else {
        ok = unitStatusAnyActiveAlt(m->unk110);
    }
    if (ok && unitAnimSlotHasEntry(unitAnimRecordForUnit(m), unitWeaponAnimSlot(m), 2)) {
        return 2;
    }
    return 0;
}

BOOL unitFigureIsShown(MapUnit* m) {
    if (m->flags2 & 0x40100009CULL) {
        return 0;
    }
    if ((m->flags2 & 0x240) == 0x40) {
        return 0;
    }
    if ((m->flags & 0x22U) != 2) {
        return 0;
    }
    return m->unk33 != 0;
}

Vec unitModelCentrePosition(MapUnit* m) {
    Vec v;
    Vec o;
    Vec t;
    Vec p;
    if (m->flags & 2) {
        void* mdl = m->model;
        if (m->unkC8 < 0) {
            matrixGetTranslation((u8*)mdl + 0x10, &v);
            v.z -= 0.5f;
        } else {
            t = gActorBoneWorldPosition(mdl, m->unkC8);
            v.x = t.x;
            v.y = t.y;
            v.z = t.z;
        }
    } else {
        p = *(Vec*)&m->x;
        v.x = p.x;
        v.y = p.y;
        v.z = p.z - 0.5f;
        o = *(Vec*)&m->offX;
        fn_80313460(&v, &o, &v);
    }
    return v;
}

void unitModelAnimAdvance(MapUnit* m) {
    if (!(m->flags & 2)) {
        return;
    }
    if (m->flags & 8) {
        return;
    }
    if (m->unk110h & 1) {
        return;
    }
#if TARGET_PC   /* mod: standing units keep their normal tempo while the clock is sped up (gameplay.cpp) */
    {
        f32 step = fe10_map_idle_step(m->unkC7);
        if (step != 1.0f) {
            f32 dt = animTimeScaleGet();
            animTimeScaleSet(dt * step);
            gAnimClockAdvance(m->model);
            animTimeScaleSet(dt);
            return;
        }
    }
#endif
    gAnimClockAdvance(m->model);
}

void glowBoxReset(void) {
    lbl_803E8FD8[0] = 10000.0f;
    lbl_803E8FD8[1] = 10000.0f;
    lbl_803E8FE4[0] = -10000.0f;
    lbl_803E8FE4[1] = -10000.0f;
}

void glowBoxFinish(void) {
    if (lbl_804CB740) {
        lbl_803E8FD8[0] = 0.0f;
        lbl_803E8FD8[1] = 0.0f;
        lbl_803E8FE4[0] = 608.0f;
        lbl_803E8FE4[1] = 448.0f;
        return;
    }
    lbl_803E8FD8[0] -= 64.0f;
    lbl_803E8FD8[1] -= 64.0f;
    lbl_803E8FE4[0] += 64.0f;
    lbl_803E8FE4[1] += 64.0f;
    if (lbl_803E8FD8[0] < 0.0f) {
        lbl_803E8FD8[0] = 0.0f;
    }
    if (lbl_803E8FD8[1] < 0.0f) {
        lbl_803E8FD8[1] = 0.0f;
    }
    if (lbl_803E8FE4[0] > 608.0f) {
        lbl_803E8FE4[0] = 608.0f;
    }
    if (lbl_803E8FE4[1] < 448.0f) {
        lbl_803E8FE4[1] = 448.0f;
    }
}

void modelGlowRender(int h) {
    if (savedTimestampGetStub(0x80)) {
        return;
    }
    lbl_804CB744.r = 0x60;
    lbl_804CB744.g = 0x60;
    lbl_804CB744.b = 0x60;
    lbl_804CB744.a = 0x60;
    lbl_804CB743 = 1;
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, h, 1.0f);
    gfxStateLoadTexture(0, 0x410);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    gfxDrawBegin(0xB);
    drawStateCallbackSet(glowScreenCopyBlit, 0);
    gfxDrawEnd();
    gfxResetState();
}

void mapGlowCopyStep(void) {
    if (savedTimestampGetStub(0x80)) {
        return;
    }
    lbl_804CB744.r = 0x30;
    lbl_804CB744.g = 0x30;
    lbl_804CB744.b = 0x60;
    lbl_804CB744.a = 0x60;
    lbl_804CB743 = 1;
    if (lbl_803E8FD8[0] >= lbl_803E8FE4[0] || lbl_803E8FD8[1] >= lbl_803E8FE4[1]) {
        return;
    }
    gCameraSetScissorBox(0, lbl_803E8FD8[0], lbl_803E8FD8[1], lbl_803E8FE4[0] - lbl_803E8FD8[0], lbl_803E8FE4[1] - lbl_803E8FD8[1]);
    gCameraSetScreenSpace(0);
    glowScreenCopyBlit();
    gCameraResetScreenRect(0);
}

void mapGlowCallbackRegister(void* a) {
    sceneCallbackRegister(a, 0x8F, mapGlowCopyStep, 0);
}

void minimapRenderSchedule(void) {
    if (((MapState*)sceneryRootGet())->flags & 0x10) {
        sceneCallbackRegister(NULL, 0x43, minimapPaneRender, 0);
    }
}

void minimapTexObjInit(void* a) {
    fn_80305A40(a, lbl_804CB738, 0x98, 0x70, 0, 0, 0, 0);
    fn_80305C94(a, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
}

static inline u8 TileShade(MapUnit* m) {
    int tx = m->x;
    int ty = m->y;
    return (tx + ty * 5) % 25 * 4 + 0x9B;
}

static inline int MapCheck2(MapUnit* m) {
    s8 x = m->x;
    s8 y = m->y;
    return mapCellIsOutside(lbl_803EC898, x, y);
}

void unitFigureDraw(MapUnit* m) {
    if (unitFigureIsShown(m)) {
        Model* mdl = (Model*)m->model;
#if TARGET_PC
        AnimState* a = (AnimState*)gActorOwnerMeshData(mdl);
#else
        AnimState* a = gActorOwnerMeshData(mdl);
#endif
        u8 save = mdl->unk82;
        void* s3c = a->unk3C;
        void* s40 = a->unk40;
        void* s44 = a->unk44;
        gModelFlatGreyOverlayQueue(mdl);
#if TARGET_PC
        const int sprite = fe10_sprite_unit(m);
        if (!sprite) {
#endif
        a->unk3C = s3c;
        a->unk40 = s40;
        a->unk44 = NULL;
        mdl->unk82 = 0x8E;
        gModelQueueLayers(mdl);
        if (s44) {
            a->unk3C = NULL;
            a->unk40 = NULL;
            a->unk44 = s44;
            mdl->unk82 = 0x95;
            gModelQueueLayers(mdl);
        }
        a->unk3C = s3c;
        a->unk40 = s40;
        a->unk44 = s44;
        mdl->unk82 = save;
#if TARGET_PC
        }
#endif
        unitModelHideListedParts(m, NULL);
#if TARGET_PC
        if (!sprite) fe10_bm_weapon_draw(m);
#endif
        { int tx = m->x; int ty = m->y; gActorSetAltAlpha(mdl, (tx + ty * 5) % 25 * 4 + 0x9B); }
        {
            f32 x = m->x;
            f32 y = m->y;
            if (!mapCellIsOutside(lbl_803EC898, (s8)x, (s8)y)) {
                unitStatusIconCycleDraw(m);
                unitHpBarDraw(m);
            }
        }
    }
}

void unitFadeLevelStep(void) {
    int v;
    if (lbl_804CB742 == 0) {
        return;
    }
    v = lbl_804CB741 + lbl_804CB742;
    if (v <= 0) {
        lbl_804CB742 = v = 0;
    }
    if (v > 0xFF) {
        lbl_804CB742 = 0;
        v = 0xFF;
    }
    lbl_804CB741 = v;
}

void unitShadowCallbackRegister(void) {
    sceneCallbackRegister((void*)3, 0x84, unitShadowsRender, 0);
}

void unitMarkerOverlayRegister(void) {
    if (!((GameFlags*)gameDataSettingsPtr(lbl_803CAB38))->b6 && lbl_804CB73C) {
        sceneCallbackRegister((void*)3, 0x85, unitMarkerOverlayRender, 0);
    }
}

BOOL unitModelIsLoaded(MapUnit* m) {
    return (u16)(m->flags & 2) != 0;
}

BOOL unitIsOutsideMap(MapUnit* m) {
    f32 x = m->x;
    f32 y = m->y;
    s8 tx = x;
    s8 ty = y;
    return mapCellIsOutside(lbl_803EC898, tx, ty);
}

static inline ModelHdr* MU_Hdr(MapUnit* m) {
    return (ModelHdr*)m->model;
}

static inline u32 ModelBit4(ModelHdr* h) {
    return h ? h->b4 : 0;
}

static inline u32 ModelBit5(ModelHdr* h) {
    return h ? h->b5 : 0;
}

#pragma push
#pragma auto_inline off
BOOL unitAnimIsIdleOrBlocked(MapUnit* m) {
    ModelHdr* h;
    AnimInfo* a;
    if (!(m->flags & 2)) {
        return 1;
    }
    if (m->flags2 & 0x10000DC) {
        return 1;
    }
    h = (ModelHdr*)m->model;
    a = gActorOwnerClip(h);
    if (ModelBit4(MU_Hdr(m))) {
        return 1;
    }
    if (a == NULL) {
        return 1;
    }
    if (!ModelBit5(MU_Hdr(m)) && a->unk10 != 0) {
        return 1;
    }
    return h->b1;
}
#pragma pop

void unitAnimJumpToEnd(MapUnit* m) {
    if (m->flags & 2) {
        void* mdl = m->model;
        AnimInfo* a = gActorOwnerClip(mdl);
        if (a && a->unk10 == 0) {
            gAnimSetTime(mdl, -1.0f);
        }
    }
}

int unitModelNodeMatches(MapUnit* m, int ev) {
    if (m->flags & 2) {
        return gActorHasEventId(m->model, ev);
    }
    return 0;
}

static inline f32 MU_AngleTo(MapUnit* m, f32 x, f32 y) {
    if (x == m->x && y == m->y) {
        return 0.015625f * m->angle;
    }
    {
        f32 my = m->y;
        f32 mx = m->x;
        return angleBetween(mx, my, x, y);
    }
}

f32 unitHeadingToUnit(MapUnit* m, MapUnit* o) {
    return MU_AngleTo(m, o->x, o->y);
}

f32 unitHeadingToPoint(MapUnit* m, f32 x, f32 y) {
    return MU_AngleTo(m, x, y);
}

Vec unitModelCardOffset(MapUnit* m, f32 s) {
    Vec v = {0};
    UnitRef* r = m->unkDC;
    if (r) {
        v.x = r->info->unk12;
        v.y = r->info->unk13;
    }
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

void unitModelSetFlag8(MapUnit* m, BOOL on) {
    ModelHdr* h = MU_Hdr(m);
    if (h) {
        if (on) {
            h->b3 = 1;
        } else {
            h->b3 = 0;
        }
    }
}

void unitModelSetFlag10(MapUnit* m, BOOL on) {
    ModelHdr* h = MU_Hdr(m);
    if (h) {
        if (on) {
            h->b4 = 1;
        } else {
            h->b4 = 0;
        }
    }
}

void unitModelSetFlag20(MapUnit* m, BOOL on) {
    ModelHdr* h = MU_Hdr(m);
    if (h) {
        if (on) {
            h->b5 = 1;
        } else {
            h->b5 = 0;
        }
    }
}

void unitHeadingWrite(MapUnit* m, void* w) {
    streamWriteU16(w, m->angle);
    streamWriteU8(w, 0);
    streamWriteU8(w, 0);
}

void unitAnimFieldsInitFromRecord(MapUnit* m, void* r) {
    unitAnimFieldsInit(m);
    m->angle = streamReadU16Be(r);
    streamReadU8(r);
    streamReadU8(r);
}

#if TARGET_PC
static inline PoolNode* Pool_Next(ObjPair* p, PoolNode* n) {
    if (n == NULL) {
        return PN(p->head);
    }
    return PN(n->a);
}

static inline void Pool_Free(ObjPair* p, PoolNode* n) {
    if (n) {
        u32 c = PC(n);
        if (n->a) {
            PN(n->a)->b = n->b;
        }
        if (n->b) {
            PN(n->b)->a = n->a;
        }
        if (c == p->head) {
            p->head = n->a;
        }
        if (c == p->tail) {
            p->tail = n->b;
        }
        p->cur -= 4;
        *PS(p->cur) = c;
        p->used--;
    }
}
#else
static inline PoolNode* Pool_Next(ObjPair* p, PoolNode* n) {
    if (n == NULL) {
        return p->head;
    }
    return n->a;
}

static inline void Pool_Free(ObjPair* p, PoolNode* n) {
    if (n) {
        if (n->a) {
            n->a->b = n->b;
        }
        if (n->b) {
            n->b->a = n->a;
        }
        if (n == p->head) {
            p->head = n->a;
        }
        if (n == p->tail) {
            p->tail = n->b;
        }
        *--p->cur = n;
        p->used--;
    }
}
#endif

void unitShadowBlobsRender(void) {
    PoolNode* n;
    if (lbl_804CB748 == NULL) {
        return;
    }
    n = NULL;
    while ((n = Pool_Next(lbl_804CB748, n)) != NULL) {
        if (++n->timer == 180) {
            Pool_Free(lbl_804CB748, n);
        }
    }
    sceneCallbackRegister((void*)3, 0x83, unitShadowBlobDraw, 0);
}

#if TARGET_PC
static inline PoolNode* Pool_Alloc(ObjPair* p) {
    PoolNode* n = PN(*PS(p->cur));
    u32 c;
    if (n == NULL) {
        return NULL;
    }
    c = PC(n);
    n->b = p->tail;
    n->a = 0;
    if (p->tail) {
        PN(p->tail)->a = c;
    }
    if (p->head == 0) {
        p->head = c;
    }
    p->tail = c;
    p->cur += 4;
    p->used++;
    return n;
}
#else
static inline PoolNode* Pool_Alloc(ObjPair* p) {
    PoolNode* n = *p->cur;
    if (n == NULL) {
        return NULL;
    }
    n->b = p->tail;
    n->a = NULL;
    if (p->tail) {
        p->tail->a = n;
    }
    if (p->head == NULL) {
        p->head = n;
    }
    p->tail = n;
    p->cur++;
    p->used++;
    return n;
}
#endif

void unitShadowBlobAdd(s16 id, f32 x, f32 y) {
    PoolNode* n = Pool_Alloc(lbl_804CB748);
    if (n) {
        n->x = floatToFixedS16(x);
        n->y = floatToFixedS16(y);
        n->id = id;
        n->timer = 0;
    }
}

void procMuBlendEnd(MUProc* q) {
    if (!(q->flags40 & 0x100)) {
        gActorBlendDelete(q->unit->model);
    }
}

void muTransferWaitAnimDone(MUProc* q) {
    if (unitAnimIsIdleOrBlocked(q->unit)) {
        nodeUnblock(q);
    }
}
