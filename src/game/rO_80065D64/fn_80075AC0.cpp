#include "game/names.h"
/* Named data files: tag check, symbol table, global name hash, 80075AC0..800772EC. */
#include "game/rO_80065D64/types.h"
#pragma auto_inline off

struct Hdr {
    u32 f0;
    u32 size;   /* 4 */
    u32 nKey;   /* 8 */
    u32 nSym;   /* C */
    u32 nC;     /* 10 */
    u8 pad14[4];
    s8 tag[7];  /* 18 */
    s8 reg;     /* 1F */
};

struct Sym { u32 key; u32 off; };

#if TARGET_PC
struct Node {
    FE10_P32(Node) next;
    u32 hash;
    FE10_P32(const char) name;
    FE10_P32(void) data;
};
#else
struct Node {
    Node* next;
    u32 hash;
    const char* name;
    void* data;
};
#endif

#if TARGET_PC
struct NameTab {
    int n;
    FE10_P32(void) heap;   FE10_P32(void) mem;    FE10_P32(Node) b[0x7EB]; /* C */
};
#else
struct NameTab {
    int n;
    void* heap;   /* 4 */
    void* mem;    /* 8 */
    Node* b[0x7EB]; /* C */
};
#endif

#if TARGET_PC
class Lock {
public:
    uint32_t fe10_vt; /* MWCC vptr at +0 (fe10/vcall.h): Wii-layout objects */
    void lock() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void unlock() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
};
#else
class Lock {
public:
    virtual void lock();
    virtual void v0C();
    virtual void unlock();
};
#endif

extern "C" {
extern s8* lbl_804CA3A8;
extern NameTab lbl_803CB870;
extern u8 lbl_803CD828[];
#define LOCK ((Lock*)lbl_803CD828)
extern u32 fn_8030EC9C(int, int, int);
extern void* heapAllocAligned(u32, int);
extern void wordFill(void*, int, u32);
extern void* fn_8030EA0C(void*, u32, int, int, int);
extern Node* fn_8030EB98(void*);
extern void fn_8030EC2C(void*, Node*);
extern int residentSymbolRemove(const char*);

static inline BOOL TagOk(Hdr* h, const s8* m) {
    int i;
    for (i = 0; i < 7; i++) {
        if (h->tag[i] != m[i]) {
            return 0;
        }
    }
    return 1;
}

static inline u32* Keys(Hdr* h) {
    Hdr* q = (Hdr*)((u8*)h + (h->size & ~3));
    return (u32*)(q + 1);
}

static inline Hdr* GetHdr(Hdr* h) {
    const s8* m = lbl_804CA3A8;
    if (TagOk(h, m)) {
        return h;
    }
    h = (Hdr*)((u8*)h - 0x20);
    if (TagOk(h, m)) {
        return h;
    }
    return 0;
}

static inline void SymFind(Hdr* h, u32* k, u32 key) {
    u32 j;
    for (j = 0; j < h->nKey; j++) {
        if (key == *k) {
            break;
        }
        k++;
    }
}

#if TARGET_PC
extern FE10_PROTO ptr32<Hdr> fileTableDataOfName(void*);
#else
extern Hdr* fileTableDataOfName(void*);
#endif
extern Hdr* fileLoadByName(void*, int);
extern void fileTableSetFlags(void*, int);
#if TARGET_PC
extern FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
extern void fileTableReleaseByHandle(Hdr*);
#endif
extern void residentSymbolAdd(const char*, void*);

#pragma push
#pragma use_lmw_stmw on
#if TARGET_PC
extern "C" int fe10_reloc_native;   /* see residentDataLink */
int fe10_reloc_native;
#endif
#if TARGET_PC
extern "C" void fe10_verify_note_file(const void* p, u32 n);
#endif
void residentDataLink(Hdr* h) {
#if TARGET_PC
    /* convert the container header/tables to host order once (data stays big-endian) */
    if (!TagOk(h, lbl_804CA3A8)) {
        fe10_isbin_meta_to_native(h);
    }
    fe10_verify_note_file(h, 0x20 + h->size);   /* verify.cpp: big-endian data range for ppcdiff */
#endif
    u8* base = (u8*)h + 0x20;
    u32* keys = (u32*)(base + (h->size & ~3));
    char* strs;
    Sym* s = (Sym*)(keys + h->nKey);
    strs = (char*)(s + h->nSym) + h->nC * 8;
    if (!TagOk(h, lbl_804CA3A8)) {
        u32* k = keys;
        u32 i;
        h->tag[0] = lbl_804CA3A8[0];
        h->tag[1] = lbl_804CA3A8[1];
        h->tag[2] = lbl_804CA3A8[2];
        h->tag[3] = lbl_804CA3A8[3];
        h->tag[4] = lbl_804CA3A8[4];
        h->tag[5] = lbl_804CA3A8[5];
        h->tag[6] = lbl_804CA3A8[6];
        i = 0;
        while (i < h->nKey) {
            u32 v = *k;
            k++;
            i++;
            u32 off = v & ~3;
#if TARGET_PC
            /* big-endian pointer field; the 32-bit value is the window offset. Files whose
               readers use native 32-bit pointer slots (FE10Battle.cms, fe10_reloc_native set
               by the loader's caller) get native pointers instead. */
            if (fe10_reloc_native)
                *(u32*)(base + off) = fe10_ld32(base + off) + fe10_c32(base);
            else
                fe10_st32(base + off, fe10_ld32(base + off) + fe10_c32(base));
#else
            *(u32*)(base + off) += (u32)base;
#endif
        }
    }
    if (!h->reg) {
        h->reg = 1;
        u32 i = 0;
        if (h->nSym != 0) {
            for (; i < h->nSym; i++) {
                u32 key = s->key;
                const char* name = strs + s->off;
                void* data = base + (key & ~3);
                SymFind(h, keys, key);
                residentSymbolAdd(name, data);
                s++;
            }
        }
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
void residentDataUnlink(Hdr* h);
#pragma pop

Hdr* residentHeaderFind(Hdr* h) {
    const s8* m = lbl_804CA3A8;
    if (TagOk(h, m)) {
        return h;
    }
    h = (Hdr*)((u8*)h - 0x20);
    if (TagOk(h, m)) {
        return h;
    }
    return 0;
}

void* residentFileLoadLinked(void* a) {
    Hdr* h = fileLoadByName(a, 1);
    residentDataLink(h);
    fileTableSetFlags(a, 0x400000);
    return (u8*)GetHdr(h) + 0x20;
}

void* residentFileLoadLinkedFlags(void* a, int f) {
    Hdr* h = fileLoadByName(a, f | 1);
    residentDataLink(h);
    fileTableSetFlags(a, 0x400000);
    return (u8*)GetHdr(h) + 0x20;
}

void residentFileReleaseRef(Hdr* h) {
    fileTableReleaseByHandle(GetHdr(h));
}

void fileEntryReleaseInternal(void* a) {
    fileTableReleaseByHandle(GetHdr((Hdr*)((u8*)GetHdr(fileTableDataOfName(a)) + 0x20)));
}

u32 residentSymbolCount(Hdr* h) {
    return GetHdr(h)->nSym;
}

const char* residentSymbolName(Hdr* h, int idx);

void residentSymbolTableInit(void) {
    lbl_803CB870.n = 0;
    int i;
    for (i = 0; i < 0x7EB; i++) {
        lbl_803CB870.b[i] = 0;
    }
#if TARGET_PC
    /* the unit size is sizeof(Node): 0x10 on the Wii, 0x20 with 64-bit pointers */
    u32 sz = fn_8030EC9C(sizeof(Node), 0x4000, 4);
    void* m = heapAllocAligned(sz, 0x40);
    wordFill(m, 0, sz);
    lbl_803CB870.mem = (u8*)m + (sz - 0x40000);
    lbl_803CB870.heap = fn_8030EA0C(m, sz, sizeof(Node), 4, 4);
#else
    u32 sz = fn_8030EC9C(0x10, 0x4000, 4);
    void* m = heapAllocAligned(sz, 0x40);
    wordFill(m, 0, sz);
    lbl_803CB870.mem = (u8*)m + (sz - 0x40000);
    lbl_803CB870.heap = fn_8030EA0C(m, sz, 0x10, 4, 4);
#endif
}

u32 stringHash(const char* s) {
    u32 h = 0;
    while (*s) {
        h = *s++ + h * 37;
    }
    return h;
}

#pragma push
#pragma use_lmw_stmw on
static inline u32 Hash31(const char* s0) {
    const char* s = s0;
    u32 k;
    k = 0;
    while (*s) {
        k = *s++ + k * 31;
    }
    return k;
}

static inline Node* NewNode(const char* name, void* data) {
    LOCK->lock();
    Node* n = fn_8030EB98(lbl_803CB870.heap);
    lbl_803CB870.n++;
    LOCK->unlock();
    n->next = 0;
    n->hash = Hash31(name);
    n->name = name;
    n->data = data;
    return n;
}

struct HK { u32 h; u32 g; };

void residentSymbolAdd(const char* name, void* data);
#pragma pop

void* residentSymbolFind(const char* s) {
    u32 g;
    void* r;
    Lock* l;
    u32 h;
#if TARGET_PC   /* callers with a 32-bit (or sign-extended) string slot pass the raw Wii address */
    if ((uintptr_t)s - 0x80000000ull < 0x80000000ull || ((uintptr_t)s >> 32) == 0xFFFFFFFFu) s = (const char*)fe10_p32((u32)(uintptr_t)s);
#endif
    if (s == 0) {
        return 0;
    }
    h = 0;
    g = 0;
    while (*s) {
        h = *s + h * 37;
        g = *s + g * 31;
        s++;
    }
    r = 0;
    l = LOCK;
    l->lock();
    Node* n;
    for (n = lbl_803CB870.b[h % 0x7EB]; n != 0; n = n->next) {
        if (g == n->hash) {
            r = n->data;
        }
    }
    l->unlock();
    return r;
}

void* residentDataFindByName(const char* s) {
#if TARGET_PC   /* raw Wii string address from a 32-bit slot */
    if ((uintptr_t)s - 0x80000000ull < 0x80000000ull || ((uintptr_t)s >> 32) == 0xFFFFFFFFu) s = (const char*)fe10_p32((u32)(uintptr_t)s);
#endif
    u32 g;
    u32 h;
    Lock* l;
    void* r;
    if (s == 0) {
        r = 0;
    } else {
        h = 0;
        g = 0;
        while (*s) {
            h = *s + h * 37;
            g = *s + g * 31;
        s++;
        }
        r = 0;
        l = LOCK;
        l->lock();
        Node* n;
        for (n = lbl_803CB870.b[h % 0x7EB]; n != 0; n = n->next) {
            if (g == n->hash) {
                r = n->data;
            }
        }
        l->unlock();
    }
    return r;
}

#pragma push
#pragma use_lmw_stmw on
int residentSymbolRemove(const char* s) {
    u32 g;
    int r;
    Lock* l;
    u32 h;
    Node* n;
    h = 0;
    g = 0;
    while (*s) {
        h = *s + h * 37;
        g = *s + g * 31;
        s++;
    }
    r = 0;
    l = LOCK;
    l->lock();
#if TARGET_PC
    ptr32<Node>* b = &lbl_803CB870.b[h % 0x7EB];
#else
    Node** b = &lbl_803CB870.b[h % 0x7EB];
#endif
    Node* first = *b;
    for (n = first; n != 0; n = n->next) {
        if (g == n->hash) {
            if (first == n) {
                *b = n->next;
                r = 1;
            } else {
                Node* q = first;
                while (q->next != n) {
                    q = q->next;
                }
                q->next = n->next;
                r = 1;
            }
            n->name = 0;
            LOCK->lock();
            fn_8030EC2C(lbl_803CB870.heap, n);
            lbl_803CB870.n--;
            LOCK->unlock();
            break;
        }
    }
    l->unlock();
    return r;
}
#pragma pop
}
