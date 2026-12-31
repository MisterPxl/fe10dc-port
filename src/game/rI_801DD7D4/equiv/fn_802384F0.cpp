#include "game/names.h"
#if TARGET_PC
#include <stdio.h>
#endif
/* symcheck: r21 review, flag was an artefact. fileEntryLoadFinished: (a) local `...bss.0` is lbl_80425478. See
   docs/SCHED_REVIEW.md. */
/* fileEntryLoadFinished: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/fn_fe.h"
extern "C" {
extern s8 lbl_804CAA9C;
extern void* lbl_804CBF90;
extern void* lbl_804CBF94;
FE* fileNodeAlloc(void);
int fileNodeCreateCopy(FE*, const char*, FE*, int, void*);
void fileChildReadyCallback(int, int, int, int);
void fileDecompressDoneCallback(void* p, void* arg);
#if TARGET_PC
FE10_PROTO u32 lz77HeaderSize(p32arg);
#else
u32 lz77HeaderSize(u32);
#endif
u32 strlen(const char*);
u32 heapLargestFreeSize(int);
void fileListPurge(int, int);
void fileListPurgeMem2(int, int);
void* heapAllocFromHeap(int, u32, const char*, u32);
void scriptArenaDump(void);
void fileTableDebugDump(void);
u32 fn_8030E4C0(void*, int);
#if TARGET_PC
FE10_PROTO void* fn_8030E344(ptr32<const void>, u32, int);
FE10_PROTO void decompressJobQueue(p32arg, p32arg, void*, FE*);
#else
void* fn_8030E344(void*, u32, int);
void decompressJobQueue(u32, u32, void*, FE*);
#endif
void fn_802FAED4(void*);
void fn_80320978(s64);
void fileArchiveReleaseCopies(FE*);
void fileArchiveDeleteChildren(FE*);
void fileNodeFinishLoad(FE*);
#if TARGET_PC
FE10_PROTO void gameHeapFree(p32arg);
FE10_PROTO void fn_8030E3F4(ptr32<const void>, p32arg);
#else
void gameHeapFree(u32);
void fn_8030E3F4(void*, u32);
#endif
void sound_ut_list_remove(void*, FE*);
void fn_8030EC2C(void*, FE*);
void DCFlushRange(u32, u32);
}
#if TARGET_PC
class VD { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void d(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } };
#else
class VD { public: virtual void d(int); };
#endif
static inline int nextMode(int m) {
    int r = -1;
    switch (m) {
    case 0x2000: r = 0; break;
    case 0: r = 0x1000; break;
    case 0x1000: r = -1; break;
    }
    return r;
}
static inline void evict1(int h, u32 size) {
    if (heapLargestFreeSize(h) < size) {
        int m = 0x2000;
        while (m != -1 && heapLargestFreeSize(h) < size) {
            fileListPurge(h, m);
            m = nextMode(m);
        }
    }
}
static inline void evict2(int h, u32 size) {
    if (fn_8030E4C0(lbl_804CBF90, 0x20) < size) {
        int m = 0x2000;
        while (m != -1 && fn_8030E4C0(lbl_804CBF90, 0x20) < size) {
            fileListPurgeMem2(h, m);
            if (fn_8030E4C0(lbl_804CBF90, 0x20) < size) {
                fileListPurgeMem2(-1, m);
            }
            m = nextMode(m);
        }
    }
}
static inline void* tail1(u32 size, const char* hint) {
    int h = lbl_804CAA9C;
    int p = h;
    evict1(h, size);
    p = (int)heapAllocFromHeap(h, -size, hint, size);
    if (p == 0) scriptArenaDump();
    return (void*)p;
}
static inline void* tail2(u32 size) {
    int h = lbl_804CAA9C;
    int p = h;
    evict2(h, size);
    p = (int)fn_8030E344(lbl_804CBF90, size, -0x20);
    if (p == 0) scriptArenaDump();
    return (void*)p;
}
static inline void* head1(u32 size, const char* hint) {
    int h = lbl_804CAA9C;
    int p = h;
    evict1(h, size);
    p = (int)heapAllocFromHeap(h, size, hint, size);
#if TARGET_PC
    if (p == 0) fprintf(stderr, "fe10: file cache: no MEM1 block of %u bytes (%s)\n", size, hint ? hint : "?");
#endif
    if (p == 0) { scriptArenaDump(); fileTableDebugDump(); }
    return (void*)p;
}
static inline void* head2(u32 size) {
    int h = lbl_804CAA9C;
    int p = h;
    evict2(h, size);
    p = (int)fn_8030E344(lbl_804CBF90, size, 0x20);
#if TARGET_PC
    if (p == 0) fprintf(stderr, "fe10: file cache: no MEM2 block of %u bytes\n", size);
#endif
    if (p == 0) { scriptArenaDump(); fileTableDebugDump(); }
    return (void*)p;
}

static inline void startLoad(FE* e) {
    u32 src = e->data;
    e->pos = 0;
#if TARGET_PC
    FE_OR(e, 2);
#else
    e->flags |= 2;
#endif
    if ((src & 0xF0000000) != 0x90000000) {
        u32 size = lz77HeaderSize(src);
        int n = strlen(e->name) - 0xf;
        const char* hint = e->name + n;
        if (e->flags & 0x10) {
            void* p = head1(size + 4, hint);
            e->data = (u32)p;
            e->size = size;
#if TARGET_PC
            ((u32*)fe10_p32(((u32)p + 0x40000000)))[size] = 0;
#else
            ((u32*)((u32)p + 0x40000000))[size] = 0;
#endif
        } else {
            void* p = head1(size, hint);
            e->data = (u32)p;
            e->size = size;
        }
    } else {
        u32 size = lz77HeaderSize(src);
        strlen(e->name);
        if (e->flags & 0x10) {
            void* p = head2(size + 4);
            e->data = (u32)p;
            e->size = size;
#if TARGET_PC
            ((u32*)fe10_p32(((u32)p + 0x40000000)))[size] = 0;
#else
            ((u32*)((u32)p + 0x40000000))[size] = 0;
#endif
        } else {
            void* p = head2(size);
            e->data = (u32)p;
            e->size = size;
        }
    }
    decompressJobQueue(src, e->data, fileDecompressDoneCallback, e);
}
static inline void freeData(FE* e, u32 p) {
    if ((p & 0xF0000000) != 0x90000000) {
        u32 q = p;
        if (p != 0) q = p;
        gameHeapFree(q);
    } else {
        u32 q = p;
        if (p != 0) q = p;
        fn_8030E3F4(lbl_804CBF90, q);
    }
}
extern "C" {
#pragma push
#pragma use_lmw_stmw on
void fileEntryLoadFinished(FE* e) {
    if (e->flags & 0x40) {
        FE* c;
#if TARGET_PC
        FE_OR(e, 4);
#else
        e->flags |= 4;
#endif
        c = fileNodeAlloc();
        if (c != NULL && fileNodeCreateCopy(c, e->name, e, 0x80484, fileChildReadyCallback) != 0) {
            c->a4b = -1;
            if ((e->flags & 0x04000000) && !(e->flags & 0x00100000)) {
                startLoad(e);
            }
            return;
        }
#if TARGET_PC
        FE_AND(e, ~4u);
#else
        e->flags &= ~4;
#endif
        if (c != NULL && !(c->flags & 0x10000000)) {
            fn_802FAED4(c->task);
            while (!(c->flags & 0x00230000)) {
#if TARGET_PC
                fn_80320978((s64)5 * ((*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000));
#else
                fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000));
#endif
                if (c->name[0] == 0) break;
            }
#if TARGET_PC
            if (fe10_fe_claim(c, -2, 1)) {
                fe10_fe_busy(1);
#else
            if (c->name[0] != 0) {
                VO0N* k;
#endif
                if (c->flags & 0x00200000) {
                    fileArchiveReleaseCopies(c);
                    fileArchiveDeleteChildren(c);
                }
                freeData(c, c->data);
#if !TARGET_PC
                k = (VO0N*)sLock;
                k->v08();
                if ((c->data & 0xF0000000) != 0x90000000) {
                    sound_ut_list_remove(sA, c);
                } else {
                    sound_ut_list_remove(sB, c);
                }
                k->v10();
#endif
                ((VD*)c)->d(-1);
                fn_8030EC2C(lbl_804CBF94, c);
#if TARGET_PC
                fe10_fe_busy(-1);
#endif
            }
        }
    }
    if ((e->flags & 0x04000000) && !(e->flags & 0x00100000)) {
        startLoad(e);
    } else {
        if (e->flags & 0x08000000) fileNodeFinishLoad(e);
        DCFlushRange(e->data, e->size);
#if TARGET_PC
        FE_OR(e, 0x200000);
#else
        e->flags |= 0x200000;
#endif
    }
}
#pragma pop
}
