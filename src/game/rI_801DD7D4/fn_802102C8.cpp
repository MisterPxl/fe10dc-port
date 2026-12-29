#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern char lbl_803711E8[];
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void talkWindowResetForMessage(void*);
void soundSfxStart(const char*, f32);
void nodeUnblock(void*);

#if TARGET_PC
typedef struct P64 {
    u8 pad[0x3c];
    FE10_P32(void) x3c;
    u8 pad40[4];
    FE10_P32(void) x44;
    u8 pad48[8];
    FE10_P32(void) x50;
    u8 pad54[8];
    FE10_P32(void) x5c;
    u8 pad60[0x78 - 0x60];
    FE10_P32(const char) x78;
} P64;
#else
typedef struct P64 {
    u8 pad[0x3c];
    void* x3c;
    u8 pad40[4];
    void* x44;
    u8 pad48[8];
    void* x50;
    u8 pad54[8];
    void* x5c;
    u8 pad60[0x78 - 0x60];
    const char* x78;
} P64;
#endif
#if TARGET_PC
typedef struct Proc { u8 pad[0x5e]; u8 x5e; u8 pad5f[5]; FE10_P32(P64) x64; } Proc;
#else
typedef struct Proc { u8 pad[0x5e]; u8 x5e; u8 pad5f[5]; P64* x64; } Proc;
#endif
#if TARGET_PC
typedef struct LM { u8 pad[0x64]; FE10_P32(const char) x64; } LM;
#else
typedef struct LM { u8 pad[0x64]; const char* x64; } LM;
#endif
extern char lbl_803CAB38[];
u8* gameDataSettingsPtr(void*);
#if TARGET_PC
FE10_PROTO void unitListWindowCursorToEntry(void*, p32arg);
#else
void unitListWindowCursorToEntry(void*, int);
#endif
#if TARGET_PC
FE10_PROTO p32ret unitListWindowEntryAtCursor(void*);
#else
int unitListWindowEntryAtCursor(void*);
#endif
void procScriptGotoState(void*, int);
void listDrawRows(void*);
void* partnerListWindowDtor(void*, int);

void shopItemMaxAckSecond(Proc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 3, 0));
        talkWindowResetForMessage(o->x64->x44);
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

void shopRosterRefreshAckSecond(Proc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 3, 0));
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

void shopWarehouseFullAckSecond(Proc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, 3, 0));
        talkWindowResetForMessage(o->x64->x50);
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

void shopCapacityFullAckSecond(Proc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        talkWindowResetForMessage(o->x64->x5c);
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        {
            const char* s = o->x64->x78;
            LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
            if (p != NULL) {
                p->x64 = s;
            }
        }
        nodeUnblock(o);
    }
}

void shopJumpToSavedLabelSecond(Proc* o) { procScriptGotoState(o, o->x5e); }

#if TARGET_PC
class Lst {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); }
};
#else
class Lst {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34(int);
};
#endif

void shopReturnFromUnitInfoSecond(Proc* o) {
    void* a = uiTaskWindowFindById(o, 3, 0);
    Lst* b = (Lst*)uiTaskWindowFindById(o, 4, 0);
    unitListWindowCursorToEntry(a, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + 0x24));
    b->v34(unitListWindowEntryAtCursor(a));
}

void shopReturnFromUnitListSecond(Proc* o) {
    void* a = uiTaskWindowFindById(o, 3, 0);
    Lst* b = (Lst*)uiTaskWindowFindById(o, 4, 0);
    unitListWindowCursorToEntry(a, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + 0x28));
    b->v34(unitListWindowEntryAtCursor(a));
    procScriptGotoState(o, o->x5e);
}

void shopSayThanksSecond(Proc* o) {
    talkWindowResetForMessage(o->x64->x3c);
    {
        const char* s = o->x64->x78;
        LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
        if (p != NULL) {
            p->x64 = s;
        }
    }
}

void shopWaitAckSecond(void* o) {
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        soundSfxStart(lbl_803711E8 + 0xb5, 0.0f);
        nodeUnblock(o);
    }
}

void procBaseWeaponShopDraw(void* o) { listDrawRows(o); }

void shopStockListInit(RList* l) {
    LNode* e = (LNode*)&l->prev;
    l->size = 0;
    l->next = e;
    l->prev = e;
}

void shopRowListInit(RList* l) {
    LNode* e = (LNode*)&l->prev;
    l->size = 0;
    l->next = e;
    l->prev = e;
}

static inline void listClr(RList* l) {
    LNode* p = l->next;
    LNode* e = (LNode*)&l->prev;
    if (p != e) {
        LNode* last = e->prev;
        p->prev->next = last->next;
        last->next->prev = p->prev;
        while (p != e) {
            LNode* t = p;
            p = p->next;
            fn_80079210(t);
            l->size--;
        }
    }
}

void shopRowListClear(RList* l) { listClr(l); }
void shopRowListClearSecond(RList* l) { listClr(l); }

}
