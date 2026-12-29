#include "game/names.h"
/* Round 18, functionally equal (regs level): gAnimClipRelocate (GAnim_Relocate). Self-contained: fn_8000BD3C.c with its exported bodies removed plus wip/fn_8000BC20.c. */
/* symcheck: (a) block 17: r3/r4 used the other way round in the chunk loop; the leftover in r3 only looks live because r3 counts as a return value and the function is void (clean with --ret=none). */
#include "game/rA_800068A0/types.h"

/* GAnim.c: resource acquire/release wrappers (fileLoadByName = resource get,
 * fileTableReleaseByHandle = release, fileTableGetFlags/fn_8023F7EC = get/set resource flags;
 * flag 0x400000 marks the data as already relocated by gAnimClipRelocate). */

typedef struct GAnim GAnim;

typedef struct GChunk {
    u32 type;
    void* data;
    struct GChunk* next;
} GChunk;

typedef struct GEvent {
    s32 frame;
    u8 x4[0xC];
} GEvent;


typedef struct GLayer {
    struct GActor* actor;
    GAnim* anim;
    GEvent* cur;
    u8 idx;
    u8 pad[3];
} GLayer;

typedef struct GActor {
    u8 x0[0x74];
    struct GActor* child;
} GActor;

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
GAnim* gAnimClipOpenDefault(void* res);

/* GAnim_GetEx */
GAnim* gAnimClipOpen(void* res, u32 x);

/* GAnim_Release */
void gAnimClipClose(GAnim* an);

/* GActor_GetAnimLayers */
s32 gAnimBlendTrackCursorsInit(GActor* a, GLayer* out);

/* GAnim_PopNextEvents: finds the earliest pending event frame over all layers
 * and pops the events at that frame into out[]. Returns the frame or -1. */
s32 gAnimBlendTrackCursorsNext(s32 n, GLayer* layers, GEvent** out);

/* gAnimClipRelocate (GAnim_Relocate): near miss, 12 of 71 words differ: inside the
 * chunk loop the chunk pointer is r4 instead of r3 (and the temp swapped).
 * Needs the types from ../fn_8000BD3C.c. */
#define RELOC(base, f) if ((base)->f != NULL) { (base)->f = (void*)((u32)(base)->f + (u32)(base)); }

/* GAnim_Relocate */
#if TARGET_PC
void fe10_ga_native(void* anim);
/* host: .ga to native order and relocated (port/rvl-extra/fmt_gs.cpp) */
void gAnimClipRelocate(GAnim* an) {
    fe10_ga_native(an);
}
#else
void gAnimClipRelocate(GAnim* an) {
    GChunk* c;
    if (an->flags & 8) {
        gAssertStub(lbl_80360B08, 0x287, lbl_80360B08 + 0x5E);
    }
    RELOC(an, x4);
    RELOC(an, events);
    RELOC(an, x24);
    RELOC(an, x28);
    RELOC(an, x2C);
    if (an->nChunks < 1) {
        an->chunks = NULL;
    }
    if (an->chunks != NULL) {
        c = an->chunks = (GChunk*)((u32)an->chunks + (u32)an);
        while (c != NULL) {
            c->data = (void*)((u32)c->data + (u32)an);
            if ((s32)c->type != 13) {
                ((void**)c->data)[1] = (u8*)c->data + 8;
            }
            if (c->next != NULL) {
                c->next = (GChunk*)((u32)c->next + (u32)an);
            }
            c = c->next;
        }
    }
}
#endif

