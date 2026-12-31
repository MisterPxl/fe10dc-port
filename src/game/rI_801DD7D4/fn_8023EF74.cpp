#include "game/names.h"
#include "game/rI_801DD7D4/fn_fe.h"
extern "C" {
extern void* lbl_804CBF90;
extern void* lbl_804CBF94;
FE* sound_ut_list_get_next(void*, FE*);
FE* fileTableFindByName(const char*);
u64 OSGetTime(void);
u64 fn_8028C418(u64, u64);
void fn_80320978(s64);
int fileNodeUnrefChain(FE*);
void fn_802FAED4(void*);
void fileArchiveReleaseCopies(FE*);
void fileArchiveDeleteChildren(FE*);
#if TARGET_PC
FE10_PROTO void gameHeapFree(p32arg);
#else
void gameHeapFree(u32);
#endif
#if TARGET_PC
FE10_PROTO void fn_8030E3F4(ptr32<const void>, p32arg);
#else
void fn_8030E3F4(void*, u32);
#endif
void sound_ut_list_remove(void*, FE*);
void fn_8030EC2C(void*, FE*);
}
#if TARGET_PC
class VD { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void d(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } };
#else
class VD { public: virtual void d(int); };
#endif
static inline int flg(FE* e, int m) { return e->flags & m; }
static inline FE* par(FE* e) { return e->parent; }
static inline void dec4(FE* e) { if (flg(e, 0x10000000) != 0) fileNodeUnrefChain(par(e)); --e->rc; }
static inline void dec3(FE* e) { if (flg(e, 0x10000000) != 0) dec4(par(e)); --e->rc; }
static inline void dec2(FE* e) { if (flg(e, 0x10000000) != 0) dec3(par(e)); --e->rc; }
static inline void dec1(FE* e) { if (flg(e, 0x10000000) != 0) dec2(par(e)); --e->rc; }
static inline void waitDone(FE* c) {
    fn_802FAED4(c->task);
    while (!(c->flags & 0x00230000)) {
#if TARGET_PC
        fn_80320978((s64)5 * ((*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000));
#else
        fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000));
#endif
        if (c->name[0] == 0) break;
    }
}
static inline void freeData(u32 p) {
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
static inline void freeE(FE* c) {
    if (c->name[0] != 0) {
#if !TARGET_PC   /* host: claimed, off its list already (fn_fe.h) */
        VO0N* k;
#endif
        if (flg(c, 0x00200000)) {
            fileArchiveReleaseCopies(c);
            fileArchiveDeleteChildren(c);
        }
        freeData(c->data);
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
    }
}
static inline void relE(FE* e) {
    fn_802FAED4(e->task);
    while (!(e->flags & 0x00230000)) {
#if TARGET_PC
        fn_80320978((s64)5 * ((*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000));
#else
        fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000));
#endif
        if (e->name[0] == 0) break;
    }
    if (e->name[0] != 0) {
#if TARGET_PC
        e->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2);
#else
        e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
#endif
        if (flg(e, 0x10000000) != 0) dec1(par(e));
        u16 n = e->rc - 1;
        e->rc = n;
        if (n == 0) {
            if (flg(e, 0x200000)) fileArchiveReleaseCopies(e);
            if ((!flg(e, 0x200000) || flg(e, 0x120)) && !flg(e, 0x10000000)) {
                waitDone(e);
#if TARGET_PC
                FE_HEAP_LOCK();
                if (fe10_fe_claim(e, -2, 1)) freeE(e);
                FE_HEAP_UNLOCK();
#else
                freeE(e);
#endif
            }
        }
    }
}
extern "C" {
#pragma push
#pragma use_lmw_stmw on
int fileTableAllReady(void) {
    int r = 1;
    VO0N* k = (VO0N*)sLock;
    u32 now;
    FE* e;
    k->v08();
#if TARGET_PC
    now = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2);
#else
    now = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
#endif
    for (e = sound_ut_list_get_next(sA, NULL); e != NULL; e = sound_ut_list_get_next(sA, e)) {
        if (e->name[0] != 0 && !flg(e, 0x200000) && flg(e, 0x80000) && now <= e->a58 + 10) { r = 0; goto done; }
    }
    for (e = sound_ut_list_get_next(sB, NULL); e != NULL; e = sound_ut_list_get_next(sB, e)) {
        if (e->name[0] != 0 && !flg(e, 0x200000) && flg(e, 0x80000) && now <= e->a58 + 10) { r = 0; goto done; }
    }
done:
    k->v10();
    return r;
}
void fileTableReleaseByHandle(u32 data) {
    FE* f = 0;
    VO0N* k = (VO0N*)sLock;
    u8* l;
    FE* a;
    k->v08();
    l = sB;
    if ((data & 0xF0000000) != 0x90000000) l = sA;
    for (a = sound_ut_list_get_next(l, NULL); a != NULL; a = sound_ut_list_get_next(l, a)) {
        if (a->data == data) { f = a; break; }
    }
    k->v10();
    if (f != NULL) relE(f);
}
void fileEntryRelease(const char* name) {
    FE* e = fileTableFindByName(name);
    if (e != NULL) relE(e);
}
#pragma pop
}
