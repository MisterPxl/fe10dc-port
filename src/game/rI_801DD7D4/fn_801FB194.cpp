#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

extern u32 lbl_803CA870[];
extern char lbl_803CAB38[];
extern char lbl_8036F03C[];
extern char lbl_8038D254[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4EC;
#else
extern u32 lbl_804CA4EC;
#endif
extern char lbl_804CA990[8];

typedef struct Cls { u32 x0; u32 x4; } Cls;
Cls* itemSlotAttrsPtr(void*);
int unitItemListNextSlot(void*, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void* uiTaskWindowFindById(void*, int, int);
void procChildCountDec(void*);
void menuNodeRebuildRows(void*);
void nodeHoldParent(void*);
void* gameDataSettingsPtr(void*);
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
void unitPanelModelAttach(void*, void*);
void procScriptGotoState(void*, int);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
int unitHoldsTransformItem(void*);
void unitResetTransformGauge(void*);
void muTransformSpawn(void*, void*);
#if TARGET_PC
FE10_PROTO void unitAnimRecordStartByName(p32arg, char*, int, int, int);
#else
void unitAnimRecordStartByName(u32, char*, int, int, int);
#endif
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void* procFindByScript(void*);
void uiWindowTaskInit(void*);

#if TARGET_PC
typedef struct UnitH { u32 x0; u8 x4; u8 q:4; u8 b:1; u8 p:2; u8 h:1; } UnitH;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct UnitH { u32 x0; u8 x4; u8 h:1; u8 p:2; u8 b:1; u8 q:4; } UnitH;
#endif
#if TARGET_PC
class LM4 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); }
};
#else
class LM4 {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(int);
};
#endif
#if TARGET_PC
typedef struct LM {
    u8 pad[0x4c];
    u8 x4c;
    u8 pad4d[3];
    s16 x50;
    u8 pad52[0x64 - 0x52];
    FE10_P32(const char) x64;
    u8 pad68[0x74-0x68];
    FE10_P32(void) x74;
    u32 x78;
} LM;
#else
typedef struct LM {
    u8 pad[0x4c];
    u8 x4c;
    u8 pad4d[3];
    s16 x50;
    u8 pad52[0x64 - 0x52];
    const char* x64;
    u8 pad68[0x74-0x68];
    void* x74;
    u32 x78;
} LM;
#endif
typedef struct P5C { u8 pad[0xa6]; s8 xa6; } P5C;
#if TARGET_PC
typedef struct Sub { u8 pad[0x40]; FE10_P32(void) x40; } Sub;
#else
typedef struct Sub { u8 pad[0x40]; void* x40; } Sub;
#endif
#if TARGET_PC
typedef struct Proc {
    u8 pad[0x18];
    FE10_P32(struct Proc) x18;
    u8 pad1c[0x40-0x1c];
    FE10_P32(void) x40;
    FE10_P32(Sub) x44;
    u8 pad48[4];
    FE10_P32(LM) x4c;
    FE10_P32(LM4) x50;
    u32 x54;
    u32 x58;
    FE10_P32(P5C) x5c;
    u32 x60;
    s8 x64;
    u8 pad65[3];
    FE10_P32(void) x68;
    u8 x6c;
} Proc;
#else
typedef struct Proc {
    u8 pad[0x18];
    struct Proc* x18;
    u8 pad1c[0x40-0x1c];
    void* x40;
    Sub* x44;
    u8 pad48[4];
    LM* x4c;
    LM4* x50;
    u32 x54;
    u32 x58;
    P5C* x5c;
    u32 x60;
    s8 x64;
    u8 pad65[3];
    void* x68;
    u8 x6c;
} Proc;
#endif


static inline void setF(LM* m, void* f, u32 a) {
    m->x74 = f;
    m->x78 = a;
}

void outfitListReset(Proc* o) {
    P5C* u = o->x5c;
    int t;
    procChildCountDec(u);
    t = u->xa6;
    menuNodeRebuildRows(u);
    u->xa6 = t;
    nodeHoldParent(o->x5c);
    {
        LM* m = o->x4c;
        m->x4c = 0;
        m->x74 = NULL;
        m->x78 = 0;
        m->x50 = unitItemListNextSlot(m, 0);
        uiSlideTaskMoveEntryToEnd(o, m);
    }
}

static inline void applySel(Proc* o, void* w) {
    switch (o->x6c) {
    case 0xb:
        o->x50->v34(unitListWindowEntryAtCursor(w));
        break;
    default:
        ((LM4*)o->x4c)->v34(unitListWindowEntryAtCursor(w));
        unitPanelModelAttach(o->x44, (void*)unitListWindowEntryAtCursor(w));
        break;
    }
}

void outfitReturnFromUnitInfo(Proc* o) {
    void* w = o->x40;
    unitListWindowCursorToEntry(w, *(int*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x24));
    applySel(o, w);
}

void outfitReturnFromUnitList(Proc* o) {
    void* w = o->x40;
    unitListWindowCursorToEntry(w, *(int*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28));
    applySel(o, w);
    procScriptGotoState(o, o->x6c);
}

void transformItemCheck(void* o) {
    void* st;
    u8 f = 0;
#if TARGET_PC
    st = fe10_p32(lbl_803CA870[0]);
#else
    st = (void*)lbl_803CA870[0];
#endif
    if (skillTableHasName((u8*)st + 0x12c, lbl_804CA4EC)) {
        f |= 1;
    }
    if (unitHoldsTransformItem(st)) {
        f |= 2;
    }
    switch (f) {
    case 3:
        unitResetTransformGauge(st);
        procScriptGotoState(o, 0x31);
        break;
    case 0: case 1: case 2:
    default:
        muTransformSpawn(st, o);
        break;
    }
}

void transformItemSettleModelStepOutfit(Proc* o) {
    Proc* q = o->x18;
    if (lbl_803CA870[0] != 0) {
        unitAnimRecordStartByName(lbl_803CA870[0], lbl_804CA990, 4, 0, 0);
    }
    if (q->x44 != NULL && q->x44->x40 != NULL) {
        unitPanelModelAttach(q->x44, q->x44->x40);
    }
}
void transformItemSettleModelStepTrade(Proc* o) {
    Proc* q = o->x18;
    if (lbl_803CA870[0] != 0) {
        unitAnimRecordStartByName(lbl_803CA870[0], lbl_804CA990, 4, 0, 0);
    }
    if (q->x44 != NULL && q->x44->x40 != NULL) {
        unitPanelModelAttach(q->x44, q->x44->x40);
    }
}

static inline Proc* mkP(void* parent) {
    Proc* p;
    if (parent != NULL) {
        p = (Proc*)spriteCreateActive(lbl_8038D254, parent);
    } else {
        p = (Proc*)procCreate(lbl_8038D254, parent);
    }
    if (p != NULL) {
        uiWindowTaskInit(p);
        p->x40 = NULL;
        p->x44 = NULL;
        *(u32*)&p->pad48 = 0;
        p->x4c = NULL;
        p->x50 = NULL;
        p->x54 = 0;
        p->x58 = 0;
        p->x5c = NULL;
        p->x60 = 0;
        p->x64 = -1;
        p->x68 = NULL;
    }
    return p;
}

Proc* procBaseOutfitSpawn(void* parent) {
    return mkP(parent);
}

void outfitModelRestore(void) {
    Proc* p = (Proc*)procFindByScript(lbl_8038D254);
    if (p != NULL) {
        Sub* s = p->x44;
        void* a = p->x68;
        if (s != NULL) {
            unitPanelModelAttach(s, a);
        }
        p->x68 = NULL;
    }
}

Proc* procBaseOutfitSpawnAt(void* parent) {
    Proc* p = mkP(parent);
    p->x64 = 6;
    procScriptGotoState(p, 0x1d);
    return p;
}


extern void* lbl_804CB5B8;
extern char lbl_8041EB20[];
void* unitItemListSelectedSlot(void*);
void uiTaskWindowUpdateFirst(void*);
int helpWindowIsOpen(void*);
void helpWindowShowItem(void*, void*, f32, f32);
void helpWindowClose(void*);
void helpWindowOpenForItem(void*, void*, void*, f32, f32);
void* askWindowBuildWide(const char*);
void menuNodeCreate(void*, void*, int);
void nodeUnblock(void*);
void soundSfxStart(const char*, f32);
#if TARGET_PC
FE10_PROTO s8 unitEquippedWeaponIndex(p32arg);
FE10_PROTO void unitEquipWeapon(p32arg, int);
#else
s8 unitEquippedWeaponIndex(u32);
void unitEquipWeapon(u32, int);
#endif
void actionStateSet(void*, int);
void procChildCountInc(void*);
void itemSlotClear(void*);
void unitItemListCompact(void*);
int unitItemListPrevSlot(void*, int);
extern char lbl_8038D668[];
void uiWindowTaskDestroy(void*, int);

typedef struct RS { u32 x0; u32 x4; u32 x8; u8 xc; u8 xd; u8 xe; } RS;

#pragma use_lmw_stmw on
void dropItemConfirmAnswer(Proc* o) {
    #define s ((RS*)lbl_803CA870)
    switch (s->xc) {
    case 0x81: {
        UnitH* u;
        LM* m = o->x4c;
        u = (UnitH*)unitItemListSelectedSlot(m);
        if (u != NULL) {
            s->x4 = lbl_803CA870[0];
            actionStateSet(s, 5);
            s->xe = m->x50;
#if TARGET_PC
            if (u->h && (itemSlotAttrsPtr(u)->x0 & 0x100) && (*(u32*)((u8*)fe10_p32(lbl_803CA870[0]) + 0x10c) & 0x800000))
#else
            if (u->h && (itemSlotAttrsPtr(u)->x0 & 0x100) && (*(u32*)((u8*)lbl_803CA870[0] + 0x10c) & 0x800000))
#endif
            {
                u->h = 0;
                spriteCreateActive(lbl_8038D668, o);
            }
            itemSlotClear(u);
        }
        break;
    }
    case 0x80:
        procScriptGotoState(o, 0x2b);
        break;
    }
    {
        const char* s2 = lbl_8036F03C + 0x252;
        LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
        if (p != NULL) {
            p->x64 = s2;
        }
    }
}

#pragma use_lmw_stmw off
static inline void closeList(Proc* o) {
    if (unitEquippedWeaponIndex(lbl_803CA870[0]) < 0) {
        unitEquipWeapon(lbl_803CA870[0], -1);
    }
    if (lbl_803CA870[0] != 0) {
        unitAnimRecordStartByName(lbl_803CA870[0], lbl_804CA990, 4, 0, 0);
    }
    if (o->x44 != NULL && o->x44->x40 != NULL) {
        unitPanelModelAttach(o->x44, o->x44->x40);
    }
    procScriptGotoState(o, 0x2c);
}

void dropItemListReseat(Proc* o) {
    s16 cur;
    LM* m;
    int r;
    m = o->x4c;
    cur = m->x50;
    unitItemListCompact(m);
    r = unitItemListPrevSlot(m, cur);
    if ((s16)r < 0) {
        r = unitItemListNextSlot(m, cur);
    }
    if ((s16)r >= 0) {
        m->x50 = r;
        procScriptGotoState(o, 0x2b);
    } else {
        closeList(o);
    }
}

#if TARGET_PC
class RO {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    int rc;
};
#else
class RO {
public:
    virtual void destroy(int);
    int rc;
};
#endif
static inline void rel(RO* p) {
    if (--p->rc == 0) {
        if (p != NULL) {
            p->destroy(1);
        }
    }
}
#define REL(f) if (o->f != NULL) { rel(o->f); o->f = NULL; }
#if TARGET_PC
typedef struct PR { u8 pad[0x40]; FE10_P32(RO) x40; FE10_P32(RO) x44; FE10_P32(RO) x48; FE10_P32(RO) x4c; FE10_P32(RO) x50; FE10_P32(RO) x54; FE10_P32(RO) x58; } PR;
#else
typedef struct PR { u8 pad[0x40]; RO* x40; RO* x44; RO* x48; RO* x4c; RO* x50; RO* x54; RO* x58; } PR;
#endif
void procBaseOutfitDtor(PR* o) {
    if (o != NULL) {
        REL(x40)
        REL(x44)
        REL(x48)
        REL(x4c)
        REL(x50)
        REL(x54)
        REL(x58)
        uiWindowTaskDestroy(o, 0);
    }
}


#undef s
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC
class WV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); }
};
#else
class WV {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30();
};
#endif
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt wpos(WV* a) { u32 r = a->v30(); Pt p0; p0.x = (s16)r; p0.y = (s16)(r >> 16); return p0; }
#else
static inline Pt wpos(WV* a) { u32 r = a->v30(); Pt p0; p0.x = r >> 16; p0.y = r; return p0; }
#endif
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
typedef struct K24 { u8 pad[0x24]; u8 x24; } K24;
static inline void setHelp(void* o, const char* const& s) {
    LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) {
        p->x64 = s;
    }
}
void dropItemListRun(Proc* o) {
    LM* m = o->x4c;
    UnitH* cur = (UnitH*)unitItemListSelectedSlot(m);
    u32 k;
    uiTaskWindowUpdateFirst(o);
    if (cur != unitItemListSelectedSlot(m)) {
        cur = (UnitH*)unitItemListSelectedSlot(m);
        if (helpWindowIsOpen(lbl_8041EB20)) {
            if (cur != NULL) {
                Pt p = wpos((WV*)m);
                helpWindowShowItem(lbl_8041EB20, cur, p.x, p.y);
            } else {
                helpWindowClose(lbl_8041EB20);
            }
        }
    }
    if (inputBlocked()) {
        return;
    }
    k = ((VO0N*)lbl_804CB5B8)->v48();
    if ((k & 0x400) && cur != NULL && !helpWindowIsOpen(lbl_8041EB20)) {
        int t = 1;
        if ((itemSlotAttrsPtr(cur)->x0 & 0x20000) == 0 && cur->b == 0) {
            t = 0;
        }
        if (t != 0 || (itemSlotAttrsPtr(cur)->x4 & 4)) {
            Pt p = wpos((WV*)m);
            procBasePopupHelpSpawn(lbl_8036F03C + 0x26b, o, p.x, p.y);
        } else {
            K24* w = (K24*)askWindowBuildWide(lbl_8036F03C + 0x278);
            w->x24 = 1;
            menuNodeCreate(w, o, 0);
            setHelp(o, lbl_8036F03C + 0x1a8);
            nodeUnblock(o);
            soundSfxStart(lbl_8036F03C + 0x2b, 0.0f);
        }
    } else if ((k & 0x2000) && !helpWindowIsOpen(lbl_8041EB20) && cur != NULL) {
        Pt p = wpos((WV*)m);
        helpWindowOpenForItem(lbl_8041EB20, o, cur, p.x, p.y);
        *(u32*)lbl_8041EB20 |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(lbl_8041EB20)) {
        helpWindowClose(lbl_8041EB20);
    } else if ((k & 0x800) && !helpWindowIsOpen(lbl_8041EB20)) {
        closeList(o);
        soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
    }
}

}
