#include "game/names.h"
/* Round 18, functionally equal (check_regs.py: renamed/regs): residentSymbolAdd. Self-contained: fn_80075AC0.cpp with its exported fn_ bodies removed (originals the function inlines kept as static inline *_inl copies) plus the function. From wip/near.cpp. */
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
void residentDataLink(Hdr* h);
#pragma pop

#pragma push
#pragma use_lmw_stmw on
void residentDataUnlink(Hdr* h);
#pragma pop

Hdr* residentHeaderFind(Hdr* h);

void* residentFileLoadLinked(void* a);

void* residentFileLoadLinkedFlags(void* a, int f);

void residentFileReleaseRef(Hdr* h);

void fileEntryReleaseInternal(void* a);

u32 residentSymbolCount(Hdr* h);

const char* residentSymbolName(Hdr* h, int idx);

void residentSymbolTableInit(void);

u32 stringHash(const char* s);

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

void* residentSymbolFind(const char* s);

void* residentDataFindByName(const char* s);

#pragma push
#pragma use_lmw_stmw on
int residentSymbolRemove(const char* s);
#pragma pop
}

#pragma use_lmw_stmw on
extern "C" {
/* from fn_80075AC0.cpp: 7 of 131 words differ */
void residentSymbolAdd(const char* name, void* data) {
    /*PERM*/
    u32 h;
    Lock* l;
#if TARGET_PC
    ptr32<Node>* b;
#else
    Node** b;
#endif
    Node* q;
    /*ENDPERM*/
    const char* p;
    HK hk;
    h = 0;
    hk.g = 0;
    p = name;
    while (*p) {
        h = *p + h * 37;
        hk.g = *p + hk.g * 31;
        p++;
    }
    l = LOCK;
    l->lock();
    b = &lbl_803CB870.b[h % 0x7EB];
    q = *b;
    if (q == 0) {
        *b = NewNode(name, data);
    } else {
        Node* t = 0;
        while (q != 0) {
            t = q;
            q = q->next;
        }
        t->next = NewNode(name, data);
    }
    l->unlock();
}


}
