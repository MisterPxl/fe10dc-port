#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {
extern u32 lbl_803CA870[];
extern char lbl_8036F03C[];
extern char lbl_804CA990[8];
extern char lbl_8041EB20[];
extern char lbl_8038E008[];
extern char lbl_8038D690[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
#if TARGET_PC
FE10_PROTO s8 unitEquippedWeaponIndex(p32arg);
FE10_PROTO void unitEquipWeapon(p32arg, int);
#else
s8 unitEquippedWeaponIndex(u32);
void unitEquipWeapon(u32, int);
#endif
#if TARGET_PC
FE10_PROTO void unitAnimRecordStartByName(p32arg, char*, int, int, int);
#else
void unitAnimRecordStartByName(u32, char*, int, int, int);
#endif
void unitPanelModelAttach(void*, void*);
int unitItemListNextSlot(void*, int);
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void* uiTaskWindowFindById(void*, int, int);
void uiTaskWindowRemove(void*, void*, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void unitItemListCompact(void*);
u32* itemSlotAttrsPtr(void*);
void* convoyListForCurrentArmy(void);
s16 itemListFirstEmptySlot(void*);
int itemListAddItem(void*, void*);
void itemSlotClear(void*);
void spriteCreateActive(void*, void*);
void procChildCountDec(void*);
void menuNodeRebuildRows(void*);
void nodeHoldParent(void*);
int helpWindowIsOpen(void*);
void helpWindowShowText(void*, void*, f32, f32);
void soundSfxStart(const char*, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
void cursorArrowBounceDraw(int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
int textLineHeightScaled(int, f32);
int textWidthEscaped(const char*, f32, int);
int textHeightMeasureEscaped(const char*, f32, int);

typedef struct Pt { s16 x, y; } Pt;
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
#if TARGET_PC
typedef struct LMH { u8 pad[0x4c]; u8 x4c; u8 p4d; u8 x4e; u8 p4f; s16 x50; u8 p52[0x64 - 0x52]; FE10_P32(const char) x64; u8 x68; } LMH;
#else
typedef struct LMH { u8 pad[0x4c]; u8 x4c; u8 p4d; u8 x4e; u8 p4f; s16 x50; u8 p52[0x64 - 0x52]; const char* x64; u8 x68; } LMH;
#endif
typedef struct S54 { u8 pad[0x51]; u8 x51; } S54;
typedef struct Q58 { u8 pad[0x40]; int x40, x44; } Q58;
#if TARGET_PC
typedef struct Sub { u8 pad[0x40]; FE10_P32(void) x40; } Sub;
#else
typedef struct Sub { u8 pad[0x40]; void* x40; } Sub;
#endif
typedef struct W { u8 pad[0xa]; s16 xa, xc; } W;
#if TARGET_PC
typedef struct Proc {
    u8 pad[0x40];
    FE10_P32(W) x40;
    FE10_P32(Sub) x44;
    u8 p48[4];
    FE10_P32(LMH) x4c;
    u8 p50[4];
    FE10_P32(S54) x54;
    FE10_P32(Q58) x58;
    FE10_P32(void) x5c;
} Proc;
#else
typedef struct Proc {
    u8 pad[0x40];
    W* x40;
    Sub* x44;
    u8 p48[4];
    LMH* x4c;
    u8 p50[4];
    S54* x54;
    Q58* x58;
    void* x5c;
} Proc;
#endif
#if TARGET_PC
typedef struct Proc2 {
    u8 pad[0x40];
    FE10_P32(W) x40;
    FE10_P32(Sub) x44;
    u8 p48[4];
    FE10_P32(LMH) x4c;
    u8 p50[4];
    FE10_P32(RO) x54;
    FE10_P32(RO) x58;
} Proc2;
#else
typedef struct Proc2 {
    u8 pad[0x40];
    W* x40;
    Sub* x44;
    u8 p48[4];
    LMH* x4c;
    u8 p50[4];
    RO* x54;
    RO* x58;
} Proc2;
#endif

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
}
static inline void resetQ(Q58* q, int z) {
    q->x40 = z;
    q->x44 = z;
    if (z == 0) {
        q->x40 = z;
    }
}



#define RELM(f) if (o->f != NULL) { RO* r = o->f; if (--r->rc == 0) { if (r != NULL) { r->destroy(1); } } o->f = NULL; }
static inline void mvB(Proc2* o, W* const& w, s16 x, s16 y, int f) {
    Pt p;
    p.x = x;
    p.y = y;
    uiSlideTaskCreateModeC(o, w, &p, f);
}
void convoyScreenClose(Proc2* o) {
    LMH* m = o->x4c;
    W* w;
    m->x68 = 1;
    m->x4e = 0;
    w = o->x40;
    uiSlideTaskInsertEntry(o, w);
    {
        Pt p;
        p.x = w->xa;
        p.y = 0x1c;
        uiSlideTaskCreateModeB(o, w, &p, 0);
    }
    {
        s16 y = ((W*)o->x54)->xc;
        Pt p;
        p.x = 0x189;
        p.y = y;
        uiSlideTaskCreateModeC(o, o->x54, &p, 1);
    }
    RELM(x54)
    uiTaskWindowRemove(o, uiTaskWindowFindById(o, 0x10a, 0), 0);
    {
        s16 y = ((W*)o->x58)->xc;
        Pt p;
        p.x = 0x197;
        p.y = y;
        uiSlideTaskCreateModeC(o, o->x58, &p, 0);
    }
    RELM(x58)
}

#if TARGET_PC
typedef struct It { u32 a; u8 x4; u8 q:2; u8 b:1; u8 p:5; u8 p6[0x22]; } It;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct It { u32 a; u8 x4; u8 p:5; u8 b:1; u8 q:2; u8 p6[0x22]; } It;
#endif
#pragma use_lmw_stmw on
void outfitConvoyStoreCarriedItems(Proc* o) {
    int t;
    It* it;
    LMH* m;
    int i = 0;
#if TARGET_PC
    u8* st = (u8*)fe10_p32(lbl_803CA870[0]);
#else
    u8* st = (u8*)lbl_803CA870[0];
#endif
    m = o->x4c;
    it = (It*)(st + 0x1bc);
    do {
        if (it->a != 0 && !(itemSlotAttrsPtr(it)[1] & 4)) {
            t = 1;
            if ((itemSlotAttrsPtr(it)[0] & 0x1000000) == 0 && it->b == 0) {
                t = 0;
            }
            if (t == 0) {
                if (itemListFirstEmptySlot(convoyListForCurrentArmy()) < 0) {
                    break;
                }
                if (itemListAddItem(convoyListForCurrentArmy(), it)) {
                    itemSlotClear(it);
                }
            }
        }
        i++;
        it++;
    } while (i < 7);
    unitItemListCompact(m);
    m->x50 = unitItemListNextSlot(m, 0);
    lbl_803CA870[1] = 0;
    spriteCreateActive(lbl_8038D690, o);
}
#pragma use_lmw_stmw off

typedef struct P5C { u8 pad[0xa6]; s8 xa6; } P5C;

#if TARGET_PC
class VE {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } const char* v0C() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x0C); } void* v10() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10); }
    int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); }
    int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); }
    void v44(void* a0, void* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44, a0, a1); }
    void v48(void* a0, void* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48, a0, a1); }
};
#else
class VE {
public:
    virtual int v08(); virtual const char* v0C(); virtual void* v10();
    virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C();
    virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40();
    virtual void v44(void*, void*);
    virtual void v48(void*, void*);
};
#endif
#if TARGET_PC
typedef struct Ent { u8 pad[0x30]; s16 x, y; FE10_P32(VE) x34; } Ent;
#else
typedef struct Ent { u8 pad[0x30]; s16 x, y; VE* x34; } Ent;
#endif
Ent* nodeTableAt(int);
#if TARGET_PC
typedef struct LL {
    u8 pad[0x2d];
    u8 x2d;
    u8 x2e;
    u8 p2f;
    s16 x30, x32;
    u8 p34[4];
    s16 x38, x3a;
    FE10_P32(VO4) x3c;
    u8 ids[0x64];
    s8 xa4;
    u8 pada5;
    s8 xa6;
    s8 xa7;
} LL;
#else
typedef struct LL {
    u8 pad[0x2d];
    u8 x2d;
    u8 x2e;
    u8 p2f;
    s16 x30, x32;
    u8 p34[4];
    s16 x38, x3a;
    VO4* x3c;
    u8 ids[0x64];
    s8 xa4;
    u8 pada5;
    s8 xa6;
    s8 xa7;
} LL;
#endif
void menuHorizontalCursorStep(void* o, LL* l) {
    int k;
    if (inputBlocked()) {
        return;
    }
    k = lbl_804CB5B8->v48();
    l->xa7 = l->xa6;
    if (l->xa6 != 0 && (k & 0x100001)) {
        l->xa6--;
    }
    if (l->xa6 != l->xa4 - 1 && (k & 0x200002)) {
        l->xa6++;
    }
    if (l->xa6 != l->xa7 && helpWindowIsOpen(lbl_8041EB20)) {
        Ent* e1 = nodeTableAt(l->ids[l->xa6]);
        f32 x = l->x30 + e1->x;
        Ent* e2 = nodeTableAt(l->ids[l->xa6]);
        f32 y = l->x32 + e2->y;
        void* s = nodeTableAt(l->ids[l->xa6])->x34->v10();
        if (s != NULL) {
            helpWindowShowText(lbl_8041EB20, s, x, y);
        }
    }
    if (l->xa6 != l->xa7) {
        Ent* e = nodeTableAt(l->ids[l->xa7]);
        e->x34->v48(l, e);
        e = nodeTableAt(l->ids[l->xa6]);
        e->x34->v44(l, e);
        soundSfxStart(lbl_8038E008, 0.0f);
    }
}

static inline BOOL cfT(LL* c) { return c->x2d != 0 || c->x2e != 0; }
static inline int cfA(LL* c) { return c->x2d == 0 && c->x2e == 0; }
void outfitConvoyMenuDrawCursor(VO4* o, LL* l) {
    Ent* e = nodeTableAt(l->ids[l->xa6]);
    s16 x = e->x;
    s16 y = e->y;
    int hw;
    int w2;
    s16 h;
    hw = (s16)textWidthEscaped(e->x34->v0C(), 1.0f, -1) >> 1;
    x -= hw;
    y += (0x20 - textHeightMeasureEscaped(e->x34->v0C(), 1.0f, -1)) >> 1;
    if (l->x38 < 0 || l->x3a < 0) {
        l->x38 = x;
        l->x3a = y;
    } else {
        l->x38 = (l->x38 + x) / 2;
        l->x3a = (l->x3a + y) / 2;
    }
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    {
        BOOL b = cfT(l);
        int a = 0x40;
        if (!b) {
            a = 0x80;
        }
        gfxSetRgbScale(a);
    }
    gfxStateEnd();
    cursorArrowBounceDraw(l->x38, l->x3a, cfA(l));
    w2 = o->v58();
    h = textLineHeightScaled(-1, 1.0f);
    gfxStateBegin();
    gfxDepthAdd(1.5f);
    gfxStateEnd();
    captionLabelDraw(l->x38 + hw, l->x3a + (h >> 1), (s16)w2, 0x17, 0x19, 0x4c, cfA(l));
    gfxStateBegin();
    gfxDepthAdd(-1.5f);
    gfxStateEnd();
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

}
