#include "game/names.h"
/* Round 18, functionally equal (regs level): gActorTrailBuild (GActor_CreateTrail). Self-contained: fn_80006CF8.c with its exported bodies removed (the ones the original inlines are kept as static inline copies named *_inl) plus wip/fn_80009454.c. */
#include "game/rA_800068A0/types.h"

/* GActor.c: base actor object (size 0x9C). */
typedef struct Mtx30 {
    u8 data[0x30];
} Mtx30;

typedef f32 Mtx[3][4];

typedef struct Vec {
    f32 x, y, z;
} Vec;

#if TARGET_PC
typedef struct GNode {   /* host: Wii layout; bit-fields in reverse order (clang allocates from bit 0, MWCC from bit 31) */
    u8 x0[0xC];
    u32 flags;          /* 0x0C */
    u8 x10[0x70 - 0x10];
    Vec pos;            /* 0x70 */
    u8 x7C[0xBC - 0x7C];
    Mtx mtx;            /* 0xBC */
    u32 mode : 4;       /* 0xEC low nibble */
    u32 xEC_hi : 28;
    FE10_P32(char) name; /* 0xF0 */
} GNode;
#else
typedef struct GNode {
    u8 x0[0xC];
    u32 flags;          /* 0x0C */
    u8 x10[0x70 - 0x10];
    Vec pos;            /* 0x70 */
    u8 x7C[0xBC - 0x7C];
    Mtx mtx;            /* 0xBC */
    u32 xEC_hi : 28;
    u32 mode : 4;       /* 0xEC low nibble */
    char* name;         /* 0xF0 */
} GNode;
#endif

#if TARGET_PC
typedef struct GModel {
    u8 x0[8];
    s32 nodeCount;
    FE10_P32(GNode) nodes;
} GModel;
#else
typedef struct GModel {
    u8 x0[8];
    s32 nodeCount;
    GNode* nodes;
} GModel;
#endif

typedef struct GRes44 {
    u8 x0[0x10];
    s32 loop;           /* 0x10 */
    s32 start;          /* 0x14 */
    s32 end;            /* 0x18 */
} GRes44;

#if TARGET_PC
typedef struct GEntry20 {
    FE10_P32(char) name;
    u16 flags;
    u8 x6[0x1A];
} GEntry20;
#else
typedef struct GEntry20 {
    char* name;
    u16 flags;
    u8 x6[0x1A];
} GEntry20;
#endif

#if TARGET_PC
typedef struct GRes48 {
    u8 x0[0x34];
    FE10_P32(GEntry20) entries;  /* 0x34 */
    u8 x38[0x48 - 0x38];
    FE10_P32(void) x48;
    u16 x4C;
    u16 x4E;
    u8 x50[4];
    u16 entryCount;     /* 0x54 */
} GRes48;
#else
typedef struct GRes48 {
    u8 x0[0x34];
    GEntry20* entries;  /* 0x34 */
    u8 x38[0x48 - 0x38];
    void* x48;
    u16 x4C;
    u16 x4E;
    u8 x50[4];
    u16 entryCount;     /* 0x54 */
} GRes48;
#endif

typedef struct GRes50 {
    u8 x0[0xC];
    u32 flags;
} GRes50;

typedef struct GActor GActor;

typedef struct GColor {
    u8 r, g, b, a;
} GColor;

typedef struct GKey {
    u16 id;
    s16 val;
} GKey;

typedef struct GKeySet {
    u8 x0[3];
    u8 count;
    GKey keys[1];
} GKeySet;

#if TARGET_PC
typedef struct GChildList {
    u8 mode;
    u8 count;
    u8 x2;
    u8 x3;
    GColor color;
    FE10_P32(FE10_P32(GActor)) items;   /* n 32-bit slots (allocated n * 4) */
} GChildList;
#else
typedef struct GChildList {
    u8 mode;
    u8 count;
    u8 x2;
    u8 x3;
    GColor color;
    GActor** items;
} GChildList;
#endif

#if TARGET_PC
struct GActor {
    u32 flags;          FE10_P32(GActor) parent;     /* 0x04 */
    GColor color;       /* 0x08 */
    u8 xC[4];           /* 0x0C: initialised by gWordSetAtZero(.., 7) */
    u8 x10[0x30];       FE10_P32(struct GModel) model;   FE10_P32(struct GRes44) x44;
    FE10_P32(struct GRes48) x48;
    FE10_P32(void) x4C;
    FE10_P32(struct GRes50) x50;
    u32 x54;
    f32 x58;
    f32 scale;          FE10_P32(struct Mtx30) x60;
    FE10_P32(void) x64;
    FE10_P32(u8) x68;
    FE10_P32(u8) x6C;
    FE10_P32(u8) x70;
    FE10_P32(GActor) child;      /* 0x74 */
    f32 x78;
    FE10_P32(struct GChildList) children; /* 0x7C */
    u8 x80;
    s8 x81;
    u8 x82;
    u8 x83;
    u32 x84;
    u32 x88;
    GKey keys[4];       /* 0x8C */
};
#else
struct GActor {
    u32 flags;          /* 0x00: bit0 = heap allocated */
    GActor* parent;     /* 0x04 */
    GColor color;       /* 0x08 */
    u8 xC[4];           /* 0x0C: initialised by gWordSetAtZero(.., 7) */
    u8 x10[0x30];       /* 0x10: initialised by fn_80312318 */
    struct GModel* model;   /* 0x40 */
    struct GRes44* x44;
    struct GRes48* x48;
    void* x4C;
    struct GRes50* x50;
    u32 x54;
    f32 x58;
    f32 scale;          /* 0x5C */
    struct Mtx30* x60;
    void* x64;
    u8* x68;
    u8* x6C;
    u8* x70;
    GActor* child;      /* 0x74 */
    f32 x78;
    struct GChildList* children; /* 0x7C */
    u8 x80;
    s8 x81;
    u8 x82;
    u8 x83;
    u32 x84;
    u32 x88;
    GKey keys[4];       /* 0x8C */
};
#endif

extern f32 lbl_804CA040;
extern char lbl_80360AAC[];

extern void gAssertStub(const char* file, int line, const char* msg);
extern void gWordSetAtZero(void* p, int n);
extern void fn_80312318(void* p);
extern void* heapAllocActive(u32 size, const char* name, u32 flags);
extern void gameHeapFree(void* p);
extern void gActorTearDown(GActor* a);
extern void* heapAllocFileCacheMode(u32 size, const char* name, u32 flags);
extern void* heapAllocAligned(u32 size, u32 align);
extern void heapFreeAligned(void* p);
extern s32 gActorSkinBufferSize(void* p);
extern void fn_80312344(void* src, void* dst); /* PSMTXCopy */
extern void DCFlushRange(void* p, u32 size);
extern void gParticleSystemBuild(GActor* a);
extern void gAnimSkeletonClose(GModel* p);
extern void gModelResourceRelease(GRes48* p);
extern void sheetHandleRelease(void* p);
extern void gAnimClipClose(GRes44* p);
extern void gParticleStateFree(GActor* a);
extern BOOL nameHasTag(const char* a, const char* b);
extern void objectLocalMatrixBuild(void* p, Mtx m);
extern void fn_80312378(Mtx a, Mtx b, Mtx ab);
extern void fn_80312DB4(Mtx m, Vec* src, Vec* dst); /* PSMTXMultVec */
extern void matrixCopyWithoutTranslation(Mtx src, Mtx dst);
extern void fn_803134C4(Vec* src, Vec* dst); /* PSVECNormalize */
extern f32 fn_80313508(Vec* v);              /* PSVECMag */
extern void gAnimModelUpdate(GActor* a);
extern void gAnimNodeWorldMatricesBuild(GNode* nodes, Mtx30* mtx, void* buf64);
extern void modelMorphApply(GActor* a);
extern void gActorSkinVerticesCompute(GActor* a);
extern void gParticleAnimStep(GActor* a);
extern void gModelQueueLayers(GActor* a);
extern u8* gCameraGetActive(void);
#if TARGET_PC
extern FE10_PROTO char * fn_80291480(const char* a, const char* b);
#else
extern BOOL fn_80291480(const char* a, const char* b);
#endif
extern GKeySet* gAnimEventEntryAtTime(GRes44* anim, s32 frame);
extern void gParticleEmittersSetTime(GActor* a, f32 frame);
extern s32 gAnimKeyEventAfter(GRes44* anim, s32 a, u32 id);
extern s32 gAnimKeyEventBefore(GRes44* anim, s32 a, s32 b);
extern GRes44* gAnimClipOpen(void* src, u32 x);
extern GRes48* gModelResourceOpenMode(void* src, u32 x);
extern GModel* gAnimSkeletonOpen(void* src, u32 x);
extern void* sheetLoadWithPalette(void* src, u16 x);
extern void gParticleGroupsCopy(GActor* src, GActor* dst);
extern s32 fn_80291188(const char* a, const char* b); /* strcmp */
extern void gActorTrailBuild(GActor* a, s32 n, u8 mode); /* GActor_CreateTrail, see wip/ */
extern const Vec lbl_80360AA0;               /* {1, 1, 1} */

static inline void GActor_FreeBuf(GActor* a, void** pp) {
    if (*pp != NULL) {
        if (a->flags & 0x40000) {
            gameHeapFree(*pp);
            *pp = NULL;
        }
        if (a->flags & 0x80000) {
            heapFreeAligned(*pp);
        }
        gameHeapFree(*pp);
        *pp = NULL;
    }
}

f32 animTimeScaleGet(void);

void animTimeScaleSet(f32 v);

f32 gAnimScaledSpeed(GActor* a);

/* GActor_Init */
GActor* gModelInstanceReset(GActor* a);

/* GActor_New */

#define fn_80006E1C fn_80006E1C_inl
static inline GActor* gActorCreate(void) {
    GActor* a = (GActor*)heapAllocActive(0x9C, lbl_80360AAC + 0x24, 0);
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x5D, lbl_80360AAC + 0x25);
    }
    gModelInstanceReset(a);
    a->flags |= 1;
    return a;
}

void gActorReset(GActor* a);

/* GActor_Delete */
void gActorDestroy(GActor* a);

static inline void* GActor_Alloc(GActor* a, u32 size) {
    if (a->flags & 0x40000) {
        return heapAllocFileCacheMode(size, lbl_80360AAC + 0x24, 0);
    } else if (a->flags & 0x80000) {
        return heapAllocAligned(size, 0x40);
    } else {
        return heapAllocActive(size, lbl_80360AAC + 0x24, 0);
    }
}

static inline GModel* GActor_FindModel(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->model != NULL) {
            return a->model;
        }
    }
    return NULL;
}

static inline GRes48* GActor_Find48(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x48 != NULL) {
            return a->x48;
        }
    }
    return NULL;
}

static inline GRes50* GActor_Find50(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x50 != NULL) {
            return a->x50;
        }
    }
    return NULL;
}

static inline GRes44* GActor_Find44(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x44 != NULL) {
            return a->x44;
        }
    }
    return NULL;
}

void gActorBuffersAllocate(GActor* a);

static inline void GActor_FreeChildren(GActor* a) {
    s32 i;
    GActor* c;
    if (a != NULL && a->children != NULL) {
        for (i = 0; i < a->children->count; i++) {
            c = a->children->items[i];
            gActorDestroy(c);
            a->children->items[i] = NULL;
        }
        gameHeapFree(a->children->items);
        a->children->items = NULL;
        gameHeapFree(a->children);
        a->children = NULL;
    }
}

/* GActor_Destroy */
#pragma use_lmw_stmw on
void gActorTearDown(GActor* a);
#pragma use_lmw_stmw off

static inline Mtx30* GActor_FindMtxBuf(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x60 != NULL) {
            return a->x60;
        }
    }
    return NULL;
}

static inline GNode* GModel_GetNode(GModel* m, s32 idx) {
    if (idx < 0) {
        return NULL;
    }
    if (idx >= m->nodeCount) {
        return NULL;
    }
    return &m->nodes[idx];
}

/* GActor_FindNodeByName */
s32 gActorFindBoneByName(GActor* a, const char* name);

/* GActor_GetNodeWorldPos */
Vec gActorBoneWorldPosition(GActor* a, s32 idx);

/* GActor_GetNodeMtx */
void gActorBoneSocketWorldPlace(GActor* a, s32 idx, Mtx out);

/* GActor_GetNode */
GNode* gActorBoneAt(GActor* a, s32 idx);

/* GActor_GetNodeScale */
f32 gActorBoneWorldScale(GActor* a, s32 idx);

/* GActor_SetNodeFlags */
void gActorBonesSetFlags(GActor* a, u32 mask);

/* GActor_ClearNodeFlags */
void gActorBonesClearFlagsFromChain(GActor* a, u32 mask);

#pragma use_lmw_stmw on
/* GActor_SetNodeModeAlt */
void gActorBonesShiftStateSet(GActor* a, BOOL on);
#pragma use_lmw_stmw off

static inline void* GActor_Find64(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x64 != NULL) {
            return a->x64;
        }
    }
    return NULL;
}

#pragma use_lmw_stmw on
/* GActor_Update */
void gActorPoseUpdate(GActor* a);
#pragma use_lmw_stmw off

void gActorPoseUpdateNoSkin(GActor* a);

void gActorUpdateAndQueueDraw(GActor* a);

GModel* gActorOwnerSkeleton(GActor* a);

GRes44* gActorOwnerClip(GActor* a);

GRes48* gActorOwnerMeshData(GActor* a);

void* gActorOwnerTexturePack(GActor* a);

GRes50* gActorOwnerMorphData(GActor* a);

u8* gActorSkinVertexBuffer(GActor* a);

u8* gActorInheritedVertexBuffer(GActor* a);

u8* gActorInheritedNormalBuffer(GActor* a);

Mtx30* gActorInheritedPoseMatrices(GActor* a);

void* gActorInheritedBoneMatrices(GActor* a);


f32 gAnimGetTime(GActor* a);

f32 gAnimGetWeight(GActor* a);

/* GActor_SetMtx */
void gActorSetMatrix(GActor* a, Mtx m);

/* GActor_SetFrame */
void gAnimSetTime(GActor* a, f32 frame);

/* GActor_SetFrameById */
BOOL gAnimSeekToEventAfter(GActor* a, u32 id);

/* GActor_SetScale */
void gAnimSetSpeed(GActor* a, f32 scale);

/* GActor_PushAnim: keeps up to 4 blended animation layers in the child chain */
void gActorBlendCreate(GActor* a, GRes44* anim);

/* GActor_DeleteChain. Self-recursion is inlined exactly 3 levels deep in the
 * original; inline_depth(3) reproduces that. */
#pragma push
#pragma inline_depth(3)
void gActorBlendChainDestroy(GActor* a);
#pragma pop

/* GActor_HasKey */
BOOL gActorHasEventId(GActor* a, u16 id);

/* GActor_GetKeyValue */
s32 gActorEventSlotValue(GActor* a, u16 id);

/* GActor_FindKeyInList */
u16 gActorTagIdsFindInList(GActor* a, const u16* list);

s32 gAnimChainFirstEventTime(GActor* a, u32 id);

s32 gAnimChainPrevEventTime(GActor* a, s32 x, s32 y);

s32 gAnimChainNextEventTime(GActor* a, s32 x, u32 id);

/* GActor_HasAnyKey */
BOOL gActorHasAnyEvent(GActor* a);

/* GActor_SetColor */

#define fn_80008F10 fn_80008F10_inl
static inline void gActorSetRgb(GActor* a, s32 r, s32 g, s32 b) {
    a->color.r = r;
    a->color.g = g;
    a->color.b = b;
}

/* GActor_SetAlpha */

#define fn_80008F20 fn_80008F20_inl
static inline void gActorSetAlpha(GActor* a, u8 alpha) {
    a->color.a = alpha;
    if (alpha != 0xFF) {
        a->flags |= 0x100;
    } else {
        a->flags &= ~0x100;
    }
}

void gActorSetParent(GActor* a, GActor* parent);

void gActorSetDrawPriority(GActor* a, u8 v);

void gActorLightGroupSet(GActor* a, s8 v);

void gActorSetAltAlpha(GActor* a, u8 v);

/* GActor_SetAnimRes */
void gActorClipSwap(GActor* a, void* src);

void gActorMaterialsReplace(GActor* a, void* src);

void gActorSkeletonReplace(GActor* a, void* src);

void gActorSheetReplaceWithPalette(GActor* a, void* src);

void gActorClipSwapMode(GActor* a, void* src, u32 x);

void gActorMaterialsReplaceMode(GActor* a, void* src, u32 x);

void gActorSkeletonReplaceMode(GActor* a, void* src, u32 x);

void gActorSheetReplaceWithPaletteIndex(GActor* a, void* src, u32 x);

/* GActor_CopyPose */
void gAnimPoseCopy(GActor* src, GActor* dst);


#pragma use_lmw_stmw on
/* GActor_ResetTrail */
void gActorTrailRebuildFlaggedParts(GActor* a, s32 n);

/* GActor_ResetTrailMode1 */
void gActorTrailRebuildWhole(GActor* a, s32 n);
#pragma use_lmw_stmw off

/* GActor_SetTrailColor */
void gActorTrailSetColour(GActor* a, const GColor* c);

#pragma use_lmw_stmw on
/* GActor_DeleteTrail */
void gActorTrailFree(GActor* a);
#pragma use_lmw_stmw off


/* GActor_FindNodeByName2 */
s32 gActorBoneIndexByName(GActor* a, const char* name);

/* GActor_SetEntryFlags */
void gActorMeshPartsSetFlags(GActor* a, u16 mask);
static inline void fd(GActor* a, GRes48** r) {
    for (; a != NULL; a = a->parent) {
        if (a->x48 != NULL) {
            *r = a->x48;
            return;
        }
    }
    *r = NULL;
}
#pragma use_lmw_stmw on
GEntry20* gAnimAncestorFindEntry(GActor* a, const char* name);
#pragma use_lmw_stmw off

/* gActorTrailBuild (GActor_CreateTrail): near miss, 17 of 164 words differ.
 * The colour tail is gActorTrailSetColour inlined with a stack copy of a->color.
 * Only r6/r7 (trail list pointer vs. item offset) are swapped inside the
 * inlined loop. Paste into ../fn_80006CF8.c before gActorTrailRebuildFlaggedParts to test. */
static inline void GActor_SetTrailColorP(GActor* a, const GColor* c) {
    GChildList* list;
    s32 i;
    if (a == NULL || (list = a->children) == NULL) {
        return;
    }
    list->color = *c;
    for (i = 0; i < list->count; i++) {
#if TARGET_PC
    /* port: GActor_CreateTrail (gActorTrailBuild) sets x2 to 0 and then calls this; PPC divw by 0
       gives 0 for a non-negative dividend (Dolphin, no trap), x86 idiv raises
       EXCEPTION_INT_DIVIDE_BY_ZERO (Prologue turn 3 enemy phase, docs/port/WINDOWS.md) */
        s32 al = a->color.a - (list->x2 ? (a->color.a * i) / list->x2 : 0);
#else
        s32 al = a->color.a - (a->color.a * i) / list->x2;
#endif
        al = al * c->a / 255;
        gActorSetAlpha(list->items[i], al);
        gActorSetRgb(list->items[i], c->r, c->g, c->b);
    }
}

#pragma use_lmw_stmw on
/* GActor_CreateTrail */
void gActorTrailBuild(GActor* a, s32 n, u8 mode) {
    GRes48* r48 = GActor_Find48(a);
    void* save48 = r48->x48;
    GRes44* save44;
    s32 i;
    GActor* c;
    if (n == 0) {
        return;
    }
    if (mode != 1) {
        s32 cnt = 0;
        s32 j;
        for (j = 0; j < r48->entryCount; j++) {
            if (r48->entries[j].flags & 0x200) {
                cnt++;
            }
        }
        if (cnt == 0) {
            return;
        }
        r48->x48 = NULL;
    }
    save44 = a->x44;
    a->children = (GChildList*)heapAllocActive(0xC, lbl_80360AAC + 0x24, 0);
    a->children->mode = mode;
    a->children->count = n;
    a->children->x2 = 0;
#if TARGET_PC   /* items: 32-bit slots */
    a->children->items = (ptr32<GActor>*)heapAllocActive(n * 4, lbl_80360AAC + 0x24, 0);
#else
    a->children->items = (GActor**)heapAllocActive(n * 4, lbl_80360AAC + 0x24, 0);
#endif
    for (i = 0; i < n; i++) {
        c = gActorCreate();
        a->children->items[i] = c;
        c->parent = a;
        c->flags = a->flags;
        c->x84 = a->x84;
        c->x88 = a->x88;
        c->x82 = a->x82;
        gActorBuffersAllocate(c);
        gAnimPoseCopy(a, c);
    }
    {
        GColor col = a->color;
        GActor_SetTrailColorP(a, &col);
    }
    r48->x48 = save48;
    a->x44 = save44;
}
#pragma use_lmw_stmw off

