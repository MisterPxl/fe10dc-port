#include "game/names.h"
/* Game heaps: a table of 16 named heaps, each a sorted free list of 32-byte-aligned blocks. */
#include "game/rJ_800799AC/types.h"
#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#endif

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
#if TARGET_PC
FE10_PROTO extern unsigned int lbl_804CBF40;
#else
extern u32 lbl_804CBF40;
#endif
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
#if TARGET_PC
FE10_PROTO void* fn_8030E344(u32 h, u32 size, int align);
#else
void fn_8030E344(u32 h, u32 size, int align);
#endif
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
#if TARGET_PC
void fe10_trace_alloc(void* blk, int n);   /* gx_aurora.cpp: FE10_TRACE_ALLOC=ADDR */
#endif
#if TARGET_PC   /* port/rvl-extra/heapover.cpp */
extern "C" void* fe10_heap_overflow_alloc(void* heap, u32 size);
extern "C" int fe10_heap_overflow_free(void* header);
#endif
Block* heapAllocBestFit(Heap* h, int n) {
    u32 best;
    Block* b;
    u32 sz;
    Block* w;
    u32 rest;
    u32 size;
    Block* s;
    if (n < 0) {
        return heapAllocFromTail(h, -n);
    }
    size = (n + 0x3F) & ~0x1F;
    BESTFIT(h, size, b)
    if (b == 0) {
        fileCachePurgeGroup(heapIndex(h));
        BESTFIT(h, size, b)
        if (b == 0) {
#if TARGET_PC   /* port: overflow region instead of the fatal out-of-memory (port/rvl-extra/heapover.cpp) */
            b = (Block*)fe10_heap_overflow_alloc(h, size);
            if (b != 0) {
                fe10_trace_alloc(b, n);
                return b;
            }
#endif
            fileTableDebugDumpThunk();
        }
    }
    rest = b->size - size;
    if (rest < 0x40) {
        UNLINK(h->free, b)
        b->heap = h;
    } else {
        b->size = size;
        s = (Block*)((u8*)b + size);
        b->heap = h;
        s->size = rest;
        s->prev = b->prev;
        s->next = b->next;
        if (s->next != 0) {
            s->next->prev = s;
        }
        if (s->prev != 0) {
            s->prev->next = s;
        } else {
            h->free = s;
        }
    }
    b->next = h->used;
    b->prev = 0;
    if (b->next != 0) {
        b->next->prev = b;
    }
    h->used = b;
#if TARGET_PC
    fe10_trace_alloc(b, n);
#endif
    return b;
}

/* Allocate from the top */
Block* heapAllocFromTail(Heap* h, int n) {
    Block* q;
    u32 best;
    u32 sz;
    Block* w;
    Block* b;
    u32 rest;
    u32 size;
    Block* t;
    Block* x;
    size = (n + 0x3F) & ~0x1F;
    BESTFIT(h, size, b)
    if (b == 0) {
        fileCachePurgeGroup(heapIndex(h));
        BESTFIT(h, size, b)
        if (b == 0) {
#if TARGET_PC   /* port: overflow region instead of the fatal out-of-memory (port/rvl-extra/heapover.cpp) */
            b = (Block*)fe10_heap_overflow_alloc(h, size);
            if (b != 0) {
                fe10_trace_alloc(b, n);
                return b;
            }
#endif
            fileTableDebugDumpThunk();
        }
    }
    rest = b->size - size;
    if (rest < 0x40) {
        UNLINK(h->free, b)
        b->heap = h;
    } else {
        b->size = rest;
        b = (Block*)((u8*)b + rest);
        b->size = -size;
        b->heap = h;
    }
    q = h->used;
    if (q != 0) {
        t = q;
    } else {
        t = b;
    }
    if (q != 0) {
        while ((x = q->next) != 0) {
            q = x;
        }
    }
    b->next = 0;
    b->prev = q;
    if (q != 0) {
        q->next = b;
    }
    h->used = t;
#if TARGET_PC
    fe10_trace_alloc(b, n);
#endif
    return b;
}

void heapSystemInit(void) {
    fn_8031DD44(lbl_803CD8A8 + 4);
    lbl_804CB5A0 = (u8*)OSGetArenaLo();
    lbl_804CB5A4 = (u8*)OSGetArenaHi();
    lbl_804CB5A8 = 0;
    lbl_804CB5AC = 0;
    for (int i = 0; i < 16; i++) {
        lbl_803CD868[i] = 0;
    }
    fn_8031DE20(lbl_803CD8A8 + 4);
}

u32 heapArenaFreeSize(void) {
    u8* lo;
    u8* hi;
    fn_8031DD44(lbl_803CD8A8 + 4);
    lo = lbl_804CB5A8 ? (u8*)lbl_804CB5A8 + lbl_804CB5A8->size : lbl_804CB5A0;
    hi = lbl_804CB5AC ? (u8*)lbl_804CB5AC : lbl_804CB5A4;
    fn_8031DE20(lbl_803CD8A8 + 4);
    return hi - lo;
}

void heapSelectByName(const char* name) {
    int i;
    Heap** p;
    fn_8031DD44(lbl_803CD8A8 + 4);
    p = lbl_803CD868;
    for (i = 0; i < 16; i++) {
        Heap* h = *p;
        if (h != 0 && fn_80291188(name, h->name) == 0) {
            lbl_804CB5B0 = h;
        }
        p++;
    }
    fn_8031DE20(lbl_803CD8A8 + 4);
}

#define h ((Heap*)p)
void gameHeapFree(void* p) {
    Block* b;
    Block* t;
    Block* q;
    Block* head;
    Block* q2;
    Block* t2;
    Block* head2;
#if TARGET_PC
    fe10_trace_alloc(0, -1);   /* FE10_HEAPCHECK=3: also before every free */
    if (p != 0 && fe10_heap_overflow_free((Block*)p - 1)) return;   /* heapover.cpp */
    if (p != 0) {
        /* a block header whose heap is no game heap address: the pointer is no live block (3-2
           end, rE muWalkFinish frees a map-unit move buffer). Report it and leave it alone
           instead of unlinking through the garbage. */
        uint32_t hw = *(uint32_t*)((u8*)p - 0x20 + 0x14);
        if (!((hw >= 0x80000000u && hw < 0x81800000u) || (hw >= 0x90000000u && hw < 0x94000000u))) {
            static int n;
            if (n++ < 16) fprintf(stderr, "fe10: free %p (from %p): not a heap block (header heap %#x size %#x), skipped\n", p, __builtin_return_address(0), hw, *(uint32_t*)((u8*)p - 0x20 + 0x10));
            if (getenv("FE10_BOT")) abort();   /* bot runs stop at every safety-net hit */
            return;
        }
        /* an intact header of an old heap now rebuilt at the same address (BMAP_FILE -> BATTLE
           at 0x80cfa000) points at a real heap: the block must also be linked in its used list */
        {
            Block* blk = (Block*)p - 1;
            Heap* hh = (Heap*)blk->heap;
            Block* pv = (Block*)blk->prev;
            bool linked = blk->size >= 0 || (pv ? (Block*)pv->next == blk : (Block*)hh->used == blk);
            if (!linked) {
                static int m;
                if (m++ < 16) fprintf(stderr, "fe10: free %p (from %p): block not in the used list of heap %#x, skipped\n", p, __builtin_return_address(0), hw);
                if (getenv("FE10_BOT")) abort();   /* bot runs stop at every safety-net hit */
                return;
            }
        }
    }
#endif
    if (p != 0) {
        fn_8031DD44(lbl_803CD8A8 + 4);
        b = (Block*)p - 1;
        p = ((Block*)p - 1)->heap;
        heapBlockListsWalk(h);
        if (b->size < 0) {
            b->size = -b->size;
            UNLINK(h->used, b)
            head = h->free;
            t = head;
            q = 0;
            while (t != 0) {
                q = t;
                t = t->next;
            }
            for (; q != 0; q = q->prev) {
                if (q <= b) {
                    break;
                }
                t = q;
            }
            b->next = t;
            b->prev = q;
            if (t != 0) {
                t->prev = b;
                if ((u8*)b + b->size == (u8*)t) {
                    b->size += t->size;
                    t = t->next;
                    b->next = t;
                    if (t != 0) {
                        t->prev = b;
                    }
                }
            }
            if (q != 0) {
                q->next = b;
                if ((u8*)q + q->size == (u8*)b) {
                    q->size += b->size;
                    q->next = t;
                    if (t != 0) {
                        t->prev = q;
                    }
                }
            } else {
                head = b;
            }
            h->free = head;
        } else {
            UNLINK(h->used, b)
            head2 = h->free;
            q2 = 0;
            for (t2 = head2; t2 != 0; t2 = t2->next) {
                if (b <= t2) {
                    break;
                }
                q2 = t2;
            }
            b->next = t2;
            b->prev = q2;
            if (t2 != 0) {
                t2->prev = b;
                if ((u8*)b + b->size == (u8*)t2) {
                    b->size += t2->size;
                    t2 = t2->next;
                    b->next = t2;
                    if (t2 != 0) {
                        t2->prev = b;
                    }
                }
            }
            if (q2 != 0) {
                q2->next = b;
                if ((u8*)q2 + q2->size == (u8*)b) {
                    q2->size += b->size;
                    q2->next = t2;
                    if (t2 != 0) {
                        t2->prev = q2;
                    }
                }
            } else {
                head2 = b;
            }
            h->free = head2;
        }
        fn_8031DE20(lbl_803CD8A8 + 4);
    }
}
#undef h

void* fn_80079150(u32 n) {
    Block* b;
#if TARGET_PC   /* operator new: objects are sized with Wii sizeof by MWCC-era callers but laid out by
                   host classes (8-byte vptrs/pointers: WF windows, nodes) -> room for the host layout */
    n = n < 0x400 ? n * 2 : n + (n >> 2);
#endif
    fn_8031DD44(lbl_803CD8A8 + 4);
    b = heapAllocBestFit(lbl_803CD868[0], n);
    fn_8031DE20(lbl_803CD8A8 + 4);
    return b + 1;
}

void* heapAllocMain(u32 n) {
    Block* b;
#if TARGET_PC   /* operator new: objects are sized with Wii sizeof by MWCC-era callers but laid out by
                   host classes (8-byte vptrs/pointers: WF windows, nodes) -> room for the host layout */
    n = n < 0x400 ? n * 2 : n + (n >> 2);
#endif
    fn_8031DD44(lbl_803CD8A8 + 4);
    b = heapAllocBestFit(lbl_803CD868[0], n);
    fn_8031DE20(lbl_803CD8A8 + 4);
    return b + 1;
}

void fn_80079210(void* p) {
    Block* t2;
    Heap* h;
    Block* q;
    Block* t;
    Block* q2;
    Block* head2;
    Block* b;
    Block* head;
    if (p != 0) {
        fn_8031DD44(lbl_803CD8A8 + 4);
        b = (Block*)p - 1;
        h = b->heap;
        heapBlockListsWalk(h);
        if (b->size < 0) {
            b->size = -b->size;
            UNLINK(h->used, b)
            head = h->free;
            t = head;
            q = 0;
            while (t != 0) {
                q = t;
                t = t->next;
            }
            for (; q != 0; q = q->prev) {
                if (q <= b) {
                    break;
                }
                t = q;
            }
            b->next = t;
            b->prev = q;
            if (t != 0) {
                t->prev = b;
                if ((u8*)b + b->size == (u8*)t) {
                    b->size += t->size;
                    t = t->next;
                    b->next = t;
                    if (t != 0) {
                        t->prev = b;
                    }
                }
            }
            if (q != 0) {
                q->next = b;
                if ((u8*)q + q->size == (u8*)b) {
                    q->size += b->size;
                    q->next = t;
                    if (t != 0) {
                        t->prev = q;
                    }
                }
            } else {
                head = b;
            }
            h->free = head;
        } else {
            UNLINK(h->used, b)
            head2 = h->free;
            q2 = 0;
            for (t2 = head2; t2 != 0; t2 = t2->next) {
                if (b <= t2) {
                    break;
                }
                q2 = t2;
            }
            b->next = t2;
            b->prev = q2;
            if (t2 != 0) {
                t2->prev = b;
                if ((u8*)b + b->size == (u8*)t2) {
                    b->size += t2->size;
                    t2 = t2->next;
                    b->next = t2;
                    if (t2 != 0) {
                        t2->prev = b;
                    }
                }
            }
            if (q2 != 0) {
                q2->next = b;
                if ((u8*)q2 + q2->size == (u8*)b) {
                    q2->size += b->size;
                    q2->next = t2;
                    if (t2 != 0) {
                        t2->prev = q2;
                    }
                }
            } else {
                head2 = b;
            }
            h->free = head2;
        }
        fn_8031DE20(lbl_803CD8A8 + 4);
    }
}

void heapFreeMainTwin(void* p) {
    Block* t2;
    Heap* h;
    Block* q;
    Block* t;
    Block* q2;
    Block* head2;
    Block* b;
    Block* head;
    if (p != 0) {
        fn_8031DD44(lbl_803CD8A8 + 4);
        b = (Block*)p - 1;
        h = b->heap;
        heapBlockListsWalk(h);
        if (b->size < 0) {
            b->size = -b->size;
            UNLINK(h->used, b)
            head = h->free;
            t = head;
            q = 0;
            while (t != 0) {
                q = t;
                t = t->next;
            }
            for (; q != 0; q = q->prev) {
                if (q <= b) {
                    break;
                }
                t = q;
            }
            b->next = t;
            b->prev = q;
            if (t != 0) {
                t->prev = b;
                if ((u8*)b + b->size == (u8*)t) {
                    b->size += t->size;
                    t = t->next;
                    b->next = t;
                    if (t != 0) {
                        t->prev = b;
                    }
                }
            }
            if (q != 0) {
                q->next = b;
                if ((u8*)q + q->size == (u8*)b) {
                    q->size += b->size;
                    q->next = t;
                    if (t != 0) {
                        t->prev = q;
                    }
                }
            } else {
                head = b;
            }
            h->free = head;
        } else {
            UNLINK(h->used, b)
            head2 = h->free;
            q2 = 0;
            for (t2 = head2; t2 != 0; t2 = t2->next) {
                if (b <= t2) {
                    break;
                }
                q2 = t2;
            }
            b->next = t2;
            b->prev = q2;
            if (t2 != 0) {
                t2->prev = b;
                if ((u8*)b + b->size == (u8*)t2) {
                    b->size += t2->size;
                    t2 = t2->next;
                    b->next = t2;
                    if (t2 != 0) {
                        t2->prev = b;
                    }
                }
            }
            if (q2 != 0) {
                q2->next = b;
                if ((u8*)q2 + q2->size == (u8*)b) {
                    q2->size += b->size;
                    q2->next = t2;
                    if (t2 != 0) {
                        t2->prev = q2;
                    }
                }
            } else {
                head2 = b;
            }
            h->free = head2;
        }
        fn_8031DE20(lbl_803CD8A8 + 4);
    }
}

#define h ((Heap*)p)
void fn_800796D8(void* p) {
    Block* b;
    Block* t;
    Block* q;
    Block* head;
    Block* q2;
    Block* t2;
    Block* head2;
    if (p != 0) {
        if (p != 0) {
        fn_8031DD44(lbl_803CD8A8 + 4);
        b = (Block*)p - 1;
        p = ((Block*)p - 1)->heap;
        heapBlockListsWalk(h);
        if (b->size < 0) {
            b->size = -b->size;
            UNLINK(h->used, b)
            head = h->free;
            t = head;
            q = 0;
            while (t != 0) {
                q = t;
                t = t->next;
            }
            for (; q != 0; q = q->prev) {
                if (q <= b) {
                    break;
                }
                t = q;
            }
            b->next = t;
            b->prev = q;
            if (t != 0) {
                t->prev = b;
                if ((u8*)b + b->size == (u8*)t) {
                    b->size += t->size;
                    t = t->next;
                    b->next = t;
                    if (t != 0) {
                        t->prev = b;
                    }
                }
            }
            if (q != 0) {
                q->next = b;
                if ((u8*)q + q->size == (u8*)b) {
                    q->size += b->size;
                    q->next = t;
                    if (t != 0) {
                        t->prev = q;
                    }
                }
            } else {
                head = b;
            }
            h->free = head;
        } else {
            UNLINK(h->used, b)
            head2 = h->free;
            q2 = 0;
            for (t2 = head2; t2 != 0; t2 = t2->next) {
                if (b <= t2) {
                    break;
                }
                q2 = t2;
            }
            b->next = t2;
            b->prev = q2;
            if (t2 != 0) {
                t2->prev = b;
                if ((u8*)b + b->size == (u8*)t2) {
                    b->size += t2->size;
                    t2 = t2->next;
                    b->next = t2;
                    if (t2 != 0) {
                        t2->prev = b;
                    }
                }
            }
            if (q2 != 0) {
                q2->next = b;
                if ((u8*)q2 + q2->size == (u8*)b) {
                    q2->size += b->size;
                    q2->next = t2;
                    if (t2 != 0) {
                        t2->prev = q2;
                    }
                }
            } else {
                head2 = b;
            }
            h->free = head2;
        }
        fn_8031DE20(lbl_803CD8A8 + 4);
        }
    }
}
#undef h

void
#if TARGET_PC
*
#endif
heapAllocAlignedTail(u32 size, u32 align) {
    size = (size + 0x1F) & ~0x1F;
    align = (align + 0x1F) & ~0x1F;
#if TARGET_PC
    return fn_8030E344(lbl_804CBF40, size, -align);
#else
    fn_8030E344(lbl_804CBF40, size, -align);
#endif
}

void heapFreeAligned(void* p) {
    if (p != 0) {
        fn_8030E3F4(lbl_804CBF40, p);
    }
}

}
