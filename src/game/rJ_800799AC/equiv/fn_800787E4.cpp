#include "game/names.h"
/* heapDestroyCurrent: functionally equal (regs level per tools/check_regs.py; registers differ from the original). Heap table dump/sort. From wip/fn_800785FC.cpp. */
/* Game heaps: a table of 16 named heaps, each a sorted free list of 32-byte-aligned blocks. */
#include "game/rJ_800799AC/types.h"

struct Heap;

#if TARGET_PC
struct Block {
    u32 v0;
    u32 v4;
    FE10_P32(Block) prev;  FE10_P32(Block) next;  /* 0x0C */
    int size;     FE10_P32(Heap) heap;   /* 0x14 */
    u8 p18[8];
};
#else
struct Block {
    u32 v0;
    u32 v4;
    Block* prev;  /* 0x08 */
    Block* next;  /* 0x0C */
    int size;     /* 0x10 negative before alloc means from the top */
    Heap* heap;   /* 0x14 */
    u8 p18[8];
};
#endif

#if TARGET_PC
struct Heap {
    u32 magic;    /* 0x00 "HEAP" */
    char name[12]; FE10_P32(Heap) below;  FE10_P32(Block) used;  FE10_P32(Block) free;  /* 0x18 */
    u32 size;     /* 0x1C */
    u8 p20[0x2C - 0x20];
    u32 v2C;      /* 0x2C */
};
#else
struct Heap {
    u32 magic;    /* 0x00 "HEAP" */
    char name[12]; /* 0x04 */
    Heap* below;  /* 0x10 */
    Block* used;  /* 0x14 */
    Block* free;  /* 0x18 */
    u32 size;     /* 0x1C */
    u8 p20[0x2C - 0x20];
    u32 v2C;      /* 0x2C */
};
#endif

extern "C" {

extern Heap* lbl_803CD868[16];
extern u8 lbl_803CD8A8[0x38];
extern u8* lbl_804CB5A0;
extern u8* lbl_804CB5A4;
extern Heap* lbl_804CB5A8;
extern Heap* lbl_804CB5AC;
extern Heap* lbl_804CB5B0;
extern u32 lbl_804CBF40;
void fn_8031DD44(void* m);
void fn_8031DE20(void* m);
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void fileCachePurgeGroup(int i);
void fileTableDebugDumpThunk(void);
void fileGroupSet(int i);
void fileTableReleaseGroupThunk(int i);
int fileGroupGet(void);
void heapReleaseHookNop(void* p, u32 n);
void heapBlockListsWalk(Heap* h);
char* fn_802910CC(char* d, const char* s, int n);
int fn_80291188(const char* a, const char* b);
void fn_8030E344(u32 h, u32 size, int align);
void fn_8030E3F4(u32 h, void* p);
Block* heapAllocFromTail(Heap* h, int size);

static inline int heapIndex(Heap* h) {
    Heap** p = lbl_803CD868;
    int r = -1;
    int i;
    for (i = 0; i < 16; i++) {
        if (*p == h) {
            r = i;
            break;
        }
        p++;
    }
    return r;
}

#define BESTFIT(H, SIZE, R) \
    best = 0x7FFFFFFF; \
    R = 0; \
    for (w = H->free; w != 0; w = w->next) { \
        sz = w->size; if (sz <= best && sz >= SIZE) { \
            best = sz; \
            R = w; \
        } \
    }

static inline Block* unlink(Block* head, Block* b) {
    if (b->next != 0) {
        b->next->prev = b->prev;
    }
    if (b->prev != 0) {
        b->prev->next = b->next;
    } else {
        head = b->next;
    }
    return head;
}

#define UNLINK(list, b) list = unlink(list, b);

/* Allocate from the bottom */
Block* heapAllocBestFit(Heap* h, int n);

/* Allocate from the top */
Block* heapAllocFromTail(Heap* h, int n);

void heapSystemInit(void);

u32 heapArenaFreeSize(void);

void heapSelectByName(const char* name);

#define h ((Heap*)p)
void gameHeapFree(void* p);
#undef h

void* fn_80079150(u32 n);

void* heapAllocMain(u32 n);

void fn_80079210(void* p);

void heapFreeMainTwin(void* p);

#define h ((Heap*)p)
void fn_800796D8(void* p);
#undef h

void heapAllocAlignedTail(u32 size, u32 align);

void heapFreeAligned(void* p);

}


/* ---- heapDestroyCurrent ---- */
extern "C" {
void heapDestroyCurrent(void) {
    int i;
    int j;
    BOOL cur;
    Heap* h;
    Heap* n;
    fn_8031DD44(lbl_803CD8A8 + 4);
    i = heapIndex(lbl_804CB5A8);
    j = heapIndex(lbl_804CB5B0);
    lbl_804CB5A8 = lbl_804CB5A8->below;
    h = lbl_803CD868[i];
    cur = i == j;
    heapReleaseHookNop(h, h->size);
    fileTableReleaseGroupThunk(heapIndex(h));
    n = lbl_804CB5A8;
    lbl_803CD868[i] = 0;
    if (n != 0) {
        j = heapIndex(n);
        if (cur) {
            lbl_804CB5B0 = lbl_803CD868[j];
            fileGroupSet(j);
        }
    }
    fn_8031DE20(lbl_803CD8A8 + 4);
}
}
