/* os_mem.c: MEM library pieces of fe10_host (P3, docs/port/P3_BOOT.md 1).
 *
 * fe10_host compiles lib/ogws/src/revolution/MEM/{mem_heapCommon,mem_frameHeap,mem_list}.c
 * for the host (port/CMakeLists.txt). Not taken from lib/: the ogws expanded heap is an
 * incomplete decomp (empty AllocUsedBlockFromFreeBlock_, MEMResizeForMBlockExpHeap), petari's
 * keeps pointers in u32 (UIntPtr), and ogws has no unit heap or allocator. So this file has
 * the expanded heap (SDK behaviour: first fit from the head, from the tail for negative
 * alignment, address-sorted free list with coalescing, group IDs), the unit heap, and the
 * allocator, all on top of ogws' MEMiInitHeapHead so the heaps form the usual heap tree.
 *
 * Every entry point rebases pointer arguments with fe10_wptr (game code often passes heap
 * handles and addresses as u32). The ogws frame-heap and list entry points are compiled
 * under sdk_* names (-D in CMake) and wrapped here for that reason.
 *
 * MEMAllocator keeps the **Wii layout** (16 bytes: funcs, heap, param1, param2 as 32-bit
 * words), because game code and SDK objects embed it in Wii-sized storage: `funcs` holds a
 * kind tag (1 exp heap, 2 frame heap) instead of a pointer to a function table, `heap` the
 * 32-bit window address of the heap head.
 */
/* the SDK header declares the allocator with its host-layout struct: hide those names */
#define MEMInitAllocatorForExpHeap sdk_MEMInitAllocatorForExpHeap
#define MEMInitAllocatorForFrmHeap sdk_MEMInitAllocatorForFrmHeap
#define MEMAllocFromAllocator sdk_MEMAllocFromAllocator
#define MEMFreeToAllocator sdk_MEMFreeToAllocator
#define MEMCreateExpHeapEx sdk_MEMCreateExpHeapEx
#define MEMDestroyExpHeap sdk_MEMDestroyExpHeap
#define MEMAllocFromExpHeapEx sdk_MEMAllocFromExpHeapEx
#define MEMResizeForMBlockExpHeap sdk_MEMResizeForMBlockExpHeap
#define MEMFreeToExpHeap sdk_MEMFreeToExpHeap
#define MEMGetAllocatableSizeForExpHeapEx sdk_MEMGetAllocatableSizeForExpHeapEx
#define MEMAdjustExpHeap sdk_MEMAdjustExpHeap
#include <revolution/MEM.h>
#include <revolution/OS.h>
#undef MEMInitAllocatorForExpHeap
#undef MEMInitAllocatorForFrmHeap
#undef MEMAllocFromAllocator
#undef MEMFreeToAllocator
#undef MEMCreateExpHeapEx
#undef MEMDestroyExpHeap
#undef MEMAllocFromExpHeapEx
#undef MEMResizeForMBlockExpHeap
#undef MEMFreeToExpHeap
#undef MEMGetAllocatableSizeForExpHeapEx
#undef MEMAdjustExpHeap
#include <stdint.h>
#include <string.h>

#include "fe10/host.h"
#include "fe10/names.h"

#define W(p) fe10_wptr(p)
static uintptr_t rup(uintptr_t v, uintptr_t a) { return (v + a - 1) & ~(a - 1); }
static uintptr_t rdown(uintptr_t v, uintptr_t a) { return v & ~(a - 1); }

/* ---- expanded heap ---- */
#define EXP_MAGIC 0x45585048 /* 'EXPH' */
enum { BLK_FREE = 0x4652, BLK_USED = 0x5544 };
typedef struct Blk {
    u16 state;
    u16 group;
    u32 size;        /* payload bytes (free: bytes after the header) */
    struct Blk* prev;
    struct Blk* next;
    u32 pad;         /* used: bytes between the start of the region and the header */
    u32 dir;         /* used: 1 = allocated from the tail */
} Blk;               /* 32 bytes: payloads stay 32-byte aligned for 32-byte requests */
typedef struct ExpHead { Blk* free; Blk* used; u16 group; u16 mode; } ExpHead;
#define HDR ((uintptr_t)sizeof(Blk))
static ExpHead* expHead(MEMiHeapHead* h) { return (ExpHead*)((u8*)h + sizeof(MEMiHeapHead)); }
static void lock_(MEMiHeapHead* h) { if (h->opt & MEM_HEAP_OPT_CAN_LOCK) OSLockMutex(&h->mutex); }
static void unlock_(MEMiHeapHead* h) { if (h->opt & MEM_HEAP_OPT_CAN_LOCK) OSUnlockMutex(&h->mutex); }

static void lunlink(Blk** head, Blk* b) {
    if (b->prev) b->prev->next = b->next; else *head = b->next;
    if (b->next) b->next->prev = b->prev;
    b->prev = b->next = NULL;
}
/* insert into the address-sorted free list and merge with the neighbours */
static void freeInsert(ExpHead* e, uintptr_t start, uintptr_t end) {
    Blk* prev = NULL;
    Blk* it = e->free;
    while (it && (uintptr_t)it < start) { prev = it; it = it->next; }
    if (prev && (uintptr_t)prev + HDR + prev->size == start) {
        prev->size = (u32)(end - (uintptr_t)prev - HDR);
        if (it && (uintptr_t)it == end) {
            prev->size += (u32)(HDR + it->size);
            lunlink(&e->free, it);
        }
        return;
    }
    Blk* b = (Blk*)start;
    b->state = BLK_FREE;
    b->group = 0;
    b->size = (u32)(end - start - HDR);
    if (it && (uintptr_t)it == end) {
        b->size += (u32)(HDR + it->size);
        Blk* nx = it->next;
        lunlink(&e->free, it);
        it = nx;
    }
    b->prev = prev;
    b->next = it;
    if (prev) prev->next = b; else e->free = b;
    if (it) it->prev = b;
}

/* registry of live expanded heaps for fe10_mem_rest (vertex array extents for Aurora) */
static MEMiHeapHead* sExpHeaps[64];
static void regHeap(MEMiHeapHead* h, int add) {
    for (int i = 0; i < 64; i++) {
        if (add ? sExpHeaps[i] == NULL : sExpHeaps[i] == h) { sExpHeaps[i] = add ? h : NULL; return; }
    }
}
/* bytes from p to the end of the used expanded-heap block holding it; 0 if p is in no such
   block (innermost heap wins: sub-heaps live inside blocks of their parent) */
u32 fe10_mem_rest(const void* p_) {
    uintptr_t p = (uintptr_t)p_;
    u32 best = 0;
    uintptr_t bestSpan = ~(uintptr_t)0;
    for (int i = 0; i < 64; i++) {
        MEMiHeapHead* h = sExpHeaps[i];
        if (!h || p < (uintptr_t)h->start || p >= (uintptr_t)h->end) continue;
        uintptr_t span = (uintptr_t)h->end - (uintptr_t)h->start;
        if (span >= bestSpan) continue;
        for (Blk* b = expHead(h)->used; b; b = b->next) {
            uintptr_t pay = (uintptr_t)b + HDR;
            if (p >= pay && p < pay + b->size) { best = (u32)(pay + b->size - p); bestSpan = span; break; }
        }
    }
    return best;
}

MEMiHeapHead* MEMCreateExpHeapEx(void* start, u32 size, u16 opt) {
    start = W(start);
    uintptr_t h = rup((uintptr_t)start, 4);
    uintptr_t end = rdown((uintptr_t)start + size, 4);
    uintptr_t region = rup(h + sizeof(MEMiHeapHead) + sizeof(ExpHead), 32);
    if (region + HDR + 4 > end) return NULL;
    MEMiHeapHead* heap = (MEMiHeapHead*)h;
    MEMiInitHeapHead(heap, EXP_MAGIC, (void*)region, (void*)end, opt);
    ExpHead* e = expHead(heap);
    e->free = e->used = NULL;
    e->group = 0;
    e->mode = 0;
    freeInsert(e, region, end);
    regHeap(heap, 1);
    return heap;
}
MEMiHeapHead* MEMDestroyExpHeap(MEMiHeapHead* heap) {
    heap = (MEMiHeapHead*)W(heap);
    regHeap(heap, 0);
    MEMiFinalizeHeap(heap);
    return heap;
}
static void* allocIn(ExpHead* e, Blk* f, u32 size, uintptr_t align, int tail) {
    uintptr_t fs = (uintptr_t)f, fe = fs + HDR + f->size, pay;
    if (tail) {
        pay = rdown(fe - size, align);
        if (pay < fs + HDR) return NULL;
    } else {
        pay = rup(fs + HDR, align);
        if (pay + size > fe) return NULL;
    }
    uintptr_t hdr = pay - HDR;
    uintptr_t used_end = rup(pay + size, 4);
    lunlink(&e->free, f);
    /* leading gap: keep as free if big enough, else it becomes the block's pad */
    uintptr_t rstart = fs;
    if (hdr - fs >= HDR + 16) {
        freeInsert(e, fs, hdr);
        rstart = hdr;
    }
    if (fe - used_end >= HDR + 16) freeInsert(e, used_end, fe);
    else used_end = fe;
    Blk* b = (Blk*)hdr;
    b->state = BLK_USED;
    b->group = e->group;
    b->size = (u32)(used_end - pay);
    b->pad = (u32)(hdr - rstart);
    b->dir = (u32)tail;
    b->prev = NULL;
    b->next = e->used;
    if (e->used) e->used->prev = b;
    e->used = b;
    return (void*)pay;
}
void* MEMAllocFromExpHeapEx(MEMiHeapHead* heap, u32 size, s32 align) {
    heap = (MEMiHeapHead*)W(heap);
    if (!heap) return NULL;
    ExpHead* e = expHead(heap);
    int tail = align < 0;
    uintptr_t a = (uintptr_t)(tail ? -align : align);
    if (a < 4) a = 4;
    if (!size) size = 1;
    size = (u32)rup(size, 4);
    void* p = NULL;
    lock_(heap);
    if (tail) {
        Blk* last = e->free;
        while (last && last->next) last = last->next;
        for (Blk* f = last; f && !p; f = f->prev) p = allocIn(e, f, size, a, 1);
    } else {
        for (Blk* f = e->free; f && !p; f = f->next) p = allocIn(e, f, size, a, 0);
    }
    if (p && (heap->opt & MEM_HEAP_OPT_CLEAR_ALLOC)) memset(p, 0, size);
    unlock_(heap);
    return p;
}
/* set by gx_aurora.cpp: called before a block [p, p+size) is freed (NULL: a whole game heap).
   The "= NULL" is needed: this file is built with -fcommon, and on macOS host_link.py takes a common
   symbol for undefined and links a stub function in its place (crash at the start) */
void (*fe10_on_mem_free)(const void* p, u32 size) = NULL;
void MEMFreeToExpHeap(MEMiHeapHead* heap, void* p) {
    heap = (MEMiHeapHead*)W(heap);
    p = W(p);
    if (!heap || !p) return;
    ExpHead* e = expHead(heap);
    Blk* b = (Blk*)((uintptr_t)p - HDR);
    if (b->state != BLK_USED) {
        OSReport("fe10: MEMFreeToExpHeap: %p is not a used block of heap %p\n", p, heap);
        return;
    }
    if (fe10_on_mem_free) fe10_on_mem_free(p, b->size);
    lock_(heap);
    lunlink(&e->used, b);
    b->state = 0;
    uintptr_t start = (uintptr_t)b - b->pad, end = (uintptr_t)p + b->size;
    freeInsert(e, start, end);
    unlock_(heap);
}
/* port: hand an expanded heap one more free region [start, start+size) (heapover.cpp:
   fe10_mem2_extend, the game's MEM2 file cache with battle models on the map) */
void fe10_expheap_add(MEMiHeapHead* heap, void* start, u32 size) {
    heap = (MEMiHeapHead*)W(heap);
    if (!heap || size < HDR + 32) return;
    lock_(heap);
    freeInsert(expHead(heap), (uintptr_t)start, (uintptr_t)start + size);
    unlock_(heap);
}
u32 MEMGetAllocatableSizeForExpHeapEx(MEMiHeapHead* heap, s32 align) {
    heap = (MEMiHeapHead*)W(heap);
    uintptr_t a = (uintptr_t)(align < 0 ? -align : align);
    if (a < 4) a = 4;
    u32 best = 0;
    lock_(heap);
    for (Blk* f = expHead(heap)->free; f; f = f->next) {
        uintptr_t pay = rup((uintptr_t)f + HDR, a), fe = (uintptr_t)f + HDR + f->size;
        if (pay < fe && fe - pay > best) best = (u32)rdown(fe - pay, 4);
    }
    unlock_(heap);
    return best;
}
u32 MEMGetTotalFreeSizeForExpHeap(MEMiHeapHead* heap) {
    heap = (MEMiHeapHead*)W(heap);
    u32 n = 0;
    for (Blk* f = expHead(heap)->free; f; f = f->next) n += f->size;
    return n;
}
u32 MEMGetSizeForMBlockExpHeap(const void* p) { return ((const Blk*)((uintptr_t)W(p) - HDR))->size; }
u16 MEMGetGroupIDForMBlockExpHeap(const void* p) { return ((const Blk*)((uintptr_t)W(p) - HDR))->group; }
u16 MEMGetAllocDirForMBlockExpHeap(const void* p) { return (u16)((const Blk*)((uintptr_t)W(p) - HDR))->dir; }
u16 MEMSetGroupIDForExpHeap(MEMiHeapHead* heap, u16 id) {
    ExpHead* e = expHead((MEMiHeapHead*)W(heap));
    u16 o = e->group;
    e->group = id;
    return o;
}
u16 MEMGetGroupIDForExpHeap(MEMiHeapHead* heap) { return expHead((MEMiHeapHead*)W(heap))->group; }
u16 MEMSetAllocModeForExpHeap(MEMiHeapHead* heap, u16 mode) {
    ExpHead* e = expHead((MEMiHeapHead*)W(heap));
    u16 o = e->mode;
    e->mode = mode;
    return o;
}
u32 MEMResizeForMBlockExpHeap(MEMiHeapHead* heap, void* p, u32 size) {
    (void)heap;
    Blk* b = (Blk*)((uintptr_t)W(p) - HDR);
    return size <= b->size ? b->size : 0;   /* growing in place: not supported (reported as failure) */
}
u32 MEMAdjustExpHeap(MEMiHeapHead* heap) { (void)heap; return 0; }
typedef void (*MEMVisitor)(void* block, MEMiHeapHead* heap, u32 param);
void MEMVisitAllocatedForExpHeap(MEMiHeapHead* heap, MEMVisitor fn, u32 param) {
    heap = (MEMiHeapHead*)W(heap);
    for (Blk* b = expHead(heap)->used; b;) {
        Blk* nx = b->next;
        fn((u8*)b + HDR, heap, param);
        b = nx;
    }
}

/* ---- frame heap and lists: ogws code under sdk_* names, pointer arguments rebased ---- */
MEMiHeapHead* sdk_MEMCreateFrmHeapEx(void* start, u32 size, u16 opt);
MEMiHeapHead* sdk_MEMDestroyFrmHeap(MEMiHeapHead* heap);
void* sdk_MEMAllocFromFrmHeapEx(MEMiHeapHead* heap, u32 size, s32 align);
void sdk_MEMFreeToFrmHeap(MEMiHeapHead* heap, u32 flags);
u32 sdk_MEMGetAllocatableSizeForFrmHeapEx(MEMiHeapHead* heap, s32 align);
BOOL sdk_MEMRecordStateForFrmHeap(MEMiHeapHead* heap, u32 id);
BOOL sdk_MEMFreeByStateToFrmHeap(MEMiHeapHead* heap, u32 id);
u32 sdk_MEMAdjustFrmHeap(MEMiHeapHead* heap);
u32 sdk_MEMResizeForMBlockFrmHeap(MEMiHeapHead* heap, void* p, u32 size);
void sdk_MEMInitList(MEMList* list, u16 offset);
void sdk_MEMAppendListObject(MEMList* list, void* object);
void sdk_MEMRemoveListObject(MEMList* list, void* object);
void* sdk_MEMGetNextListObject(MEMList* list, void* object);
#define H_(h) ((MEMiHeapHead*)W(h))
MEMiHeapHead* MEMCreateFrmHeapEx(void* start, u32 size, u16 opt) { return sdk_MEMCreateFrmHeapEx(W(start), size, opt); }
MEMiHeapHead* MEMDestroyFrmHeap(MEMiHeapHead* h) { return sdk_MEMDestroyFrmHeap(H_(h)); }
void* MEMAllocFromFrmHeapEx(MEMiHeapHead* h, u32 size, s32 align) { return sdk_MEMAllocFromFrmHeapEx(H_(h), size, align); }
void MEMFreeToFrmHeap(MEMiHeapHead* h, u32 flags) { sdk_MEMFreeToFrmHeap(H_(h), flags); }
u32 MEMGetAllocatableSizeForFrmHeapEx(MEMiHeapHead* h, s32 align) { return sdk_MEMGetAllocatableSizeForFrmHeapEx(H_(h), align); }
BOOL MEMRecordStateForFrmHeap(MEMiHeapHead* h, u32 id) { return sdk_MEMRecordStateForFrmHeap(H_(h), id); }
BOOL MEMFreeByStateToFrmHeap(MEMiHeapHead* h, u32 id) { return sdk_MEMFreeByStateToFrmHeap(H_(h), id); }
u32 MEMAdjustFrmHeap(MEMiHeapHead* h) { return sdk_MEMAdjustFrmHeap(H_(h)); }
u32 MEMResizeForMBlockFrmHeap(MEMiHeapHead* h, void* p, u32 size) { return sdk_MEMResizeForMBlockFrmHeap(H_(h), W(p), size); }
/* Game-facing MEM lists (P3 round 2): Wii layout. The game embeds MEMList (0xC: head, tail,
   u16 count, u16 link offset) and MEMLink (prev, next) in Wii-layout objects (rI file entries:
   link at +4, name at +0xC), so links are 32-bit window addresses here. The heaps keep using
   the ogws list (sdk_*, host layout) internally. */
typedef struct { u32 head, tail; u16 num, off; } WList;
typedef struct { u32 prev, next; } WLink;
#define WL(l) ((WList*)W(l))
static void* wp32(u32 v) { return v ? (void*)(FE10_WIN_BASE + (uintptr_t)v) : NULL; }
static u32 wc32(void* p) { return (u32)(uintptr_t)W(p); }   /* identity model: low 32 bits */
#define LNK(l, o) ((WLink*)((u8*)wp32(o) + (l)->off))
void MEMInitList(MEMList* l_, u16 offset) {
    WList* l = WL(l_);
    l->head = l->tail = 0; l->num = 0; l->off = offset;
}
void MEMAppendListObject(MEMList* l_, void* o_) {
    WList* l = WL(l_);
    u32 o = wc32(o_);
    WLink* k = LNK(l, o);
    k->next = 0;
    k->prev = l->tail;
    if (l->tail) LNK(l, l->tail)->next = o; else l->head = o;
    l->tail = o;
    l->num++;
}
void MEMPrependListObject(MEMList* l_, void* o_) {
    WList* l = WL(l_);
    u32 o = wc32(o_);
    WLink* k = LNK(l, o);
    k->prev = 0;
    k->next = l->head;
    if (l->head) LNK(l, l->head)->prev = o; else l->tail = o;
    l->head = o;
    l->num++;
}
void MEMRemoveListObject(MEMList* l_, void* o_) {
    WList* l = WL(l_);
    u32 o = wc32(o_);
    WLink* k = LNK(l, o);
    if (k->prev) LNK(l, k->prev)->next = k->next; else l->head = k->next;
    if (k->next) LNK(l, k->next)->prev = k->prev; else l->tail = k->prev;
    k->prev = k->next = 0;
    l->num--;
}
void* MEMGetNextListObject(MEMList* l_, void* o_) {
    WList* l = WL(l_);
    if (!o_) return wp32(l->head);
    return wp32(LNK(l, wc32(o_))->next);
}
void* MEMGetPrevListObject(MEMList* l_, void* o_) {
    WList* l = WL(l_);
    if (!o_) return wp32(l->tail);
    return wp32(LNK(l, wc32(o_))->prev);
}

/* the game's own copy of MEMGetNextListObject (0x802BC2A4) */
void* sound_ut_list_get_next(MEMList* l, void* o) { return MEMGetNextListObject(l, o); }

/* ---- unit heap ---- */
typedef struct UnitBlock { struct UnitBlock* next; } UnitBlock;
typedef struct UnitHead { UnitBlock* free; u32 blockSize; } UnitHead;
#define UNIT_MAGIC 0x554E5448 /* 'UNTH' */

static UnitHead* unitHead(MEMiHeapHead* h) { return (UnitHead*)((u8*)h + sizeof(MEMiHeapHead)); }

MEMiHeapHead* MEMCreateUnitHeapEx(void* start, u32 size, u32 blockSize, s32 align, u16 opt) {
    start = W(start);
    uintptr_t h = rup((uintptr_t)start, 4);
    uintptr_t end = ((uintptr_t)start + size) & ~(uintptr_t)3;
    if (align < 4) align = 4;
    blockSize = (u32)rup(blockSize, (uintptr_t)align);
    uintptr_t first = rup(h + sizeof(MEMiHeapHead) + sizeof(UnitHead), (uintptr_t)align);
    if (first > end) return NULL;
    u32 n = (u32)((end - first) / blockSize);
    if (!n) return NULL;
    MEMiHeapHead* heap = (MEMiHeapHead*)h;
    UnitHead* u = unitHead(heap);
    MEMiInitHeapHead(heap, UNIT_MAGIC, (void*)first, (void*)(first + (uintptr_t)n * blockSize), opt);
    u->blockSize = blockSize;
    u->free = (UnitBlock*)first;
    UnitBlock* b = u->free;
    for (u32 i = 0; i + 1 < n; i++) {
        b->next = (UnitBlock*)((u8*)b + blockSize);
        b = b->next;
    }
    b->next = NULL;
    return heap;
}
MEMiHeapHead* MEMDestroyUnitHeap(MEMiHeapHead* heap) {
    heap = H_(heap);
    MEMiFinalizeHeap(heap);
    return heap;
}
void* MEMAllocFromUnitHeap(MEMiHeapHead* heap) {
    heap = H_(heap);
    UnitHead* u = unitHead(heap);
    if (heap->opt & MEM_HEAP_OPT_CAN_LOCK) OSLockMutex(&heap->mutex);
    UnitBlock* b = u->free;
    if (b) {
        u->free = b->next;
        if (heap->opt & MEM_HEAP_OPT_CLEAR_ALLOC) memset(b, 0, u->blockSize);
    }
    if (heap->opt & MEM_HEAP_OPT_CAN_LOCK) OSUnlockMutex(&heap->mutex);
    return b;
}
void MEMFreeToUnitHeap(MEMiHeapHead* heap, void* p) {
    heap = H_(heap);
    p = W(p);
    UnitHead* u = unitHead(heap);
    if (!p) return;
    if (heap->opt & MEM_HEAP_OPT_CAN_LOCK) OSLockMutex(&heap->mutex);
    ((UnitBlock*)p)->next = u->free;
    u->free = (UnitBlock*)p;
    if (heap->opt & MEM_HEAP_OPT_CAN_LOCK) OSUnlockMutex(&heap->mutex);
}
u32 MEMCountFreeBlockForUnitHeap(MEMiHeapHead* heap) {
    heap = H_(heap);
    u32 n = 0;
    for (UnitBlock* b = unitHead(heap)->free; b; b = b->next) n++;
    return n;
}
u32 MEMCalcHeapSizeForUnitHeap(u32 blockSize, u32 n, s32 align) {
    if (align < 4) align = 4;
    return (u32)(sizeof(MEMiHeapHead) + sizeof(UnitHead) + (u32)align - 4 + n * rup(blockSize, (uintptr_t)align));
}

/* ---- allocator, Wii layout ---- */
typedef struct WiiAllocator { u32 funcs, heap, param1, param2; } WiiAllocator;
enum { ALLOC_EXP = 1, ALLOC_FRM = 2 };
static MEMiHeapHead* allocHeap(const WiiAllocator* a) { return (MEMiHeapHead*)FE10_WII(a->heap); }
static u32 c32(const void* p) { return p ? (u32)((uintptr_t)p - fe10_win) : 0; }

void MEMInitAllocatorForExpHeap(WiiAllocator* a, MEMiHeapHead* heap, s32 align) {
    a = (WiiAllocator*)W(a);
    heap = H_(heap);
    a->funcs = ALLOC_EXP;
    a->heap = c32(heap);
    a->param1 = (u32)align;
    a->param2 = 0;
}
void MEMInitAllocatorForFrmHeap(WiiAllocator* a, MEMiHeapHead* heap, s32 align) {
    a = (WiiAllocator*)W(a);
    heap = H_(heap);
    a->funcs = ALLOC_FRM;
    a->heap = c32(heap);
    a->param1 = (u32)align;
    a->param2 = 0;
}
void* MEMAllocFromAllocator(WiiAllocator* a, u32 size) {
    a = (WiiAllocator*)W(a);
    switch (a->funcs) {
    case ALLOC_EXP: return MEMAllocFromExpHeapEx(allocHeap(a), size, (s32)a->param1);
    case ALLOC_FRM: return MEMAllocFromFrmHeapEx(allocHeap(a), size, (s32)a->param1);
    }
    OSPanic(__FILE_NAME__, __LINE__, "MEMAllocFromAllocator: allocator %p not initialised (funcs %#x)", a, a->funcs);
    return NULL;
}
void MEMFreeToAllocator(WiiAllocator* a, void* p) {
    a = (WiiAllocator*)W(a);
    switch (a->funcs) {
    case ALLOC_EXP: MEMFreeToExpHeap(allocHeap(a), p); return;
    case ALLOC_FRM: return; /* frame heaps do not free single blocks */
    }
    OSPanic(__FILE_NAME__, __LINE__, "MEMFreeToAllocator: allocator %p not initialised", a);
}
