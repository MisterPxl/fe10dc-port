#include "game/names.h"
/* heapCreate: functionally equal (regs level per tools/check_regs.py; registers differ from the original). Heap create. From wip/fn_800785FC.cpp. */
/* Game heaps: a table of 16 named heaps, each a sorted free list of 32-byte-aligned blocks. */
#include "game/rJ_800799AC/types.h"

struct Heap;

#if TARGET_PC
/* Host: the heap keeps the Wii layout (32-byte block header, heapBlockListsWalk walks it by
   raw offset), so the links are 32-bit window offsets. */
struct Block {
    u32 v0;
    u32 v4;
    FE10_P32(Block) prev;  /* 0x08 */
    FE10_P32(Block) next;  /* 0x0C */
    int size;     /* 0x10 negative before alloc means from the top */
    FE10_P32(Heap) heap;   /* 0x14 */
    u8 p18[8];
};

struct Heap {
    u32 magic;    /* 0x00 "HEAP" */
    char name[12]; /* 0x04 */
    FE10_P32(Heap) below;  /* 0x10 */
    FE10_P32(Block) used;  /* 0x14 */
    FE10_P32(Block) free;  /* 0x18 */
    u32 size;     /* 0x1C */
    u8 p20[0x2C - 0x20];
    u32 v2C;      /* 0x2C */
};
static_assert(sizeof(Block) == 0x20, "Block");
static_assert(sizeof(Heap) == 0x30, "Heap");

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


/* ---- heapCreate ---- */
extern "C" {
/* Near misses from fn_80077F98.cpp (fragments, need its declarations).
 * heapCreate: 8 of 122 words: only the 0 (should be r7) and h+0x20 (should be r6) swap.
 * Must write the first block through (u8*)h + 0x20: a member forwards the h->free read.
 * heapDestroyCurrent: 84 of 274 with every heapIndex macro-expanded (scratch search stalled):
 * the first key should be r8 and its counter r3.
 */
#if TARGET_PC
extern "C" void fe10_heap_overflow_drop(void* heap);
extern "C" void fe10_bm_heap_reset(void* heap);
#endif
int heapCreate(const char* name, u32 size) {
    int i;
    Heap* h;
    fn_8031DD44(lbl_803CD8A8 + 4);
    size = (size + 0x1F) & ~0x1F;
    h = lbl_804CB5A8 ? (Heap*)((u8*)lbl_804CB5A8 + lbl_804CB5A8->size) : (Heap*)lbl_804CB5A0;
    i = heapIndex(0);
#if TARGET_PC
    fe10_bm_heap_reset(h);        /* battle-model weapons living in the heaps dropped here (rE fn_800F7890.cpp) */
    fe10_heap_overflow_drop(h);   /* overflow blocks of the old heap here (heapover.cpp) */
#endif
    fn_802910CC(h->name, name, 0xB);
    h->name[0xB] = 0;
    h->below = 0;
    h->size = size;
    h->used = 0;
    h->free = (Block*)((u8*)h + 0x20);
    h->magic = 0x48454150;
    ((Block*)((u8*)h + 0x20))->next = 0;
    h->free->prev = 0;
    h->free->size = h->size - 0x20;
    lbl_803CD868[i] = h;
    lbl_804CB5B0 = h;
    fileGroupSet(i);
    h->below = lbl_804CB5A8;
    lbl_804CB5A8 = h;
    fn_8031DE20(lbl_803CD8A8 + 4);
    return i;
}
}
