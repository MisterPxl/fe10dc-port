#include "game/names.h"
/* fileTableLoad: open (or re-reference) an archive/file entry by name and wait until it is loaded.
   Sibling of fileTablePreload; takes one more reference and returns the entry's data pointer. */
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
int fn_8031D34C(void*, void*, int);
int fn_8031D284(void*, void*, int);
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
#if TARGET_PC
struct FB { u32 d : 19; u32 b12 : 1; u32 c : 3; u32 b8 : 1; u32 a : 8; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct FB { u32 a : 8; u32 b8 : 1; u32 c : 3; u32 b12 : 1; u32 d : 19; };
#endif
#if TARGET_PC
struct Msg { s8 type; u8 p1[3]; FE10_P32(FE) e; u32 a8; };   /* Wii layout: also sent by m2c fileDecompressDoneCallback and Lmsg */
#else
struct Msg { s8 type; u8 p1[3]; FE* e; u32 a8; };
#endif
#if TARGET_PC
static inline void slp() { fn_80320978((s64)5 * ((*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000)); }
#else
static inline void slp() { fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000)); }
#endif
static inline void waitLoaded(FE* e) {
    FE_EV("wait", e, 0)
    inc0(e);
    while (!(e->flags & 0x200000)) slp();
    dec0(e);
}
static inline void waitIdle(FE* e) {
    inc0(e);
    while (e->flags & 4) slp();
    dec0(e);
}
static inline void post(FE* e, u32 fl) {
    Msg* m;
#if TARGET_PC
    FE_AND(e, ~0x200000u);
    FE_OR(e, fl);
    FE_EV("post", e, fl)
#else
    e->flags = (e->flags & ~0x200000) | fl;
#endif
    fn_8031D34C(sQ2, &m, 1);
    m->type = 0;
    m->e = e;
    m->a8 = 0;
    fn_8031D284(sQ1, m, 1);
}
u32 fileTableLoad(const char* name, u32 fl) {
    FE* e;
#if TARGET_PC
    bool held = false;
#endif
    if ((fl & 0x80) && (fl & 0x40)) fl &= ~0x40;
    e = fileTableFindByName(name);
    if (e != NULL) {
#if TARGET_PC
        /* in use from here on: fileNodeAlloc below evicts unused entries when the table is full,
           this one too, before it is copied */
        inc0(e);
        held = true;
#endif
        FE_EV("found", e, fl)
#if TARGET_PC
        FE_OR(e, fl);
#else
        e->flags |= fl;
#endif
        if ((e->data & 0xF0000000) == 0x90000000) {
            if (!(fl & 0x80)) {
                if (flg(e, 0x800004)) {
                    FE* n;
                    waitLoaded(e);
                    n = fileNodeAlloc();
                    fileNodeCreateCopy(n, name, e, fl, fileDecompressStartCallback);
#if TARGET_PC
                    dec0(e);   /* the copy holds it now */
                    held = false;
#endif
                    e = n;
                }
            } else {
                if (e->a4b == -1) e->a4b = lbl_804CAA9C;
                if (flg(e, 0x04000000) && !flg(e, 0x100000)) {
                    waitLoaded(e);
                    if (!flg(e, 0x100000)) {
                        if (flg(e, 0x200000) || flg(e, 4)) {
                            waitIdle(e);
                            post(e, fl);
                        }
                    }
                } else if (flg(e, 0x800004) && flg(e, 0x08000000)) {
                    waitIdle(e);
                    post(e, fl);
                }
            }
        }
    } else {
        FE* a;
        e = fileNodeAlloc();
        fileNodeSetName(e, name);
        a = findArc(e->name);
        FE_EV("open", e, fl)
        if (a == NULL) fileNodeInitByName(e, name, fl);
        else fileNodeInitFromMemory(e, name, a, fl);
    }
    waitLoaded(e);
#if TARGET_PC
    if (!held)
#endif
    inc0(e);
    touch(e);
#if TARGET_PC
    FE_AND(e, ~((1u << 19) | (1u << 23)));   /* FB b12, b8 (host bit order) */
#else
    { FB* b = (FB*)&e->flags; b->b12 = 0; b->b8 = 0; }
#endif
    return e->data;
}
#pragma pop
}
