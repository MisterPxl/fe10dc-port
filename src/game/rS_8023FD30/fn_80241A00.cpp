#include "game/names.h"
#include "game/rS_8023FD30/types.h"
#if TARGET_PC
class Deletable {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
};
#else
class Deletable {
public:
    virtual void destroy(int);
};
#endif
#if TARGET_PC
struct LNode {
    FE10_P32(LNode) prev;
    FE10_P32(LNode) next;
    FE10_P32(Deletable) val;
};
#else
struct LNode {
    LNode* prev;
    LNode* next;
    Deletable* val;
};
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct ListW {
    FE10_P32(void) vt;
    u8 pad04[0x6C - 4];
    s32 count;
    FE10_P32(LNode) anchor;
    FE10_P32(LNode) first;
};
#else
struct ListW {
    void* vt;
    u8 pad04[0x6C - 4];
    s32 count;
    LNode* anchor;
    LNode* first;
};
#endif
#if TARGET_PC
class TalkItem {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    int kind;
    struct Info_t { u8 pad[4]; FE10_P32(void) a; FE10_P32(void) b; };
    FE10_P32(Info_t) info;
};
#else
class TalkItem {
public:
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    int kind;
    struct { u8 pad[4]; void* a; void* b; }* info;
};
#endif
extern "C" {
extern char lbl_803728A8[];
extern char lbl_80390EF4[];
void fn_80079210(void*);
void uiListWindowDtor(void*, s32);
void* uiTaskWindowFindById(void*, s32, s32);
TalkItem* conversationListSelectedEntry(void*);
BOOL sallyProcIsRunning(void);
BOOL reinforceProcIsRunning(void);
void basesBackdropHold(void*);
void* rectNodeFindByName(const char*);
void procHoldCountInc(void* proc);
void uiWindowsDrawLockInc(void);
void* personRecordByName(void*);
void talkNodePairOpen(void*, void*, s32, void*);
#if TARGET_PC
FE10_PROTO ptr32<void> mapVisualizeHoldCountGet(void);
#else
void* mapVisualizeHoldCountGet(void);
#endif
BOOL mapVisualizeIsUnheld(void);
void mapVisualizeHoldCountSet(s32);
void mapVisualizeHoldRaise(void);
#if TARGET_PC
FE10_PROTO void conversationNodeSpawn(ptr32<const void>, void*);
#else
void conversationNodeSpawn(void*, void*);
#endif

ListW* conversationListDtor(ListW* w, s32 del) {
    if (w) {
        w->vt = lbl_80390EF4;
        while (w->count != 0) {
            Deletable* d = w->anchor->val;
            if (d) {
                d->destroy(1);
            }
            LNode* n = w->anchor;
            n->prev->next = n->next;
            n->next->prev = n->prev;
            fn_80079210(n);
            w->count--;
        }
        if (&w->count) {
            if (&w->count) {
                if (&w->count) {
                    LNode* e = (LNode*)&w->anchor;
                    LNode* p = w->first;
                    if (p != e) {
                        LNode* l = e->prev;
                        p->prev->next = l->next;
                        l->next->prev = p->prev;
                        while (p != e) {
                            LNode* n = p;
                            p = p->next;
                            fn_80079210(n);
                            w->count--;
                        }
                    }
                }
            }
        }
        uiListWindowDtor(w, 0);
        if (del > 0) {
            fn_80079210(w);
        }
    }
    return w;
}
#if TARGET_PC
struct Proc18 { u8 pad[0x18]; FE10_P32(void) v18; u8 pad1C[0x44 - 0x1C]; FE10_P32(void) v44; };
#else
struct Proc18 { u8 pad[0x18]; void* v18; u8 pad1C[0x44 - 0x1C]; void* v44; };
#endif
}
static inline void rel(void* a, void* b, void* self) {
    talkNodePairOpen(personRecordByName(a), personRecordByName(b), 3, self);
}
extern "C" {
void conversationTalkBegin(Proc18* self) {
    TalkItem* t = conversationListSelectedEntry(uiTaskWindowFindById(self, 0x81, 0));
    if (sallyProcIsRunning() == 0 && reinforceProcIsRunning() == 0) {
        basesBackdropHold(self->v18);
    } else {
        void* proc = rectNodeFindByName(lbl_803728A8 + 0x7A);
        if (proc) {
            procHoldCountInc(proc);
        }
    }
    uiWindowsDrawLockInc();
    switch (t->kind) {
    case 0: {
        rel(t->info->a, t->info->b, self);
        break;
    }
    case 1:
        self->v44 = mapVisualizeHoldCountGet();
        if (t->v10() == 0 && mapVisualizeIsUnheld() == 0) {
            mapVisualizeHoldCountSet(0);
        } else {
            mapVisualizeHoldRaise();
        }
        conversationNodeSpawn(t->info, self);
        break;
    }
}
}
