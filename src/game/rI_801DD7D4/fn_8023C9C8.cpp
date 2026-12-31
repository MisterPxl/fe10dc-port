#include "game/names.h"
#include "game/rI_801DD7D4/fn_fe.h"
extern "C" {
extern s8 lbl_804CAA9C;
extern void* lbl_804CBF94;
extern u8 lbl_80390C58[];
void* fn_8030EB98(void*);
void fileListPurge(int, int);
void fileListPurgeMem2(int, int);
void fileTableDebugDump(void);
FE* fileTableFindByName(const char*);
FE* sound_ut_list_get_next(void*, FE*);
void fileNodeSetName(FE*, const char*);
int fn_80291188(const char*, const char*);
int archiveHasFile(FE*, const char*);
int fileNodeInitByName(FE*, const char*, u32);
void fileNodeInitFromMemory(FE*, const char*, FE*, u32);
int fileNodeCreateCopy(FE*, const char*, FE*, u32, void*);
#if TARGET_PC
FE10_PROTO void fileDecompressStartCallback(ptr32<const void>, ptr32<const void>, ptr32<const void>, ptr32<const void>);
#else
void fileDecompressStartCallback(void* p, void* a, void* b, void* c);
#endif
FE* fileNodeAlloc(void);
u64 OSGetTime(void);
u64 fn_8028C418(u64, u64);
void fn_80320978(s64);
int fileNodeRefChain(FE*);
int fileNodeUnrefChain(FE*);
}
static inline int nextMode(int m) {
    int r = -1;
    switch (m) {
    case 0x2000: r = 0; break;
    case 0: r = 0x1000; break;
    case 0x1000: r = -1; break;
    }
    return r;
}
static inline int flg(FE* e, int m) { return e->flags & m; }
static inline FE* par(FE* e) { return e->parent; }
static inline void inc4(FE* e) { if (flg(e, 0x10000000) != 0) fileNodeRefChain(par(e)); ++e->rc; }
static inline void inc3(FE* e) { if (flg(e, 0x10000000) != 0) inc4(par(e)); ++e->rc; }
static inline void inc2(FE* e) { if (flg(e, 0x10000000) != 0) inc3(par(e)); ++e->rc; }
static inline void inc1(FE* e) { if (flg(e, 0x10000000) != 0) inc2(par(e)); ++e->rc; }
static inline void inc0(FE* e) { if (flg(e, 0x10000000) != 0) inc1(par(e)); ++e->rc; }
static inline void dec4(FE* e) { if (flg(e, 0x10000000) != 0) fileNodeUnrefChain(par(e)); --e->rc; }
static inline void dec3(FE* e) { if (flg(e, 0x10000000) != 0) dec4(par(e)); --e->rc; }
static inline void dec2(FE* e) { if (flg(e, 0x10000000) != 0) dec3(par(e)); --e->rc; }
static inline void dec1(FE* e) { if (flg(e, 0x10000000) != 0) dec2(par(e)); --e->rc; }
static inline void dec0(FE* e) { if (flg(e, 0x10000000) != 0) dec1(par(e)); --e->rc; }
static inline void feInit(FE* e) {
    e->vt = lbl_80390C58;
    e->name[0] = 0;
    e->a4b = -1;
    e->hash = 0;
    e->flags = 0;
    e->rc = 0;
    e->a56 = 2;
    e->parent = 0;
    e->data = 0;
    e->size = 0;
    e->pos = 0;
    e->a4 = 0;
    e->a8 = 0;
}
#define H ((s8)*(u8*)&lbl_804CAA9C)
#define TRY(fn, h) { int m = 0x2000; while (m != -1 && (p = (FE*)fn_8030EB98(lbl_804CBF94)) == NULL) { fn(h, m); m = nextMode(m); } }
extern "C" {
#pragma push
#pragma use_lmw_stmw on
#if TARGET_PC
static inline void touch(FE* e) { e->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2); }
#else
static inline void touch(FE* e) { e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2); }
#endif
static inline FE* findArc(const char* const& nm) {
    FE* f = 0;
    VO0N* k = (VO0N*)sLock;
    FE* a;
    k->v08();
    for (a = sound_ut_list_get_next(sPad, NULL); a != NULL; a = sound_ut_list_get_next(sPad, a)) {
        if (archiveHasFile(a, nm)) { f = a; break; }
    }
    k->v10();
    return f;
}
void fileTablePreload(const char* name, u32 fl) {
    FE* e;
    if ((fl & 0x80) && (fl & 0x40)) fl &= ~0x40;
    e = fileTableFindByName(name);
    if (e != NULL) {
        FE_EV("afound", e, fl)
        if ((e->data & 0xF0000000) != 0x90000000) {
#if TARGET_PC
            if (fl & 0x80) { e->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2); return; }
#else
            if (fl & 0x80) { e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2); return; }
#endif
 {
#if TARGET_PC
                e->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2);
#else
                e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
#endif
            }
        } else if (!(fl & 0x80)) {
            if (flg(e, 0x800004)) {
                inc0(e);
                while (!(e->flags & 0x200000)) {
#if TARGET_PC
                    fn_80320978((s64)5 * ((*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000));
#else
                    fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000));
#endif
                }
#if TARGET_PC
                fileNodeCreateCopy(fileNodeAlloc(), name, e, fl | 0x80000, fileDecompressStartCallback);
                dec0(e);   /* not before: fileNodeAlloc evicts unused entries when the table is full */
#else
                dec0(e);
                fileNodeCreateCopy(fileNodeAlloc(), name, e, fl | 0x80000, fileDecompressStartCallback);
#endif
            } else {
#if TARGET_PC
                e->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2);
#else
                e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
#endif
            }
        } else {
            e->a4b = lbl_804CAA9C;
#if TARGET_PC
            e->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2);
#else
            e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
#endif
        }
    } else {
        FE* n = fileNodeAlloc();
        FE* a;
        fileNodeSetName(n, name);
        a = findArc(n->name);
        FE_EV("aopen", n, fl)
        if (a == NULL) fileNodeInitByName(n, name, fl | 0x80000);
        else fileNodeInitFromMemory(n, name, a, fl | 0x80000);
    }
}
FE* fileNodeAlloc(void) {
    FE* p = (FE*)fn_8030EB98(lbl_804CBF94);
    if (p == NULL) {
        TRY(fileListPurge, H)
        if (p == NULL) {
            TRY(fileListPurgeMem2, H)
            if (p == NULL) {
                TRY(fileListPurge, -1)
                if (p == NULL) {
                    TRY(fileListPurgeMem2, -1)
                }
            }
        }
    }
    if (p == NULL) fileTableDebugDump();
    if (p != NULL) feInit(p);
    return p;
}
void fileTableDebugDump(void) {
    char b1[0x20];
    char b2[0x20];
    FE* e;
    u32 mask = 0;
    mask |= 0x1cd831f1;
    ((VO0N*)sLock)->v08();
    for (e = sound_ut_list_get_next(sA, NULL); e != NULL; e = sound_ut_list_get_next(sA, e)) {
        if (e->name[0] != 0) {
        if (e->flags & mask) {
            char* p;
            e->flags;
            p = b1;
            *p = 0x5b; p++;
            
            if (e->flags & 1) { *p = 0x49; p++; }
            if (e->flags & 0x10) { *p = 0x5a; p++; }
            if (e->flags & 0x20) { *p = 0x56; p++; }
            if (e->flags & 0x4000000) {
                if (e->flags & 0x100000) { *p = 100; p++; } else { *p = 99; p++; }
            }
            if (e->flags & 0x40) { *p = 0x65; p++; }
            if (e->flags & 0x80) { *p = 0x45; p++; }
            if (e->flags & 0x100) { *p = 0x54; p++; }
            if (e->flags & 0x8000000) { *p = 0x50; p++; }
            if (e->flags & 0x10000000) { *p = 0x43; p++; }
            if (e->flags & 0x400000) { *p = 0x55; p++; }
            if (e->flags & 0x80000) { *p = 0x52; p++; }
            if (e->flags & 0x1000) { *p = 0x48; p++; }
            if (e->flags & 0x2000) { *p = 0x4c; p++; }
            *p = 0x5d;
            *(volatile char*)(p + 1) = 0;
        }
            if (flg(e, 0x10000000) == 0) *(volatile u32*)&e->size;

        }
    }
    for (e = sound_ut_list_get_next(sB, NULL); e != NULL; e = sound_ut_list_get_next(sB, e)) {
        if (e->name[0] != 0) {
        if (e->flags & mask) {
            char* p;
            e->flags;
            p = b2;
            *p = 0x5b; p++;
            
            if (e->flags & 1) { *p = 0x49; p++; }
            if (e->flags & 0x10) { *p = 0x5a; p++; }
            if (e->flags & 0x20) { *p = 0x56; p++; }
            if (e->flags & 0x4000000) {
                if (e->flags & 0x100000) { *p = 100; p++; } else { *p = 99; p++; }
            }
            if (e->flags & 0x800000) { *p = 0x65; p++; }
            if (e->flags & 0x80) { *p = 0x45; p++; }
            if (e->flags & 0x100) { *p = 0x54; p++; }
            if (e->flags & 0x8000000) { *p = 0x50; p++; }
            if (e->flags & 0x10000000) { *p = 0x43; p++; }
            if (e->flags & 0x400000) { *p = 0x55; p++; }
            if (e->flags & 0x80000) { *p = 0x52; p++; }
            if (e->flags & 0x1000) { *p = 0x48; p++; }
            if (e->flags & 0x2000) { *p = 0x4c; p++; }
            *p = 0x5d;
            *(volatile char*)(p + 1) = 0;
        }
            if (flg(e, 0x10000000) == 0) *(volatile u32*)&e->size;

        }
    }
    ((VO0N*)sLock)->v10();
}
#pragma pop
}
