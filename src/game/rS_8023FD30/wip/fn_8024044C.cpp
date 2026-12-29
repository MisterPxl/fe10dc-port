#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Talk list window: rebuild from the talk table. */
struct Empty { Empty() {} char c; };
struct MslString {
    union {
        struct { u32 isLong : 1; u32 pad : 31; u32 size; char* data; } l;
        struct { u8 isLong : 1; u8 size : 7; char data[11]; } s;
    };
};
class Deletable { public: virtual void destroy(int); };
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(Deletable) val; };
#else
struct LNode { LNode* prev; LNode* next; Deletable* val; };
#endif
#if TARGET_PC
struct LW {
    u8 pad00[0x56];
    s16 cursor;
    u8 pad58[0x6C - 0x58];
    s32 count;
    FE10_P32(LNode) prev;
    FE10_P32(LNode) next;
};
#else
struct LW {
    u8 pad00[0x56];
    s16 cursor;
    u8 pad58[0x6C - 0x58];
    s32 count;
    LNode* prev;
    LNode* next;
};
#endif
struct TItem { void* vt; int kind; int idx; void* cfg; };
extern "C" {
extern char lbl_80372780[];
extern char lbl_80390F30[];
extern char lbl_803CAB38[];
extern char lbl_80389464[];
extern char __files[];
int fn_80290B48(void*, const char*, ...);
void fn_80291BD0(void);
void fn_80079210(void*);
void* fn_80079150(int);
int conversationNodeCount(void);
int conversationNodeFlagIsSet(int);
int conversationNodeRun(int);
const char** gameDataCurrentChapterRecord(void*);
const char* conversationNodeNameAt(int);
u32 strlen(const char*);
void stringReserveGrow(MslString*, u32);
void stringReplaceRange(MslString*, u32, u32, const char*, const char*, Empty);
void* residentSymbolFind(const char*);
void conversationListScrollToIndex(LW*, int);
}
static inline u32 strSize(MslString* s) {
    return s->l.isLong == 0 ? s->s.size : s->l.size;
}
static inline const char* strData(MslString* s) {
    return s->l.isLong == 0 ? s->s.data : s->l.data;
}
static inline void strInit(MslString* s, const char* const& p, u32& n) {
    n = strlen(p);
    stringReserveGrow(s, n);
    stringReplaceRange(s, 0, 0, p, p + n, Empty());
}
static inline void strApp(MslString* s, const char* const& p, u32& n) {
    n = strSize(s);
    stringReplaceRange(s, n, 0, p, p + strlen(p), Empty());
}
#if TARGET_PC
class Gd {
public:
    FE10_P32(LNode*) list;
    FE10_P32(LNode) node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
#else
class Gd {
public:
    LNode** list;
    LNode* node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
#endif
#if !TARGET_PC
static inline Deletable* newItem(int i, void* c) {
    TItem* it = (TItem*)fn_80079150(0x10);
    if (it) {
        it->kind = 1;
        it->vt = lbl_80390F30;
        it->idx = i;
        it->cfg = c;
    }
    return (Deletable*)it;
}
static inline void pushFront(LW* w, Deletable* const& v) {
#if TARGET_PC
    ptr32<LNode>* e = &w->prev;
#else
    LNode** e = &w->prev;
#endif
    LNode* node = (LNode*)fn_80079150(0xC);
    if (node == NULL) {
        fn_80290B48(__files + 0xa0, lbl_80389464);
        fn_80291BD0();
    }
    {
        Gd g;
        g.list = &w->prev;
        g.node = node;
        {
#if TARGET_PC
            ptr32<Deletable>* p = &g.node->val;
#else
            Deletable** p = &g.node->val;
#endif
            if (p != NULL) *p = v;
        }
        g.node = NULL;
        (*e)->next = node;
        node->prev = *e;
        *e = node;
        node->next = (LNode*)e;
        w->count++;
    }
}
#endif
#if TARGET_PC
/* Host: the talk list window is an rI WF-family object (conversationListBuild, L78 in the host WF layout:
   Wii offsets past 0x3C sit 8 bytes later); its items keep the Wii layout of their methods
   (conversationInfoStarCount..conversationInfoSeenThunk: vt +0, kind +4, idx +8, cfg +0xC, 4-byte vptr); the MSL string
   is only a temporary name, built with snprintf. */
extern "C" {
int snprintf(char*, unsigned long, const char*, ...);
struct LWh { u8 pad00[0x56]; s16 cursor; u8 pad58[0x6C - 0x58]; s32 count; FE10_P32(LNode) prev; FE10_P32(LNode) next; };
struct TItemh { uint32_t vt; int kind; int idx; FE10_P32(void) cfg; };
static inline void delItem(void* d) { fe10_vcall_vt<void>(d, *(uint32_t*)d, 0x08, 1); }
void conversationListRebuild(LW* lw) {
    LWh* w = (LWh*)lw;
    s16 cur = w->cursor;
    while (w->count != 0) {
        LNode* n = w->prev;
        void* d = (void*)n->val;
        if (d) delItem(d);
        n->prev->next = n->next;
        n->next->prev = n->prev;
        fn_80079210(n);
        w->count--;
    }
    int cnt = conversationNodeCount();
    for (int i = 0; i < cnt; i++) {
        if (conversationNodeFlagIsSet(i) != 0 || conversationNodeRun(i) != 0) {
            const char* cid = (const char*)fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38)));   /* ChapterData: big-endian */
            char name[0x80];
            snprintf(name, sizeof name, "%s%s%s%s", lbl_80372780 + 0x2d, cid, lbl_80372780 + 0x3d, conversationNodeNameAt(i));
            void* cfg = residentSymbolFind(name);
            TItemh* it = (TItemh*)fn_80079150(0x10);
            if (it) {
                it->kind = 1;
                FE10_SETVT(it, lbl_80390F30);
                it->idx = i;
                it->cfg = cfg;
            }
            LNode* node = (LNode*)fn_80079150(0xC);
            ptr32<LNode>* e = &w->prev;
            node->val = (Deletable*)it;
            ((LNode*)*e)->next = node;
            node->prev = (LNode*)*e;
            *e = node;
            node->next = (LNode*)e;
            w->count++;
        }
    }
    conversationListScrollToIndex(lw, cur);
}
}
#else
extern "C" {
#pragma use_lmw_stmw on
void conversationListRebuild(LW* w) {
    /*P*/
    int cnt;
    const char* nm2;
    const char* lit2;
    const char** nm;
    s16 cur;
    int i;
    const char* q;
    const char* lit;
    u32 n;
    u32 n2;
    u32 n3;
    u32 n4;
    /*E*/
    cur = w->cursor;
    while (w->count != 0) {
        Deletable* d = w->prev->val;
        if (d) {
            d->destroy(1);
        }
        LNode* n = w->prev;
        n->prev->next = n->next;
        n->next->prev = n->prev;
        fn_80079210(n);
        w->count--;
    }
    cnt = conversationNodeCount();
    for (i = 0; i < cnt; i++) {
        if (conversationNodeFlagIsSet(i) != 0 || conversationNodeRun(i) != 0) {
            nm = gameDataCurrentChapterRecord(lbl_803CAB38);
            q = conversationNodeNameAt(i);
            MslString s;
            lit = lbl_80372780 + 0x2d;
            *(u32*)&s = 0;
            s.l.size = 0; s.l.data = 0;
                        strInit(&s, lit, n);
            nm2 = *nm;
            strApp(&s, nm2, n2);
            lit2 = lbl_80372780 + 0x3d;
            strApp(&s, lit2, n3);
            strApp(&s, q, n4);
            pushFront(w, newItem(i, residentSymbolFind(strData(&s))));
            if (s.l.isLong) {
                fn_80079210(s.l.data);
            }
        }
    }
    conversationListScrollToIndex(w, cur);
}
}
#endif
