#include "game/names.h"
/* FE8 (Path of Radiance) save transfer: copies person data through a stream */
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

#if TARGET_PC
/* host: the stream layout of MemStream (rD fn_80089AA8.cpp) and Block (rJ fn_800799AC.cpp): base 0,
   cur 8, size 0x10, owned 0x18, vtable 0x20 (the generated table, MWCC slot 0x08 = entry 0); the
   virtual calls go through that table (fe10/vcall.h) */
#include "fe10/vcall.h"
struct BufData { u8* buf; u8* cur; int size; int sizeHi; u8 own; };
class Buf : public BufData {
public:
    void* vt;
    void* v08() { return ((void*(*)(Buf*))fe10_vslot((u32)(uintptr_t)vt, 0x08))(this); }   /* memRegionBegin: data */
    int v0C() { return ((int(*)(Buf*))fe10_vslot((u32)(uintptr_t)vt, 0x0C))(this); }
    void* v10() { return ((void*(*)(Buf*))fe10_vslot((u32)(uintptr_t)vt, 0x10))(this); }
};
#else
struct BufData { u8* buf; u8* cur; int size; u8 own; };
class Buf : public BufData {
public:
    virtual u32 v08();
    virtual u32 v0C();
    virtual u32 v10();
};
#endif
struct Reader : public BufData { void* vt; };

extern "C" {

extern u8 lbl_80380928[];
extern u8 lbl_80380940[];
extern char lbl_8037336C[];
extern char lbl_804CA3B8[8];
#if TARGET_PC
FE10_PROTO void streamInitFile(Reader* r, ptr32<const void> s, ...);
#else
void streamInitFile(Reader* r, const char* s, int a);
#endif
u32 streamReadU32Be(Reader* r);
int streamReadU8(Reader* r);
void streamWriteU8(Buf* w, u8 v);
#if TARGET_PC
FE10_PROTO void residentSymbolAdd(const char* s, p32arg);
#else
void residentSymbolAdd(const char* s, u32 v);
#endif
BOOL fe8DataHeaderCheck(void* p, void* a);
int fe8DataReadUnitsAndConvoy(void*, Buf* w, void* src);
void residentSymbolRemove(const char* s);
void fileEntryReleaseInternal(void* p);
void inheritEntryStatsBuild(void*, u8* a);
void fe8DataReadSupports(void*, u8* a);
int fe8DataReadPersons(Buf* p, Buf* w);
int fe8DataReadClasses(Buf* p, Buf* w);

struct BufObj : public Buf { int m14; };

static inline void readerDtor(Reader* r) {
    r->vt = lbl_80380940;
    if (r->own) {
        gameHeapFree(r->buf);
        r->buf = 0;
        r->own = 0;
    }
}

BOOL fe8DataImportFile(BufObj* p, void* a, void* b) {
    Reader r;
    Reader& rr = r;
    u8* m;
    r.cur = 0;
    r.buf = 0;
    r.size = 0;
    r.own = 0;
    r.vt = lbl_80380928;
    m = (u8*)heapAllocActive(0x2000, lbl_804CA3B8, 0);
    r.buf = m;
    r.cur = m;
    r.size = 0x2000;
    r.own = 1;
    if (fe8DataHeaderCheck(p, b) == 0) {
        readerDtor(&r);
        return 0;
    }
    p->m14 = fe8DataReadUnitsAndConvoy(p, p, b);
    residentFileLoadLinked((const char*)a);
    fe8DataReadPersons(p, (Buf*)&rr);
    fe8DataReadClasses(p, (Buf*)&rr);
    inheritEntryStatsBuild(p, (u8*)p->v08());
    fe8DataReadSupports(p, (u8*)p->v08());
    residentSymbolRemove(lbl_8037336C);
    residentSymbolRemove(lbl_8037336C + 5);
    fileEntryReleaseInternal(a);
    readerDtor(&r);
    return 1;
}

void streamWriteU32Be(Buf* w, int v);
void streamInitRead(Reader* r, void* a);
int streamReadU16Be(Reader* r);
void streamWriteFill(Buf* w, int a, int b);

int fe8DataReadPersons(Buf*, Buf* w) {
    int n;
    int i;
    Reader r;
    streamInitFile(&r, lbl_8037336C + 0xA, 0);
    n = streamReadU32Be(&r);
    if ((u32)n > 0x47) {
        n = 0x47;
    }
    residentSymbolAdd(lbl_8037336C + 5, w->v10());
    for (i = 0; i < n; i++) {
        streamWriteU8(w, i + 1);
        r.cur += 0x18;
        streamReadU32Be(&r);
        r.cur += 0x1D;
        streamWriteU8(w, 0);
        { for (int j = 0; j < 8; j++) { int b = streamReadU8(&r); streamWriteU8(w, b); } }
        { for (int k = 0; k < 8; k++) { streamWriteU8(w, 0); } }
#if TARGET_PC
        r.cur = (u8*)((FE10_PTRINT(r.cur) + 0x13) & ~(uintptr_t)3);
#else
        r.cur = (u8*)(((u32)r.cur + 0x13) & ~3);
#endif
    }
    streamWriteU8(w, 0);
    readerDtor(&r);
    return n;
}

static inline const char* SS() { return lbl_8037336C; }
int fe8DataReadClasses(Buf*, Buf* w) {
    Reader r;
    int n;
    int v;
    int i;
    streamInitFile(&r, lbl_8037336C + 0x16, 0);
    n = streamReadU32Be(&r);
    residentSymbolAdd(lbl_8037336C, w->v10());
    for (i = 0; i < n; i++) {
        streamWriteU8(w, i + 1);
        r.cur += 0x14;
        streamReadU32Be(&r);
        v = 0;
        { for (int m = 0; m < 5; m++) {
#if TARGET_PC
            const char* t = (const char*)fe10_p32(streamReadU32Be(&r));
#else
            const char* t = (const char*)streamReadU32Be(&r);
#endif
            if (t != 0 && fn_80291188(t, lbl_8037336C + 0x1F) == 0) {
                v = 0x14;
            }
        } }
        streamWriteU8(w, v);
        r.cur += 0x18;
        { for (int j = 0; j < 8; j++) { int b = streamReadU8(&r); streamWriteU8(w, b); } }
        { for (int k = 0; k < 8; k++) { int b = streamReadU8(&r); streamWriteU8(w, b); } }
#if TARGET_PC
        r.cur = (u8*)((FE10_PTRINT(r.cur) + 0x13) & ~(uintptr_t)3);
#else
        r.cur = (u8*)(((u32)r.cur + 0x13) & ~3);
#endif
    }
    streamWriteU8(w, 0);
    readerDtor(&r);
    return n;
}

int fe8DataReadUnitsAndConvoy(void*, Buf* w, void* src) {
    int c1;
    Reader r;
    int c2;
    int i;
    c1 = 0;
    c2 = 0;
    streamWriteU32Be(w, 0);
    streamWriteU32Be(w, 0);
    streamInitRead(&r, src);
    r.cur += 0x70;
    streamReadU32Be(&r);
    r.cur += 0x44;
    streamReadU32Be(&r);
    r.cur += 0x214;
    streamReadU32Be(&r);
    r.cur += 0x20;
    streamReadU32Be(&r);
    for (i = 0; i < 0x9F; i++) {
        int t = streamReadU16Be(&r);
        if ((u16)t != 0) {
            streamWriteU8(w, t);
            {
                int t2 = streamReadU16Be(&r);
                streamWriteU8(w, t2);
            }
            r.cur += 5;
            {
                int t3 = streamReadU8(&r);
                streamWriteU8(w, t3);
            }
            r.cur += 0x10;
            streamWriteU8(w, 0);
            { for (int j = 0; j < 8; j++) { int b = streamReadU8(&r); streamWriteU8(w, b); } }
            r.cur += 0x18;
            { for (int j = 0; j < 8; j++) {
                if (streamReadU32Be(&r) == 0xBB0100) {
                    c1++;
                }
            } }
            { for (int j = 0; j < 8; j++) { int b = streamReadU8(&r); streamWriteU8(w, b); } }
            r.cur += 0xE;
            streamWriteFill(w, 8, 0);
            { for (int j = 0; j < 8; j++) { int b = streamReadU8(&r); streamWriteU8(w, b); } }
            c2++;
            r.cur += 0x17;
        }
    }
    streamWriteU8(w, 0);
    streamReadU32Be(&r);
    { for (int j = 0; j < 0xC8; j++) {
        if (streamReadU32Be(&r) == 0xBB0100) {
            c1++;
        }
    } }
    streamReadU32Be(&r);
    i = w->v0C();
    w->cur = w->buf;
    streamWriteU32Be(w, c1);
    streamWriteU32Be(w, c2);
    readerDtor(&r);
    return i;
}

struct NamePair { const char* a; const char* b; };
extern NamePair lbl_803922E8[];
struct PairHdr { u8 pad[4]; int n; };
struct PairTbl { PairHdr* h; u8* items; };
#if TARGET_PC   /* PairHdr: the Path of Radiance clear data in the system save (sys->v70), file data: big-endian */
#define PAIR_N(h) ((int)fe10_ld32(&(h)->n))
#define PAIR_W0(h) ((int)fe10_ld32((h)))
#else
#define PAIR_N(h) h->n
#define PAIR_W0(h) *(int*)h
#endif


static inline const char* pairName(NamePair* t) {
    if (t->b != 0) {
        return t->b;
    }
    return t->a;
}

static inline int findId(const char* s) {
    NamePair* t = lbl_803922E8;
    int i;
    for (i = 0; i < 0x47; i++, t++) {
        if (fn_80291188(s, pairName(t)) == 0) {
            return i;
        }
    }
    return 0;
}

static inline u8* findEntry(PairTbl* p, int id) {
    int i;
    for (i = 0; i < PAIR_N(p->h); i++) {
        u8* e = p->items + i * 0x24;
        if (*(s8*)e == id) {
            return e;
        }
    }
    return 0;
}

u8* fe8DataFindUnitByPid(PairTbl* p, u8* q) {
    const char* s = (const char*)(q + 4);
    return findEntry(p, findId(s));
}

u8* residentDataFindByName(const char* s);

static inline u8* findRow(u8* tbl, int id) {
    u8* p;
    for (p = tbl; *(s8*)p != 0; p += 0x12) {
        if (id == *(s8*)p) {
            return p;
        }
    }
    return 0;
}

static inline u8 grade(u8 v) {
    if (v >= 0xFB) return 0x53;
    if (v >= 0xB5) return 0x41;
    if (v >= 0x79) return 0x42;
    if (v >= 0x47) return 0x43;
    if (v >= 0x1F) return 0x44;
    return v >= 1 ? 0x45 : 0x2D;
}

#define ADDS(i, j) e[i] += a[j] + b[j]

void inheritEntryStatsBuild(void*, u8* data) {
    u32 n;
    u8* t2;
    u8* e;
    u32 i;
    u8* t1;
    e = data + 8;
#if TARGET_PC   /* written by the stream (streamWriteU32Be): big-endian */
    n = fe10_ld32(data + 4);
#else
    n = *(u32*)(data + 4);
#endif
    t1 = residentDataFindByName(lbl_8037336C + 5);
    t2 = residentDataFindByName(lbl_8037336C);
    for (i = 0; i < n; e += 0x24, i++) {
        s8 id;
        u8* a;
        u8* b;
        int j;
        id = *(s8*)e;
        if (id != 0) {
            a = findRow(t1, id);
            b = findRow(t2, *(s8*)(e + 1));
            ADDS(2, 1);
            ADDS(4, 2);
            ADDS(5, 3);
            ADDS(6, 4);
            ADDS(7, 5);
            ADDS(8, 6);
            e[9] = e[9] + a[7];
            ADDS(10, 8);
            ADDS(11, 9);
            if ((s8)e[4] >= (s8)b[10]) e[3] |= 1;
            if ((s8)e[5] >= (s8)b[11]) e[3] |= 2;
            if ((s8)e[6] >= (s8)b[12]) e[3] |= 4;
            if ((s8)e[7] >= (s8)b[13]) e[3] |= 8;
            if ((s8)e[8] >= (s8)b[14]) e[3] |= 0x10;
            if ((s8)e[9] >= (s8)b[15]) e[3] |= 0x20;
            if ((s8)e[10] >= (s8)b[16]) e[3] |= 0x40;
            if ((s8)e[11] >= (s8)b[17]) e[3] |= 0x80;
            for (j = 0; j < 8; j++) {
                e[0xC + j] = grade(e[0xC + j]);
            }
        }
    }
}

static inline int findId2(const char* const& s) {
    NamePair* t = lbl_803922E8;
    int i;
    for (i = 0; i < 0x47; i++, t++) {
        if (fn_80291188(s, t->a) == 0) {
            return i;
        }
    }
    return 0;
}

static inline u8* findE(u8* e, int count, int id) {
    int j;
    for (j = 0; j < count; j++, e += 0x24) {
        s8 v = *e;
        if (v != 0 && id == v) {
            return e;
        }
    }
    return 0;
}

void fe8DataReadSupports(void*, u8* data) {
u8* q;
    u8* ent;
    int m;
    int count;
    u8* base;
    int id;
    int zero;
    Reader r;
    int i;
    int k;
    int n;
    const char* s;
    base = data + 8;
#if TARGET_PC   /* big-endian stream word */
    count = (int)fe10_ld32(data + 4);
#else
    count = *(int*)(data + 4);
#endif
    streamInitFile(&r, lbl_8037336C + 0x2A, 0);
    n = streamReadU32Be(&r);
    zero = 0;
    for (i = 0; i < n; i++) {
#if TARGET_PC
        s = (const char*)fe10_p32(streamReadU32Be(&r));
#else
        s = (const char*)streamReadU32Be(&r);
#endif
        if (s != 0) {
            s += 4;
        }
        id = findId2(s);
        ent = findE(base, count, id);
        if (ent == 0) {
            int sk = streamReadU32Be(&r); r.cur += sk * 8;
        } else {
            m = streamReadU32Be(&r);
            for (k = 0; k < m; k++) {
#if TARGET_PC
                const char* p = (const char*)fe10_p32(streamReadU32Be(&r));
#else
                const char* p = (const char*)streamReadU32Be(&r);
#endif
                int id2 = 0;
                if (p != 0) {
                    id2 = findId2(p + 4);
                }
                if (id2 != 0) {
                    int a, b, c;
                    q = ent + k;
                    u8 old;
                    q[0x14] = id2;
                    old = q[0x1C];
                    a = streamReadU8(&r);
                    b = streamReadU8(&r);
                    c = streamReadU8(&r);
                    streamReadU8(&r);
                    q[0x1C] = zero;
                    if (old > (u8)a) q[0x1C]++;
                    if (old > (u8)b) q[0x1C]++;
                    if (old > (u8)c) q[0x1C]++;
                } else {
                    q = ent + k;
                    q[0x14] = zero;
                    q[0x1C] = zero;
                    streamReadU32Be(&r);
                }
            }
        }
    }
    readerDtor(&r);
}

}
