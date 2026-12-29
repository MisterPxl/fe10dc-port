#include "game/names.h"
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

#if TARGET_PC
/* host: the buffer slots x60..x6C are 32-bit (FE10_P32); callers pass their address */
static inline void GActor_FreeBuf(GActor* a, void* slot) {
    u32* pp = (u32*)slot;
    if (*pp != 0) {
        if (a->flags & 0x40000) {
            gameHeapFree(fe10_p32(*pp));
            *pp = 0;
        }
        if (a->flags & 0x80000) {
            heapFreeAligned(fe10_p32(*pp));
        }
        gameHeapFree(fe10_p32(*pp));
        *pp = 0;
    }
}
#else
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
#endif

f32 animTimeScaleGet(void) {
    return lbl_804CA040;
}

void animTimeScaleSet(f32 v) {
    lbl_804CA040 = v;
}

f32 gAnimScaledSpeed(GActor* a) {
    return a->scale * animTimeScaleGet();
}

/* GActor_Init */
GActor* gModelInstanceReset(GActor* a) {
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x2B, lbl_80360AAC + 9);
    }
    a->flags = 0;
    a->parent = NULL;
    a->model = NULL;
    a->x44 = NULL;
    a->x48 = NULL;
    a->x4C = NULL;
    a->x50 = NULL;
    a->x60 = NULL;
    a->x64 = NULL;
    a->x68 = NULL;
    a->x6C = NULL;
    a->x54 = 0;
    a->x58 = 0.0f;
    a->scale = 1.0f;
    a->child = NULL;
    a->x78 = 1.0f;
    a->color.r = 0x80;
    a->color.g = 0x80;
    a->color.b = 0x80;
    a->color.a = 0xFF;
    a->x80 = 0xFF;
    a->x81 = -1;
    a->x82 = 0x80;
    a->children = NULL;
    a->x84 = 0;
    a->x88 = 0;
    a->keys[0].id = 0xFFFF;
    a->keys[0].val = 0;
    a->keys[1].id = 0xFFFF;
    a->keys[1].val = 0;
    a->keys[2].id = 0xFFFF;
    a->keys[2].val = 0;
    a->keys[3].id = 0xFFFF;
    a->keys[3].val = 0;
    gWordSetAtZero(a->xC, 7);
    fn_80312318(a->x10);
    return a;
}

/* GActor_New */
GActor* gActorCreate(void) {
    GActor* a = (GActor*)heapAllocActive(0x9C, lbl_80360AAC + 0x24, 0);
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x5D, lbl_80360AAC + 0x25);
    }
    gModelInstanceReset(a);
    a->flags |= 1;
    return a;
}

void gActorReset(GActor* a) {
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x67, lbl_80360AAC + 9);
    }
    gModelInstanceReset(a);
}

/* GActor_Delete */
void gActorDestroy(GActor* a) {
    gActorTearDown(a);
    if (a->flags & 1) {
        gameHeapFree(a);
    }
}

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

void gActorBuffersAllocate(GActor* a) {
    GModel* model;
    GRes48* r48;
    GRes50* r50;
    GRes44* r44;
    s32 j;
    s32 i;
    GNode* node;

    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x91, lbl_80360AAC + 9);
    }
    GActor_FreeBuf(a, (void**)&a->x60);
#if TARGET_PC
    GActor_FreeBuf(a, &a->x64);
#else
    GActor_FreeBuf(a, &a->x64);
#endif
    GActor_FreeBuf(a, (void**)&a->x68);
    GActor_FreeBuf(a, (void**)&a->x6C);

    model = GActor_FindModel(a);
    r48 = GActor_Find48(a);
    r50 = GActor_Find50(a);
    r44 = GActor_Find44(a);

    if (model != NULL) {
        a->x60 = (Mtx30*)GActor_Alloc(a, model->nodeCount * 0x30);
        i = 0;
        j = 0;
        node = model->nodes;
        for (; i < model->nodeCount; i++, node++) {
            fn_80312344(node->mtx, (u8*)a->x60 + j);
            j += 0x30;
        }
    }
    if (r48 != NULL && r48->x48 != NULL) {
        s32 n = gActorSkinBufferSize(r48->x48);
        s32 size;
        a->x64 = GActor_Alloc(a, model->nodeCount * 0x30);
        size = n * 2;
#if TARGET_PC
        a->x68 = (u8*)GActor_Alloc(a, size);
#else
        a->x68 = GActor_Alloc(a, size);
#endif
        DCFlushRange(a->x64, model->nodeCount * 0x30);
        DCFlushRange(a->x68, size);
    }
    if (r50 != NULL && (r50->flags & 1)) {
        u32 n6 = r48->x4C * 6;
        u32 n3 = r48->x4E * 3;
        a->x6C = (u8*)GActor_Alloc(a, n6 + n3);
        a->x70 = a->x6C + n6;
    }
    if (r44 != NULL) {
        a->x58 = r44->start;
    }
    gParticleSystemBuild(a);
}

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
void gActorTearDown(GActor* a) {
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0xD8, lbl_80360AAC + 9);
    }
    if (a->parent != NULL && a->parent->child == a) {
        a->parent->child = NULL;
    }
    if (a->child != NULL) {
        gActorDestroy(a->child);
        a->child = NULL;
    }
    if (a->children != NULL) {
        GActor_FreeChildren(a);
        a->children = NULL;
    }
    GActor_FreeBuf(a, (void**)&a->x60);
#if TARGET_PC
    GActor_FreeBuf(a, &a->x64);
#else
    GActor_FreeBuf(a, &a->x64);
#endif
    GActor_FreeBuf(a, (void**)&a->x68);
    GActor_FreeBuf(a, (void**)&a->x6C);
    if (a->model != NULL) {
        gAnimSkeletonClose(a->model);
    }
    if (a->x48 != NULL) {
        gModelResourceRelease(a->x48);
    }
    if (a->x4C != NULL) {
        sheetHandleRelease(a->x4C);
    }
    if (a->x44 != NULL) {
        gAnimClipClose(a->x44);
    }
    gParticleStateFree(a);
    a->x64 = NULL;
    a->x60 = NULL;
    a->x68 = NULL;
    a->x6C = NULL;
    a->model = NULL;
    a->x48 = NULL;
    a->x4C = NULL;
    a->x44 = NULL;
    a->x54 = 0;
}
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
s32 gActorFindBoneByName(GActor* a, const char* name) {
    GModel* model = GActor_FindModel(a);
    GNode* node = model->nodes;
    s32 i;
    if (name != NULL) {
        for (i = 0; i < model->nodeCount; i++, node++) {
            if ((node->flags & 0x80000000) && nameHasTag(node->name, name)) {
                return i;
            }
        }
    }
    return -1;
}

/* GActor_GetNodeWorldPos */
Vec gActorBoneWorldPosition(GActor* a, s32 idx) {
    GNode* node;
    Mtx30* buf;
    Mtx anim;
    Mtx local;
    Mtx m;

    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x130, lbl_80360AAC + 9);
    }
    {
    Vec v = {0};
    node = GModel_GetNode(GActor_FindModel(a), idx);
    if (node != NULL) {
        buf = GActor_FindMtxBuf(a);
        objectLocalMatrixBuild(a->xC, local);
        fn_80312344(&buf[idx], anim);
        if (node->flags & 0x80) {
            v.x = node->pos.x;
            v.y = node->pos.y;
            v.z = node->pos.z;
        } else {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
        }
        fn_80312378(local, anim, m);
        fn_80312DB4(m, &v, &v);
    }
    return v;
    }
}

/* GActor_GetNodeMtx */
void gActorBoneSocketWorldPlace(GActor* a, s32 idx, Mtx out) {
    Mtx30* buf = GActor_FindMtxBuf(a);
    objectLocalMatrixBuild(a->xC, out);
#if TARGET_PC
    fn_80312378(out, *(Mtx*)&buf[idx], out);
#else
    fn_80312378(out, (void*)&buf[idx], out);
#endif
}

/* GActor_GetNode */
GNode* gActorBoneAt(GActor* a, s32 idx) {
    return GModel_GetNode(GActor_FindModel(a), idx);
}

/* GActor_GetNodeScale */
f32 gActorBoneWorldScale(GActor* a, s32 idx) {
    Mtx30* buf = GActor_FindMtxBuf(a);
    Vec v;
    Mtx m;
    objectLocalMatrixBuild(a->xC, m);
#if TARGET_PC
    fn_80312378(m, *(Mtx*)&buf[idx], m);
#else
    fn_80312378(m, (void*)&buf[idx], m);
#endif
    matrixCopyWithoutTranslation(m, m);
    v = lbl_80360AA0;
    fn_803134C4(&v, &v);
    fn_80312DB4(m, &v, &v);
    return fn_80313508(&v);
}

/* GActor_SetNodeFlags */
void gActorBonesSetFlags(GActor* a, u32 mask) {
    GModel* model = GActor_FindModel(a);
    GNode* node;
    s32 i;
    if (model == NULL) {
        return;
    }
    node = model->nodes;
    for (i = 0; i < model->nodeCount; i++, node++) {
        node->flags |= mask;
    }
}

/* GActor_ClearNodeFlags */
void gActorBonesClearFlagsFromChain(GActor* a, u32 mask) {
    GModel* model = GActor_FindModel(a);
    GNode* node;
    s32 i;
    if (model == NULL) {
        return;
    }
    node = model->nodes;
    for (i = 0; i < model->nodeCount; i++, node++) {
        node->flags &= ~mask;
    }
}

#pragma use_lmw_stmw on
/* GActor_SetNodeModeAlt */
void gActorBonesShiftStateSet(GActor* a, BOOL on) {
    GModel* model = GActor_FindModel(a);
    GNode* node;
    s32 i;
    if (model != NULL) {
        node = model->nodes;
        for (i = 0; i < model->nodeCount; i++, node++) {
            if (on) {
                switch (node->mode) {
                case 1: node->mode = 7; break;
                case 2: node->mode = 8; break;
                case 3: node->mode = 9; break;
                case 4: node->mode = 10; break;
                case 5: node->mode = 11; break;
                case 6: node->mode = 12; break;
                }
            } else {
                switch (node->mode) {
                case 7: node->mode = 1; break;
                case 8: node->mode = 2; break;
                case 9: node->mode = 3; break;
                case 10: node->mode = 4; break;
                case 11: node->mode = 5; break;
                case 12: node->mode = 6; break;
                }
            }
        }
    }
}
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
void gActorPoseUpdate(GActor* a) {
    GModel* model;
    GRes48* r48;
    GRes50* r50;
    Mtx30* mtx;
    void* buf64;
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x1D2, lbl_80360AAC + 9);
    }
    if (a->x60 != NULL) {
        model = GActor_FindModel(a);
        GActor_Find44(a);
        r48 = GActor_Find48(a);
        r50 = GActor_Find50(a);
        mtx = GActor_FindMtxBuf(a);
        buf64 = GActor_Find64(a);
        gAnimModelUpdate(a);
        gAnimNodeWorldMatricesBuild(model->nodes, mtx, buf64);
        if (r50 != NULL) {
            modelMorphApply(a);
        }
        if (r48 != NULL && r48->x48 != NULL) {
            gActorSkinVerticesCompute(a);
        }
        if (a->x54 != 0) {
            gParticleAnimStep(a);
        }
    }
}
#pragma use_lmw_stmw off

void gActorPoseUpdateNoSkin(GActor* a) {
    GRes48* r48;
    void* save48;
    u32 save54;
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x1F7, lbl_80360AAC + 9);
    }
    r48 = GActor_Find48(a);
    save48 = r48->x48;
    save54 = a->x54;
    r48->x48 = NULL;
    a->x54 = 0;
    gActorPoseUpdate(a);
    r48->x48 = save48;
    a->x54 = save54;
}

void gActorUpdateAndQueueDraw(GActor* a) {
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x20C, lbl_80360AAC + 9);
    }
    gActorPoseUpdate(a);
    gModelQueueLayers(a);
}

GModel* gActorOwnerSkeleton(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->model != NULL) {
            return a->model;
        }
    }
    return NULL;
}

GRes44* gActorOwnerClip(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x44 != NULL) {
            return a->x44;
        }
    }
    return NULL;
}

GRes48* gActorOwnerMeshData(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x48 != NULL) {
            return a->x48;
        }
    }
    return NULL;
}

void* gActorOwnerTexturePack(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x4C != NULL) {
            return a->x4C;
        }
    }
    return NULL;
}

GRes50* gActorOwnerMorphData(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x50 != NULL) {
            return a->x50;
        }
    }
    return NULL;
}

u8* gActorSkinVertexBuffer(GActor* a) {
    u8* buf;
    for (; a != NULL; a = a->parent) {
        if (a->x68 != NULL) {
            buf = a->x68;
            goto found;
        }
    }
    return NULL;
found:
    if (gCameraGetActive()[3] & 1) {
        buf += gActorSkinBufferSize(GActor_Find48(a)->x48) & ~3;
    }
    return buf;
}

u8* gActorInheritedVertexBuffer(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x6C != NULL) {
            return a->x6C;
        }
    }
    return NULL;
}

u8* gActorInheritedNormalBuffer(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x70 != NULL) {
            return a->x70;
        }
    }
    return NULL;
}

Mtx30* gActorInheritedPoseMatrices(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x60 != NULL) {
            return a->x60;
        }
    }
    return NULL;
}

void* gActorInheritedBoneMatrices(GActor* a) {
    for (; a != NULL; a = a->parent) {
        if (a->x64 != NULL) {
            return a->x64;
        }
    }
    return NULL;
}


f32 gAnimGetTime(GActor* a) {
    return a->x58;
}

f32 gAnimGetWeight(GActor* a) {
    return a->x78;
}

/* GActor_SetMtx */
void gActorSetMatrix(GActor* a, Mtx m) {
    fn_80312344(m, a->x10);
}

/* GActor_SetFrame */
void gAnimSetTime(GActor* a, f32 frame) {
    GRes44* anim = GActor_Find44(a);
    GKeySet* ks;
    if (anim != NULL) {
        a->flags &= ~2;
        if (frame < 0.0f || frame > anim->end) {
            frame = anim->end;
            a->flags |= 2;
        }
        if (frame < anim->start) {
            frame = anim->start;
        }
        a->keys[0].id = 0xFFFF;
        a->keys[0].val = 0;
        a->keys[1].id = 0xFFFF;
        a->keys[1].val = 0;
        a->keys[2].id = 0xFFFF;
        a->keys[2].val = 0;
        a->keys[3].id = 0xFFFF;
        a->keys[3].val = 0;
        ks = gAnimEventEntryAtTime(anim, frame);
        if (ks != NULL) {
            s32 i;
            for (i = 0; i < ks->count; i++) {
                a->keys[i].id = ks->keys[i].id;
                a->keys[i].val = ks->keys[i].val;
            }
        }
        a->x58 = frame;
        gParticleEmittersSetTime(a, frame);
    }
}

/* GActor_SetFrameById */
BOOL gAnimSeekToEventAfter(GActor* a, u32 id) {
    s32 idx;
    if (id == 0xFFFF) {
        return 0;
    }
    idx = gAnimKeyEventAfter(GActor_Find44(a), -1, id);
    if (idx < 0) {
        return 0;
    }
    gAnimSetTime(a, idx);
    return 1;
}

/* GActor_SetScale */
void gAnimSetSpeed(GActor* a, f32 scale) {
    if (a == NULL) {
        return;
    }
    a->scale = scale;
}

/* GActor_PushAnim: keeps up to 4 blended animation layers in the child chain */
void gActorBlendCreate(GActor* a, GRes44* anim) {
    s32 n;
    GActor* c;
    GActor* prev;
    GActor* last;
    if (a == NULL) {
        gAssertStub(lbl_80360AAC, 0x3D6, lbl_80360AAC + 0x42);
    }
    n = 1;
    for (c = a; (c = c->child) != NULL;) {
        n++;
    }
    if (n == 4) {
        prev = a;
        last = a;
        while (last->child != NULL) {
            prev = last;
            last = last->child;
        }
        if (prev != last) {
            gActorDestroy(last);
            prev->child = NULL;
        }
    }
    c = gActorCreate();
    {
        GActor* tmp = a->child;
        a->child = c;
        c->child = tmp;
    }
    c->x58 = a->x58;
    c->scale = a->scale;
    c->x78 = a->x78;
    c->x44 = a->x44;
    c->parent = a;
    c->flags = (c->flags | (a->flags & 0x34)) & ~2;
    fn_80312344(a->x10, c->x10);
    a->x78 = 0.0f;
    a->scale = 1.0f;
    a->x44 = anim;
    gAnimSetTime(a, 0.0f);
}

/* GActor_DeleteChain. Self-recursion is inlined exactly 3 levels deep in the
 * original; inline_depth(3) reproduces that. */
#pragma push
#pragma inline_depth(3)
void gActorBlendChainDestroy(GActor* a) {
    if (a != NULL) {
        if (a->child != NULL) {
            gActorBlendChainDestroy(a->child);
            a->child = NULL;
        }
        gActorTearDown(a);
        if (a->flags & 1) {
            gameHeapFree(a);
        }
    }
}
#pragma pop

/* GActor_HasKey */
BOOL gActorHasEventId(GActor* a, u16 id) {
    GKey* k = a->keys;
    s32 i;
    for (i = 0; i < 4; i++, k++) {
        if (k->id == id) {
            return 1;
        }
    }
    return 0;
}

/* GActor_GetKeyValue */
s32 gActorEventSlotValue(GActor* a, u16 id) {
    GKey* k = a->keys;
    s32 i;
    for (i = 0; i < 4; i++, k++) {
        if (k->id == id) {
            return k->val;
        }
    }
    return -1;
}

/* GActor_FindKeyInList */
u16 gActorTagIdsFindInList(GActor* a, const u16* list) {
    s32 i;
    for (i = 0; i < 4; i++) {
        u16 id = a->keys[i].id;
        if (id != 0xFFFF) {
            const u16* p;
            for (p = list; *p != 0xFFFF; p++) {
                if (*p == id) {
                    return id;
                }
            }
        }
    }
    return 0xFFFF;
}

s32 gAnimChainFirstEventTime(GActor* a, u32 id) {
    return gAnimKeyEventAfter(GActor_Find44(a), -1, id);
}

s32 gAnimChainPrevEventTime(GActor* a, s32 x, s32 y) {
    return gAnimKeyEventBefore(GActor_Find44(a), x, y);
}

s32 gAnimChainNextEventTime(GActor* a, s32 x, u32 id) {
    return gAnimKeyEventAfter(GActor_Find44(a), x, id);
}

/* GActor_HasAnyKey */
BOOL gActorHasAnyEvent(GActor* a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (a->keys[i].id != 0xFFFF) {
            return 1;
        }
    }
    return 0;
}

/* GActor_SetColor */
void gActorSetRgb(GActor* a, s32 r, s32 g, s32 b) {
    a->color.r = r;
    a->color.g = g;
    a->color.b = b;
}

/* GActor_SetAlpha */
void gActorSetAlpha(GActor* a, u8 alpha) {
    a->color.a = alpha;
    if (alpha != 0xFF) {
        a->flags |= 0x100;
    } else {
        a->flags &= ~0x100;
    }
}

void gActorSetParent(GActor* a, GActor* parent) {
    a->parent = parent;
}

void gActorSetDrawPriority(GActor* a, u8 v) {
    a->x82 = v;
}

void gActorLightGroupSet(GActor* a, s8 v) {
    a->x81 = v;
}

void gActorSetAltAlpha(GActor* a, u8 v) {
    a->x80 = v;
}

/* GActor_SetAnimRes */
void gActorClipSwap(GActor* a, void* src) {
    GRes44* old = a->x44;
    GRes44* anim = gAnimClipOpen(src, 0);
    if (anim != a->x44) {
        a->x44 = anim;
        if (a->scale < 0.0f) {
            gAnimSetTime(a, anim->end);
        } else {
            gAnimSetTime(a, anim->start);
        }
    }
    if (old != NULL) {
        gAnimClipClose(old);
    }
}

void gActorMaterialsReplace(GActor* a, void* src) {
    GRes48* old = a->x48;
    GRes48* r = gModelResourceOpenMode(src, 0);
    if (r != a->x48) {
        a->x48 = r;
    }
    if (old != NULL) {
        gModelResourceRelease(old);
    }
}

void gActorSkeletonReplace(GActor* a, void* src) {
    GModel* old = a->model;
    GModel* r = gAnimSkeletonOpen(src, 0);
    if (r != a->model) {
        a->model = r;
    }
    if (old != NULL) {
        gAnimSkeletonClose(old);
    }
}

void gActorSheetReplaceWithPalette(GActor* a, void* src) {
    void* old = a->x4C;
    void* r = sheetLoadWithPalette(src, 0);
    if (r != a->x4C) {
        a->x4C = r;
    }
    if (old != NULL) {
        sheetHandleRelease(old);
    }
}

void gActorClipSwapMode(GActor* a, void* src, u32 x) {
    GRes44* old = a->x44;
    GRes44* anim = gAnimClipOpen(src, x);
    if (anim != a->x44) {
        a->x44 = anim;
        if (a->scale < 0.0f) {
            gAnimSetTime(a, anim->end);
        } else {
            gAnimSetTime(a, anim->start);
        }
    }
    if (old != NULL) {
        gAnimClipClose(old);
    }
}

void gActorMaterialsReplaceMode(GActor* a, void* src, u32 x) {
    GRes48* old = a->x48;
    GRes48* r = gModelResourceOpenMode(src, x);
    if (r != a->x48) {
        a->x48 = r;
    }
    if (old != NULL) {
        gModelResourceRelease(old);
    }
}

void gActorSkeletonReplaceMode(GActor* a, void* src, u32 x) {
    GModel* old = a->model;
    GModel* r = gAnimSkeletonOpen(src, x);
    if (r != a->model) {
        a->model = r;
    }
    if (old != NULL) {
        gAnimSkeletonClose(old);
    }
}

void gActorSheetReplaceWithPaletteIndex(GActor* a, void* src, u32 x) {
    void* old = a->x4C;
    void* r = sheetLoadWithPalette(src, x);
    if (r != a->x4C) {
        a->x4C = r;
    }
    if (old != NULL) {
        sheetHandleRelease(old);
    }
}

/* GActor_CopyPose */
void gAnimPoseCopy(GActor* src, GActor* dst) {
    GModel* model;
    s32 i;
    if (src == NULL || dst == NULL) {
        return;
    }
    model = GActor_FindModel(src);
    for (i = 0; i < model->nodeCount; i++) {
        fn_80312344(&src->x60[i], &dst->x60[i]);
    }
    if (src->x64 != NULL && dst->x64 != NULL) {
        for (i = 0; i < model->nodeCount; i++) {
            fn_80312344(&((Mtx30*)src->x64)[i], &((Mtx30*)dst->x64)[i]);
        }
        gActorSkinVerticesCompute(dst);
    }
    fn_80312344(src->x10, dst->x10);
    if (src->x54 != 0) {
        gParticleGroupsCopy(src, dst);
    }
    dst->x58 = src->x58;
}


#pragma use_lmw_stmw on
/* GActor_ResetTrail */
void gActorTrailRebuildFlaggedParts(GActor* a, s32 n) {
    if (a != NULL) {
        GActor_FreeChildren(a);
        gActorTrailBuild(a, n, 0);
    }
}

/* GActor_ResetTrailMode1 */
void gActorTrailRebuildWhole(GActor* a, s32 n) {
    if (a != NULL) {
        GActor_FreeChildren(a);
        gActorTrailBuild(a, n, 1);
    }
}
#pragma use_lmw_stmw off

/* GActor_SetTrailColor */
void gActorTrailSetColour(GActor* a, const GColor* c) {
    GChildList* list;
    s32 i;
    if (a == NULL || (list = a->children) == NULL) {
        return;
    }
    list->color = *c;
    for (i = 0; i < list->count; i++) {
#if TARGET_PC
    /* port: x2 can be 0 (see gActorTrailBuild): PPC divw by 0 gives 0, x86 traps */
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
/* GActor_DeleteTrail */
void gActorTrailFree(GActor* a) {
    s32 i;
    if (a == NULL || a->children == NULL) {
        return;
    }
    for (i = 0; i < a->children->count; i++) {
        gActorDestroy(a->children->items[i]);
        a->children->items[i] = NULL;
    }
    gameHeapFree(a->children->items);
    a->children->items = NULL;
    gameHeapFree(a->children);
    a->children = NULL;
}
#pragma use_lmw_stmw off


/* GActor_FindNodeByName2 */
s32 gActorBoneIndexByName(GActor* a, const char* name) {
    s32 n;
    GModel* model = GActor_FindModel(a);
    GNode* node = model->nodes;
    s32 i;
    if (name != NULL) {
        n = model->nodeCount;
        for (i = 0; i < n; i++, node++) {
            if (node->name != NULL && fn_80291188(node->name, name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

/* GActor_SetEntryFlags */
void gActorMeshPartsSetFlags(GActor* a, u16 mask) {
    GRes48* r = GActor_Find48(a);
    GEntry20* e = r->entries;
    s32 i;
    for (i = 0; i < r->entryCount; i++, e++) {
        e->flags |= mask;
    }
}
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
GEntry20* gAnimAncestorFindEntry(GActor* a, const char* name) {

    u16 n;
    GRes48* r;
    s32 i;
    GEntry20* e;

    fd(a, &r);
    if (name != NULL) {
        n = r->entryCount;
        for (i = 0; i < n; i++) {
            e = &r->entries[i];
            if (e->name != NULL && fn_80291480(e->name, name)) {
                return e;
            }
        }
    }
    return NULL;
}
#pragma use_lmw_stmw off
