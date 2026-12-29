#include "game/names.h"
/* Round 18, exact: gAnimVisibilityTracksApply (hide nodes whose visibility key is 0). Self-contained: fn_8000DA60.c with its exported bodies removed plus the function. Fix: read the key header through a walking u16 pointer (n = *keys++; id = *keys++). */
#include "game/rA_800068A0/types.h"

/* GModel: node binding, relocation and hierarchy walks. */

typedef struct Vec { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
typedef struct GQuat { f32 x, y, z, w; } GQuat;

#if TARGET_PC
typedef struct GNode {   /* host: Wii layout; bit-fields in reverse order (clang allocates from bit 0, MWCC from bit 31) */
    FE10_P32(struct GNode) parent; /* 0x00 */
    FE10_P32(struct GNode) sibling; /* 0x04 */
    FE10_P32(struct GNode) child; /* 0x08 */
    u32 flags;              /* 0x0C */
    Mtx mtx;                /* 0x10 */
    u8 x40[0xEC - 0x40];
    u32 mode : 4;
    u32 xEC : 16;
    u32 idx : 12;           /* 0xEC */
    FE10_P32(char) name; /* 0xF0 */
} GNode;
#else
typedef struct GNode {
    struct GNode* parent;   /* 0x00 */
    struct GNode* sibling;  /* 0x04 */
    struct GNode* child;    /* 0x08 */
    u32 flags;              /* 0x0C */
    Mtx mtx;                /* 0x10 */
    u8 x40[0xEC - 0x40];
    u32 idx : 12;           /* 0xEC */
    u32 xEC : 16;
    u32 mode : 4;
    char* name;             /* 0xF0 */
} GNode;
#endif

#if TARGET_PC
typedef struct GModelH {
    u32 flags;
    u32 strings;
    s32 count;
    FE10_P32(GNode) nodes;
} GModelH;
#else
typedef struct GModelH {
    u32 flags;
    u32 strings;
    s32 count;
    GNode* nodes;
} GModelH;
#endif

typedef struct KeyX {
    u8 pad[0xC];
    f32 x, y, z;
    u8 pad18[0x54];
    GQuat q;       /* 0x6C */
} KeyX;

extern void matrixFromEulerDegrees(Mtx, int, f32, f32, f32);
extern void fn_803135A8(GQuat*, const Mtx);
extern void fn_80313774(const GQuat*, const GQuat*, GQuat*, f32);

void gAnimBoneRotationBlend(GModelH* m, GNode* n, KeyX* k, GQuat* out, f32 t);

extern int nameHasTag(const char*, const char*);

#pragma use_lmw_stmw on
void gAnimSkeletonRelocate(GModelH* m);
#pragma use_lmw_stmw off

extern void matrixStripRotation(const Mtx, Mtx);
extern int fn_80312494(const Mtx, Mtx);
extern void fn_80312DB4(const Mtx, const Vec*, Vec*);
extern void matrixTranslationOnly(const Mtx, Mtx);
extern void matrixCopyWithoutTranslation(const Mtx, Mtx);
extern void fn_80312378(const Mtx, const Mtx, Mtx);
extern void fn_80312344(const Mtx, Mtx);

void gAnimNodeWorldMatricesBuild(GNode* n, Mtx* buf, Mtx* out);

#pragma push
#pragma inline_depth(1)
void gAnimNodeWorldToLocalMatrices(GNode* n, Mtx* buf);
#pragma pop

extern void fn_8031292C(Mtx, f32, f32, f32);

/* Hierarchy scale: recursive; d counts depth, siblings are visited only below
 * the root. gAnimNodeSubtreeHide carries the same walk inlined three levels deep. */
#pragma push
#pragma inline_depth(2)
#pragma use_lmw_stmw on
void gAnimNodeSubtreeConcat(GNode* n, Mtx* buf, const Mtx m, int d);
#pragma use_lmw_stmw off
#pragma pop


#define CALL gAnimNodeSubtreeConcat
static inline void lv2(GNode* g, Mtx* buf, const Mtx m, int d0, int d1) {
    fn_80312378(m, buf[g->idx], buf[g->idx]);
    if (g->child != 0) {
        CALL(g->child, buf, m, d0);
    }
    if (g->sibling != 0) {
        CALL(g->sibling, buf, m, d1);
    }
}
void gAnimNodeSubtreeHide(GNode* n, Mtx* buf);

/* GAnim chunk list: {type, data, next}. */
#if TARGET_PC
typedef struct AChunk { s32 type; FE10_P32(void) data; FE10_P32(struct AChunk) next; } AChunk;
#else
typedef struct AChunk { s32 type; void* data; struct AChunk* next; } AChunk;
#endif
#if TARGET_PC
typedef struct AList { FE10_P32(AChunk) head; } AList;
#else
typedef struct AList { AChunk* head; } AList;
#endif
typedef struct AFrame { u16 frame; s16 val; } AFrame;
#if TARGET_PC
typedef struct ASet { u16 count; FE10_P32(u16) offs; } ASet;
#else
typedef struct ASet { u16 count; u16* offs; } ASet;
#endif

static inline s32 searchKey(AFrame* keys, s32 frame, s32 n) {
    s32 lo;
    s32 hi;
    s32 mid;
    if (n == 0) {
        return -1;
    }
    hi = n - 1;
    lo = 0;
    while (lo <= hi) {
        mid = lo + ((hi - lo) >> 1);
        if (keys[mid].frame < frame) {
            lo = mid + 1;
        } else if (keys[mid].frame > frame) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (hi < 0) {
        return -1;
    }
    if (lo > n - 1) {
        return n - 1;
    }
    if (keys[lo].frame <= frame) {
        return lo;
    }
    return lo - 1;
}

static inline void* findChunk(AList* l, s32 type) {
    AChunk* c;
    if (l != 0) {
        for (c = l->head; c != 0; c = c->next) {
            if (c->type == type) {
                return c->data;
            }
        }
    }
    return 0;
}

extern GNode* gAnimSkeletonNodeAt(void*, u16);

void gAnimVisibilityTracksApply(void* model, AList* a, Mtx* buf, f32 frame);

/* gAnimVisibilityTracksApply: near miss, 7 of 127 words differ. Depends on types and helpers from ../fn_8000DA60.c; goes there in address order. */
void gAnimVisibilityTracksApply(void* model, AList* a, Mtx* buf, f32 frame) {
#if TARGET_PC
    ASet* set = (ASet*)findChunk(a, 0);
#else
    ASet* set = findChunk(a, 0);
#endif
    int i;
    if (set != 0) {
        for (i = 0; i < set->count; i++) {
            u16 off = set->offs[i];
            u16* keys = off == 0xFFFF ? 0 : (u16*)((u8*)set + off);
            u16 n = *keys++;
            u16 id = *keys++;
            if (n != 0) {
                s32 k = searchKey((AFrame*)keys, frame, n);
                s16 v = k < 0 ? ((AFrame*)keys)[0].val : ((AFrame*)keys)[k].val;
                if (v == 0) {
                    GNode* node = gAnimSkeletonNodeAt(model, id);
                    if (!(node->flags & 0x10000000)) {
                        Mtx m;
                        fn_8031292C(m, 0.0f, 0.0f, 0.0f);
                        fn_80312378(buf[id], m, buf[id]);
                        node->flags |= 0x4000000;
                    }
                }
            }
        }
    }
}
