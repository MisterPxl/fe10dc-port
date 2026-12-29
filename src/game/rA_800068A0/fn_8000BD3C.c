#include "game/names.h"
#include "game/rA_800068A0/types.h"

/* GAnim.c: resource acquire/release wrappers (fileLoadByName = resource get,
 * fileTableReleaseByHandle = release, fileTableGetFlags/fn_8023F7EC = get/set resource flags;
 * flag 0x400000 marks the data as already relocated by gAnimClipRelocate). */

typedef struct GAnim GAnim;

#if TARGET_PC
typedef struct GChunk {
    u32 type;
    FE10_P32(void) data;
    FE10_P32(struct GChunk) next;
} GChunk;
#else
typedef struct GChunk {
    u32 type;
    void* data;
    struct GChunk* next;
} GChunk;
#endif

typedef struct GEvent {
    s32 frame;
    u8 x4[0xC];
} GEvent;


#if TARGET_PC
typedef struct GLayer {
    FE10_P32(struct GActor) actor;
    FE10_P32(GAnim) anim;
    FE10_P32(GEvent) cur;
    u8 idx;
    u8 pad[3];
} GLayer;
#else
typedef struct GLayer {
    struct GActor* actor;
    GAnim* anim;
    GEvent* cur;
    u8 idx;
    u8 pad[3];
} GLayer;
#endif

#if TARGET_PC
typedef struct GActor {
    u8 x0[0x74];
    FE10_P32(struct GActor) child;
} GActor;
#else
typedef struct GActor {
    u8 x0[0x74];
    struct GActor* child;
} GActor;
#endif

#if TARGET_PC
struct GAnim {
    FE10_P32(GChunk) chunks;     FE10_P32(void) x4;
    u8 nChunks;         /* 0x08 */
    u8 x9[3];
    u32 flags;          /* 0x0C */
    u8 x10[0xC];
    s32 nEvents;        FE10_P32(GEvent) events;     FE10_P32(void) x24;
    FE10_P32(void) x28;
    FE10_P32(void) x2C;
};
#else
struct GAnim {
    GChunk* chunks;     /* 0x00 */
    void* x4;
    u8 nChunks;         /* 0x08 */
    u8 x9[3];
    u32 flags;          /* 0x0C */
    u8 x10[0xC];
    s32 nEvents;        /* 0x1C */
    GEvent* events;     /* 0x20 */
    void* x24;
    void* x28;
    void* x2C;
};
#endif

extern GAnim* fileLoadByName(void* res, u32 x);
#if TARGET_PC
extern FE10_PROTO void fileTableReleaseByHandle(unsigned int);
#else
extern void fileTableReleaseByHandle(void* res);
#endif
extern u32 fileTableGetFlags(void* res);
extern void fileTableSetFlags(void* res, u32 flags);
extern void gAnimClipRelocate(GAnim* an); /* GAnim_Relocate, see wip/ */
extern GAnim* gActorOwnerClip(GActor* a);
extern char lbl_80360B08[];
extern void gAssertStub(const char* file, int line, const char* msg);

/* GAnim_Get */
GAnim* gAnimClipOpenDefault(void* res) {
    GAnim* an;
    if (res == NULL) {
        an = NULL;
    } else {
        an = fileLoadByName(res, 0);
        if (!(fileTableGetFlags(res) & 0x400000)) {
            gAnimClipRelocate(an);
            fileTableSetFlags(res, 0x400000);
        }
    }
    return an;
}

/* GAnim_GetEx */
GAnim* gAnimClipOpen(void* res, u32 x) {
    GAnim* an;
    if (res == NULL) {
        return NULL;
    }
    an = fileLoadByName(res, x);
    if (!(fileTableGetFlags(res) & 0x400000)) {
        gAnimClipRelocate(an);
        fileTableSetFlags(res, 0x400000);
    }
    return an;
}

/* GAnim_Release */
void gAnimClipClose(GAnim* an) {
#if TARGET_PC
    fileTableReleaseByHandle(fe10_c32(an));
#else
    fileTableReleaseByHandle(an);
#endif
}

/* GActor_GetAnimLayers */
s32 gAnimBlendTrackCursorsInit(GActor* a, GLayer* out) {
    s32 n = 0;
    for (; a != NULL; a = a->child) {
        out[n].actor = a;
        out[n].anim = gActorOwnerClip(a);
        out[n].cur = out[n].anim->events;
        out[n].idx = 0;
        n++;
    }
    return n;
}

/* GAnim_PopNextEvents: finds the earliest pending event frame over all layers
 * and pops the events at that frame into out[]. Returns the frame or -1. */
s32 gAnimBlendTrackCursorsNext(s32 n, GLayer* layers, GEvent** out) {
    s32 i;
    GLayer* l;
    GEvent* e;
    s32 best;
    best = 10000;
    l = layers;
    for (i = 0; i < n; i++, l++) {
        e = l->cur;
        if (e != NULL && e->frame < best) {
            best = e->frame;
        }
    }
    if (best == 10000) {
        return -1;
    }
    for (i = 0; i < n; i++, layers++, out++) {
        if (layers->cur == NULL || best != layers->cur->frame) {
            *out = NULL;
        } else {
            *out = layers->cur;
            layers->cur++;
            if (++layers->idx == layers->anim->nEvents) {
                layers->cur = NULL;
            }
        }
    }
    return best;
}
