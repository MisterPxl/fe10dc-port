#include "game/names.h"
/* unitAnimTick: functionally equal (regs, 5 of 68 words differ in registers only). Helpers from fn_800F3360.c (exported bodies removed), body from wip/fn_800F7BF4.c. fn_800F7724_i is a local inline copy of unitFigureIsShown, which the original inlines here. */
#include "game/rE_800E5DE4/mapunit.h"


#if TARGET_PC
typedef struct PoolNode {   /* FE10_PROTO: host-only declaration */
    FE10_P32(struct PoolNode) a; FE10_P32(struct PoolNode) b; /* 0x04 prev */
    u8 timer;           /* 0x08 */
    u8 pad9;
    s16 id;             /* 0x0A */
    s16 x;              /* 0x0C */
    s16 y;              /* 0x0E */
} PoolNode;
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
#endif

/* Fixed-size node pool: node array, free list, cursor. */
#if TARGET_PC
typedef struct ObjPair {   /* FE10_PROTO: host-only declaration */
    FE10_P32(PoolNode) a;      FE10_P32(PoolNode*) b;     FE10_P32(PoolNode*) cur;   FE10_P32(PoolNode) head;   FE10_P32(PoolNode) tail;   /* 0x10 */
    s32 used;         /* 0x14 */
    s32 count;        /* 0x18 */
} ObjPair;
#else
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
#if TARGET_PC
typedef struct AnimState {   /* FE10_PROTO: host-only declaration */
    u8 pad0[0x3C];
    FE10_P32(void) unk3C; FE10_P32(void) unk40; FE10_P32(void) unk44; /* 0x44 */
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
#if TARGET_PC
typedef struct GameFlags { /* FE10_PROTO: host-only declaration;  0x02000000 */
    u32 rest : 25;
    u32 b6 : 1;
    u32 b26 : 1;
    u32 b27 : 1;
    u32 b28 : 1;
    u32 b29 : 1;
    u32 b30 : 1;
    u32 b31 : 1;
} GameFlags;  /* host: Wii bit-field order (tools/port/bitfix.py) */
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
#if TARGET_PC
typedef struct ModelHdr {   /* FE10_PROTO: host-only declaration */
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 hi : 26;
} ModelHdr;  /* host: Wii bit-field order (tools/port/bitfix.py) */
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
extern int gActorHasEventId(void*, int ev);
#if TARGET_PC
extern FE10_PROTO void mapCursorSetTilePos(void*, f32, f32);
#else
extern void* mapCursorSetTilePos(void*, f32, f32);
#endif
extern void cameraSnapFocusToTarget(void*);
extern f32 angleBetween(f32, f32, f32, f32);
#if TARGET_PC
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
#define GXWGFifo (*(volatile WGPipe*)0xCC008000)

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
void mapSplatColourAtByRecord(GXColor c, f32 x, f32 y, int z);

void unitAnimSystemTeardown(void);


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
void unitAnimPoolReset(void);

void glowScreenCopyBlit(void);

void unitMapPositionRefresh(MapUnit* m);

void mapPositionSet(MapUnit* m, f32 x, f32 y);

#if TARGET_PC
FE10_PROTO void unitFigureTintSet(MapUnit* m, fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_800F3EB0(a0, a1) unitFigureTintSet(a0, *(const fe10_rgba*)(a1))  /* FE10_PROTO */
#else
void unitFigureTintSet(MapUnit* m, GXColor* c);
#endif

void unitModelSetAlpha(MapUnit* m, int a);

void unitModelSetAnimSpeed(MapUnit* m, f32 v);

void unitModelSetLightGroup(MapUnit* m, int a);

void unitModelSetAnimRecordId(MapUnit* m, s16 v);

void unitModelSetWeaponAnimSlot(MapUnit* m, s8 v);

void unitModelSetHeadingFromDir(MapUnit* m, int dir);

u8 headingQuadrantBit(MapUnit* m);

u8 headingOppositeOctant(MapUnit* m);


static inline BOOL InMidRange(int v) {
    return v >= 15 && v < 30;
}
char* unitAnimSetName(MapUnit* m);

#if TARGET_PC
FE10_PROTO int unitModelFindBone(MapUnit* m, char *);
#else
int unitModelFindBone(MapUnit* m, int k);
#endif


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
BOOL unitModelBonePosition(MapUnit* m, int k, Vec* out);

BOOL unitBoneWorldPosition(MapUnit* m, int j, Vec* out);

#if TARGET_PC
FE10_PROTO int unitModelBoneIndex(MapUnit* m, char *);
#else
int unitModelBoneIndex(MapUnit* m, int k);
#endif

int unitWeaponAnimSlot(MapUnit* m);

void* unitAnimRecordForUnit(MapUnit* m);

void unitAnimFilePathLookup(MapUnit* m, int k);

void unitAnimFilePathLookupByName(MapUnit* m, char* name);

int unitAnimRecordHasSlot(MapUnit* m, int k);

int unitAnimRecordHasSlotByName(MapUnit* m, char* name);

struct UnitRef* unitCurrentAnimRecord(MapUnit* m);

char* unitVoiceSheetPath(MapUnit* m, int k);

void unitAnimModeSetAndRefresh(MapUnit* m, u8 v);

void unitModelHideListedParts(MapUnit* m, void* mdl);

void unitAnimFieldsInit(MapUnit* m);

void unitAnimFilesPreload(MapUnit* m, int k);

void unitAnimFilesPreloadByName(MapUnit* m, char* name);

BOOL unitAnimFilesReady(MapUnit* m, int k);

BOOL unitAnimFilesReadyByName(MapUnit* m, char* name);

void unitModelFilesPreload(MapUnit* m, int k);

BOOL unitModelFilesReady(MapUnit* m);


/* The volatile read on the test is a workaround, not recovered source: the
 * original reloads flags for the clear and this is the only form found that
 * does so. A non-volatile test lets MWCC reuse the loaded value. */
static inline void MU_Release(MapUnit* m) {
    if (*(volatile u16*)&m->flags & 2) {
        m->flags &= ~2;
        unitProcNodesDestroyForUnit(m);
        gActorDestroy(m->model);
        if (m->unkE0) {
            fileTableReleaseByHandle(m->unkE0);
            m->unkE0 = NULL;
        }
        m->unkDC = NULL;
    }
}
void unitModelStop(MapUnit* m, int reinit);

void unitModelRestartIfChanged(MapUnit* m, int k);

int unitAnimLowHpModeCheck(MapUnit* m);

/* Local inline copy of fn_800F7724_i (matched elsewhere): the original inlines it here. */
static inline BOOL fn_800F7724_i(MapUnit* m){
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

Vec unitModelCentrePosition(MapUnit* m);

void unitModelAnimAdvance(MapUnit* m);

void glowBoxReset(void);

void glowBoxFinish(void);

void modelGlowRender(int h);

void mapGlowCopyStep(void);

void mapGlowCallbackRegister(void* a);

void minimapRenderSchedule(void);

void minimapTexObjInit(void* a);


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
void unitFigureDraw(MapUnit* m);

void unitFadeLevelStep(void);

void unitShadowCallbackRegister(void);

void unitMarkerOverlayRegister(void);

BOOL unitModelIsLoaded(MapUnit* m);

BOOL unitIsOutsideMap(MapUnit* m);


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

BOOL unitAnimIsIdleOrBlocked(MapUnit* m);

#pragma pop

void unitAnimJumpToEnd(MapUnit* m);

int unitModelNodeMatches(MapUnit* m, int ev);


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
f32 unitHeadingToUnit(MapUnit* m, MapUnit* o);

f32 unitHeadingToPoint(MapUnit* m, f32 x, f32 y);

Vec unitModelCardOffset(MapUnit* m, f32 s);

void unitModelSetFlag8(MapUnit* m, BOOL on);

void unitModelSetFlag10(MapUnit* m, BOOL on);

void unitModelSetFlag20(MapUnit* m, BOOL on);

void unitHeadingWrite(MapUnit* m, void* w);

void unitAnimFieldsInitFromRecord(MapUnit* m, void* r);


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
void unitShadowBlobsRender(void);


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
void unitShadowBlobAdd(s16 id, f32 x, f32 y);

void procMuBlendEnd(MUProc* q);

void muTransferWaitAnimDone(MUProc* q);


/* ---- from rE_800E5DE4/wip/fn_800F7BF4.c ---- */
/* unitAnimTick: 5 of 68 words differ (register swap only: the original keeps
 * `mdl` (m+0x28) in r5 and the low flags2 word of the inlined fn_800F7724_i in
 * r7; MWCC gives the opposite). Tried: local declared/assigned separately,
 * static inline copy of fn_800F7724_i, Model* type, `!= 0`. Uses the MapUnit
 * struct from ../fn_800F3360.c, where fn_800F7724_i precedes it. */
void unitAnimTick(MapUnit* m) {
    Model* mdl = (Model*)m->model;
    if (m->flags & 8) {
        return;
    }
    if (fn_800F7724_i(m)) {
        gActorPoseUpdate(mdl);
    }
    if (m->flags2 & 1) {
        return;
    }
    if (m->unkF4->unk8 == lbl_803CAB38[0x11] || m->unk2 != 0) {
        m->unk2 = (m->unk2 + 4) % 360;
    }
}