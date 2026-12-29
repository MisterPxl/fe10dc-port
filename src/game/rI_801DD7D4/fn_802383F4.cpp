#include "game/names.h"
/* Archive/file entry manager: file statics at lbl_80425478 (two entry lists, a lock object, queues, loader thread). */
#include "game/rI_801DD7D4/fn_thp.h"
#include "game/rI_801DD7D4/vobj.h"
#if TARGET_PC
#define VO0N VO0NHost   /* sLock is a host lock object (vobj.h) */
#endif
#pragma auto_inline off

#if TARGET_PC
/* Host: Wii layout like fn_fe.h (docs/port/P3_BOOT.md 3) */
struct FE {
    FE10_P32(void) vt;
    int a4;
    int a8;
    char name[0x3F];
    u8 a4b;
    u32 hash;
    volatile u32 flags;
    u16 rc;
    u8 a56;
    u8 p57;
    u32 a58;
    FE10_P32(FE) parent;
    u32 data;
    u32 size;
    u32 pos;
};
static_assert(__builtin_offsetof(FE, pos) == 0x68, "FE keeps the Wii layout");
#else
struct FE {
    void* vt;
    int a4;
    int a8;
    char name[0x3F];
    u8 a4b;
    u32 hash;
    volatile u32 flags;
    u16 rc;
    u8 a56;
    u8 p57;
    u32 a58;
    FE* parent;
    u32 data;
    u32 size;
    u32 pos;
};
#endif
#if TARGET_PC
/* Host: the "pack" archive (docs/formats/containers.md) stays big-endian in memory */
struct Ent { FE10_BE32 a0; FE10_BP32(char) name; FE10_BE32 data; FE10_BE32 size; };
struct Hdr { FE10_BE32 a0; FE10_BE16 count; FE10_BE16 a6; Ent ent[1]; };
#else
struct Ent { int a0; char* name; u32 data; u32 size; };
struct Hdr { int a0; u16 count; u16 a6; Ent ent[1]; };
#endif
struct Lmsg { u8 kind; u8 p[3]; int a4; int a8; };

extern "C" {
#if TARGET_PC
/* Host: the file statics of this Wii TU are shared with the files that include fn_fe.h
   (one copy, port/rvl-extra/os_min.cpp; docs/port/P3_BOOT.md 4) */
#define sA fe10_fe_sA
#define sB fe10_fe_sB
#define sPad fe10_fe_sPad
#define sLock fe10_fe_sLock
#ifdef FE10_M1_LOADER
#define sQ1 fe10_fe_sQ1
#define sQ2 fe10_fe_sQ2
#else
/* the Wii statics are lbl_80425478+0x40/+0x60; m2c code (fileDecompressDoneCallback) names them */
#define sQ1 lbl_804254B8
#define sQ2 lbl_804254D8
#endif
#define sThread fe10_fe_sThread
#define sStack fe10_fe_sStack
extern u8 sA[0x20];
extern u8 sB[0x20];
extern u8 sPad[0x20];
extern u8 sLock[0x40];
extern u8 sQ1[0x40];
extern u8 sQ2[0x40];
extern u8 sThread[0x400];
extern u8 sStack[0x2000];
#else
static u8 sA[0xC];
static u8 sB[0xC];
static u8 sPad[0xC];
static u8 sLock[0x1C];
static u8 sQ1[0x20];
static u8 sQ2[0x20];
static u8 sThread[0x318];
static u8 sStack[0x2000];
#endif
extern u8 lbl_804CBF98;
extern void* lbl_804CBF9C;
extern void* lbl_804CBFA0;
extern void* lbl_804CBFA4;
void fileTableWorkerThread(void*);

void fileWorkerThreadInit(void) {
    int off;
    int i;
    if (lbl_804CBF98 == 0) {
        lbl_804CBF9C = heapAllocAligned(0xc00, 0x40);
        lbl_804CBFA0 = heapAllocAligned(0x400, 0x40);
        lbl_804CBFA4 = heapAllocAligned(0x400, 0x40);
        fn_8031D224(sQ1, lbl_804CBFA0, 0x100);
        fn_8031D224(sQ2, lbl_804CBFA4, 0x100);
        for (i = 0, off = 0; i < 0x100; i++, off += 0xc) {
            fn_8031D284(sQ2, (u8*)lbl_804CBF9C + off, 1);
        }
#if TARGET_PC
        fn_8031FC48(sThread, (void*)fileTableWorkerThread, 0, sStack + 0x2000, 0x2000, 0x10, 1);
#else
        fn_8031FC48(sThread, fileTableWorkerThread, 0, sStack + 0x2000, 0x2000, 0x10, 1);
#endif
        fn_803202B0(sThread);
        lbl_804CBF98 = 1;
    }
}

#if TARGET_PC
struct Loc { u8 p[8]; FE10_P32(u16) cls; u8 pc[4]; FE10_P32(u8) lower; };
#else
struct Loc { u8 p[8]; u16* cls; u8 pc[4]; u8* lower; };
#endif
#if TARGET_PC
struct LocS { u8 p[0x38]; FE10_P32(Loc) c; };
#else
struct LocS { u8 p[0x38]; Loc* c; };
#endif
extern LocS lbl_80393728;
static inline int bad(int c) {
    return c < 0 || c >= 0x100;
}
static inline int up(int c) {
    return bad(c) ? 0 : lbl_80393728.c->cls[c] & 0x200;
}
static inline int low(int c) {
    return bad(c) ? c : lbl_80393728.c->lower[c];
}
/* normalise a path: strip a leading slash, lower-case it, map \ to /, and hash it */
void fileNodeSetName(FE* e, const char* s) {
    char* d;
    int i;
    if (*s == '/' || *s == '\\') s++;
    e->hash = 0;
    d = e->name;
    for (i = 0; *s != 0 && i < 0x3e; i++, s++, d++) {
        if (up(*s)) {
            *d = low(*s);
        } else if (*s == '\\') {
            *d = '/';
        } else {
            *d = *s;
        }
        e->hash = *d + e->hash * 0x25;
    }
    *d = 0;
}

static inline u32 flg(FE* e, u32 m) { return e->flags & m; }
u64 fn_8028C418(u64, u64);
char* strcpy(char*, const char*);
char* fn_80291314(const char*, int);
FE* fileNodeAlloc(void);
u64 OSGetTime(void);
void sound_ut_list_append(void*, FE*);
#pragma push
#pragma use_lmw_stmw on
void fileNodeFinishLoad(FE* e) {
    char buf[0x80];
    if (!flg(e, 0x08000000)) return;
    if (flg(e, 0x04000000)) {
        if (!flg(e, 0x00100000)) return;
    }
    if (flg(e, 0x00800000)) return;
    {
#if TARGET_PC
        Hdr* h = (Hdr*)fe10_p32(e->data);
#else
        Hdr* h = (Hdr*)e->data;
#endif
        Ent* n = h->ent;
        int i;
        for (i = 0; i < h->count; i++, n++) {
            FE* c;
            char* p;
#if TARGET_PC
            fe10_st32(&n->name, fe10_ld32(&n->name) + fe10_c32(h));
            n->data = n->data + fe10_c32(h);
#else
            n->name = (char*)((u32)n->name + (u32)h);
            n->data = n->data + (u32)h;
#endif
            strcpy(buf, e->name);
            p = fn_80291314(buf, '/');
            if (p != NULL) {
                strcpy(p + 1, n->name);
            } else {
                strcpy(buf, n->name);
            }
            c = fileNodeAlloc();
            fileNodeSetName(c, buf);
            {
                u32 f = e->flags;
                c->flags = 0;
                {
                    u32 t = c->flags | (f & 0xE3D8F1AF);
                    t |= 0x10200000;
                    c->flags = t;
                }
            }
            c->a4b = e->a4b;
            c->parent = e;
            c->data = n->data;
            c->size = n->size;
            c->pos = n->size;
#if TARGET_PC
            c->a58 = fn_8028C418(OSGetTime(), *(u32*)FE10_ABS(0x800000F8) >> 2);
#else
            c->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
#endif
            if ((c->data & 0xF0000000) != 0x90000000) {
                ((VO0N*)sLock)->v08();
                sound_ut_list_append(sA, c);
                ((VO0N*)sLock)->v10();
            } else {
                ((VO0N*)sLock)->v08();
                sound_ut_list_append(sB, c);
                ((VO0N*)sLock)->v10();
            }
        }
    }
}
#pragma pop
void fileDecompressStartCallback(int, int b, int, int a) {
    Lmsg* m;
    fn_8031D34C(sQ2, &m, 1);
    m->kind = 1;
    m->a4 = a;
    m->a8 = b;
    fn_8031D284(sQ1, m, 1);
}
void fileChildReadyCallback(int, int b, int, int a) {
    Lmsg* m;
    fn_8031D34C(sQ2, &m, 1);
    m->kind = 2;
    m->a4 = a;
    m->a8 = b;
    fn_8031D284(sQ1, m, 1);
}
extern u8 lbl_80390C58[];
void fn_80079210(void*);
#if TARGET_PC
FE10_PROTO FE* fileTableFindByName(p32arg);
#else
FE* fileTableFindByName(u32);
#endif
int fileTableGetRefCount(u32 k) {
    FE* e = fileTableFindByName(k);
    if (e == NULL) return -1;
    return e->rc;
}
extern s8 lbl_804CAA9C;
int fileGroupGet(void) { return lbl_804CAA9C; }
struct Guard {
    VO0N* m;
    Guard(VO0N* l) : m(l) { m->v08(); }
    ~Guard() { m->v10(); }
};
FE* sound_ut_list_get_next(void*, FE*);
#pragma push
#pragma use_lmw_stmw on
#define FINDD(d, l, k, r) { \
    FE* p; \
    k->v08(); \
    l = sB; \
    if ((d & 0xF0000000) != 0x90000000) l = sA; \
    for (p = sound_ut_list_get_next(l, NULL); p != NULL; p = sound_ut_list_get_next(l, p)) { \
        if (p->data == d) { r = p; break; } \
    } \
    k->v10(); \
}
char* fileTableNameOfHandle(u32 d) {
    void* l;
    VO0N* k = (VO0N*)sLock;
    FE* r = NULL;
    FINDD(d, l, k, r)
    if (r != NULL) return r->name;
    return NULL;
}
u32 fileTableSizeOfAddress(u32 d) {
    FE* r = NULL;
    VO0N* k = (VO0N*)sLock;
    void* l;
    FINDD(d, l, k, r)
    if (r == NULL) return 0;
    return r->size;
}
#pragma pop
void fn_802FAB20(int);
int fn_8030EC9C(int, int, int);
void* fn_8030EA0C(void*, int, int, int, int);
void* fn_8030ECD8(void*, u32);
void* fn_8030E294(void*, u32, int);
void sound_ut_list_init(void*, int);
void fileCopyThreadInit(u32);
extern void* lbl_804CBF94;
#if TARGET_PC
extern "C" void fe10_mem2_extend(void*);
#endif
extern void* lbl_804CBF90;
extern u8 lbl_8041F080[];
void fileTableInit(u32 mem2) {
    int n;
    fn_802FAB20(1);
    n = fn_8030EC9C(0xa8, 0x400, 4);
    lbl_804CBF94 = fn_8030EA0C(heapAllocAligned(n, 0x40), n, 0xa8, 4, 4);
    n = mem2 & ~0x1f;
    if (n != 0) {
        lbl_804CBF90 = fn_8030E294(fn_8030ECD8(lbl_8041F080, n), n, 4);
#if TARGET_PC
        fe10_mem2_extend(lbl_804CBF90);   /* port: battle models on the map (heapover.cpp) */
#endif
    }
    sound_ut_list_init(sA, 4);
    sound_ut_list_init(sB, 4);
    sound_ut_list_init(sPad, 4);
    fileWorkerThreadInit();
    fileCopyThreadInit(0x100);
}
void sound_ut_list_remove(void*, FE*);
#if TARGET_PC
FE10_PROTO void residentDataUnlink(p32arg);
#else
void residentDataUnlink(u32);
#endif
void fn_8030EC2C(void*, FE*);
#if TARGET_PC
class VD { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void d(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } };
#else
class VD { public: virtual void d(int); };
#endif
#pragma push
#pragma use_lmw_stmw on
void fileArchiveReleaseCopies(FE* e) {
    u32 d;
    VO0N* k;
    FE* r;
    void* l;
    Hdr* h;
    int i;
    FE* p;
    if (flg(e, 0x04000000)) {
        if (!flg(e, 0x00100000)) return;
    }
    if (flg(e, 0x00800000)) return;
    if (flg(e, 0x08000000)) {
#if TARGET_PC
        h = (Hdr*)fe10_p32(e->data);
#else
        h = (Hdr*)e->data;
#endif
        i = 0;
        if (i < h->count) {
            k = (VO0N*)sLock;
            for (; i < h->count; i++) {
                d = h->ent[0].data;
                r = NULL;
                ((VO0N*)sLock)->v08();
                l = sB;
                if ((d & 0xF0000000) != 0x90000000) l = sA;
                for (p = sound_ut_list_get_next(l, NULL); p != NULL; p = sound_ut_list_get_next(l, p)) {
                    if (p->data == d) { r = p; break; }
                }
                k->v10();
                if (r != NULL) fileArchiveReleaseCopies(r);
            }
        }
    } else if (flg(e, 1)) {
        residentDataUnlink(e->data);
#if TARGET_PC
        __atomic_fetch_and((u32*)&e->flags, ~1u, __ATOMIC_SEQ_CST);   /* as FE_AND, fn_fe.h */
#else
        e->flags &= ~1;
#endif
    }
}
void fileArchiveDeleteChildren(FE* e) {
    u32 d;
    FE* r;
    VO0N* k;
    void* l;
    Hdr* h;
    Ent* n;
    int i;
    FE* p;
    if (flg(e, 0x04000000)) {
        if (!flg(e, 0x00100000)) return;
    }
    if (flg(e, 0x00800000)) return;
    if (flg(e, 0x08000000)) {
#if TARGET_PC
        h = (Hdr*)fe10_p32(e->data);
#else
        h = (Hdr*)e->data;
#endif
        i = 0;
        n = h->ent;
        if (i < h->count) {
            k = (VO0N*)sLock;
            for (; i < h->count; i++, n++) {
                d = n->data;
                r = NULL;
                ((VO0N*)sLock)->v08();
                l = sB;
                if ((d & 0xF0000000) != 0x90000000) l = sA;
                for (p = sound_ut_list_get_next(l, NULL); p != NULL; p = sound_ut_list_get_next(l, p)) {
                    if (p->data == d) { r = p; break; }
                }
                k->v10();
                if (r != NULL) {
                    k->v08();
                    if ((r->data & 0xF0000000) != 0x90000000) {
                        sound_ut_list_remove(sA, r);
                    } else {
                        sound_ut_list_remove(sB, r);
                    }
                    k->v10();
                    ((VD*)r)->d(-1);
                    fn_8030EC2C(lbl_804CBF94, r);
                }
            }
        }
    }
}
#pragma pop
}
