#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {
extern char lbl_8036FBC0[];
extern char lbl_803CAB38[];
extern u32 lbl_803CA870[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern char lbl_8041EB20[];
extern char lbl_8038FA38[];
extern char lbl_8038E1D0[];
extern char lbl_8038C294[];
extern u32 lbl_804CB878;
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4EC;
#else
extern u32 lbl_804CA4EC;
#endif
int textLineHeightScaled(int, f32);
int textWidthEscaped(const char*, f32, int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void uiTextDrawColour(int, int, int, const char*, ...);
void* fn_80079150(int);
void shopListWindowCtor(void*, int, int, int, int, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
int helpWindowIsOpen(void*);
void sellShopListSlideIn(void*);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void soundSfxStart(const char*, f32);
#if TARGET_PC
FE10_PROTO void talkWindowResetForMessage(p32arg);
#else
void talkWindowResetForMessage(int);
#endif
void uiWindowTaskDestroy(void*, int);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
int unitHoldsTransformItem(void*);
void unitResetTransformGauge(void*);
void muTransformSpawn(void*, void*);
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void uiWindowTaskInit(void*);
u8 shopPersonLookupSell(void);
#if TARGET_PC
FE10_PROTO void shopItemOwnedCheck(ptr32<const void>);
#else
void shopItemOwnedCheck(void* p);
#endif
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
int itemListOccupiedCount(void*);
int unitCountItems(void*);
typedef struct K { u8 pad[8]; s16 x8, xa; u8 pad_c[0x24 - 0xc]; u8 x24; } K;
K* messageWindowBuildYesNo(const char*, const char*);
void menuNodeCreate(void*, void*, int);
typedef struct Pt { s16 x, y; } Pt;
#if TARGET_PC
typedef struct LMH { u8 pad[0x64]; FE10_P32(const char) x64; } LMH;
#else
typedef struct LMH { u8 pad[0x64]; const char* x64; } LMH;
#endif
#define setHelp(o, e) { \
    const char* s = e; \
    LMH* p = (LMH*)uiTaskWindowFindById(o, -0x1000, 0); \
    if (p != NULL) { \
        p->x64 = s; \
    } \
}
#if TARGET_PC
typedef struct Msg { u8 pad[0x18]; int x18; u8 pad1c[0x2c - 0x1c]; FE10_P32(const char) x2c; u8 pad30[0x3c - 0x30]; FE10_P32(const char) x3c; } Msg;
#else
typedef struct Msg { u8 pad[0x18]; int x18; u8 pad1c[0x2c - 0x1c]; const char* x2c; u8 pad30[0x3c - 0x30]; const char* x3c; } Msg;
#endif
#if TARGET_PC
typedef struct Sc { u8 pad[0x40]; FE10_P32(void) x40; u8 pad44[4]; FE10_P32(Msg) x48; } Sc;
#else
typedef struct Sc { u8 pad[0x40]; void* x40; u8 pad44[4]; Msg* x48; } Sc;
#endif

#if TARGET_PC
typedef struct WL { u8 pad[0x1e]; s16 x1e, x20; u8 pad22[0x38 - 0x22]; u32 x38; u8 pad3c[4]; FE10_P32(const char) x40; FE10_P32(const char) x44; } WL;
#else
typedef struct WL { u8 pad[0x1e]; s16 x1e, x20; u8 pad22[0x38 - 0x22]; u32 x38; u8 pad3c[4]; const char* x40; const char* x44; } WL;
#endif
void shopTextPanelDrawContent(WL* o) {
    const char* s;
    int x;
    int y;
    ((VO0N*)o)->v18();
    {
        int h = textLineHeightScaled(-1, 1.0f);
        h = 0x1c - h;
        y = ((h + 0x12) >> 1) + o->x20;
        x = o->x1e + 0x67;
    }
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->x38 | 3));
    gfxStateEnd();
    s = o->x40;
    if (s != NULL) {
        uiTextDrawColour((s16)(x - ((s16)textWidthEscaped(s, 1.0f, -1) >> 1)), (s16)y, 0x1f, s);
    }
    s = o->x44;
    if (s != NULL) {
        uiTextDrawColour((s16)(x - ((s16)textWidthEscaped(s, 1.0f, -1) >> 1)), (s16)(y + 0x1c), 0x1f, s);
    }
}

/* list dtor helpers */
static inline void listFree2(RList* l) {
    if (l != NULL) {
        if (l != NULL) {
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
    }
}
void* outfitScrollListNodesFreeDtor(RList* l, int del) {
    if (l != NULL) {
        listFree2(l);
        if (del > 0) {
            fn_80079210(l);
        }
    }
    return l;
}
void outfitScrollListClear(RList* l) {
    LNode* e = (LNode*)&l->prev;
    LNode* p = l->next;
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
void sellShopRowListClear(RList* l) {
    LNode* e = (LNode*)&l->prev;
    LNode* p = l->next;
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

typedef struct WH { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad1a[4]; s16 x1e, x20; u8 pad22[0x54 - 0x22]; s16 x54, x56; } WH;
static inline s16 wW(WH* w) { return w->xe - w->xa; }
static inline s16 wH(WH* w) { return w->x10 - w->xc; }
static inline void setI(WH* w, s16 a, s16 b, s16 c, s16 d) { w->x12 = a; w->x14 = b; w->x16 = c; w->x18 = d; }
static inline void setI3(WH* w, int a, int b, int c, s16 d) { w->x12 = a; w->x14 = b; w->x16 = c; w->x18 = d; }
void shopItemSlotPanelLayout(WH* o) {
    setI3(o, 0, 4, wW(o), wH(o) - 4);
    o->x1e = 0;
    o->x20 = 0;
}

void shopRowsWindowLayout(WH* o) {
    setI(o, 4, 4, wW(o) - 4, wH(o) - 4);
    o->x1e = 0x12;
    o->x20 = 9;
    o->x54 = 0x20;
    o->x56 = 6;
}

static inline void setI2(WH* w, int a, int b, int c, int d) { w->x12 = a; w->x14 = b; w->x16 = c; w->x18 = d; }
void shopTextPanelLayout(WH* o) {
    setI2(o, 0, 0, wW(o), wH(o));
    o->x1e = 0;
    o->x20 = 0;
}
#define RINIT(fn) void fn(WH* o) { setI2(o, 0, 0, wW(o), wH(o)); o->x1e = 0; o->x20 = 0; }
RINIT(convoyCaptionPanelLayout)
RINIT(shopCostPanelLayout)
RINIT(shopHavePanelLayout)
void uiLabelWindowLayout(WH* o) {
    setI2(o, 0x20, 0, wW(o), wH(o));
    o->x1e = 0;
    o->x20 = 0;
}
void uiTextLineWindowLayout(WH* o) {
    setI2(o, 0, 0, wW(o), wH(o));
    o->x1e = 0x18;
    o->x20 = 4;
}
typedef struct WH2 { WH w; u8 p58[0x50 - 0x58 + 8]; } WH2;
#if TARGET_PC
typedef struct WD { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad1a[4]; s16 x1e, x20; u8 pad22[0x50 - 0x22]; FE10_P32(VO0N) x50vt; u8 p54[0x5e - 0x54]; s16 x5e, x60, x62; u8 p64[0x86 - 0x64]; s16 x86, x88, x8a; } WD;
#else
typedef struct WD { u8 pad[0xa]; s16 xa, xc, xe, x10, x12, x14, x16, x18; u8 pad1a[4]; s16 x1e, x20; u8 pad22[0x50 - 0x22]; VO0N* x50vt; u8 p54[0x5e - 0x54]; s16 x5e, x60, x62; u8 p64[0x86 - 0x64]; s16 x86, x88, x8a; } WD;
#endif
void shopCountPanelLayout(WD* o) {
    s16 w;
    int z = 0;
    setI((WH*)o, z, 4, wW((WH*)o), wH((WH*)o) - 4);
    w = o->x16 - 0x21;
    o->x1e = z;
    o->x20 = z;
    {
        int t = ((VO0N*)&o->x50vt)->v24();
        o->x5e = w;
        o->x60 = -t;
        o->x62 = z;
        o->x86 = w;
        o->x88 = t + (s16)(o->x18 - o->x14);
        o->x8a = z;
    }
}

void sellShopSellChoiceOpen(Sc* o) {
    const char* base = lbl_8036FBC0;
    K* w = messageWindowBuildYesNo(base + 0x44, base + 0x4d);
    w->x8 = 0x180;
    w->xa = 0x1b;
    w->x24 = 1;
    menuNodeCreate(w, o, 0);
    setHelp(o, o->x48->x2c);
}

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct LW { FE10_P32(void) vt; int rc; s16 x8; s16 xa, xc; u8 pad[0x28 - 0xe]; s16 x28; u8 pad2a[0x70 - 0x2a]; int x70; } LW;
#else
typedef struct LW { void* vt; int rc; s16 x8; s16 xa, xc; u8 pad[0x28 - 0xe]; s16 x28; u8 pad2a[0x70 - 0x2a]; int x70; } LW;
#endif
#if TARGET_PC
class VW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); }
};
#else
class VW {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(int);
};
#endif
void sellShopDetailWindowOpen(Sc* o) {
    LW* w = (LW*)fn_80079150(0x74);
    if (w != NULL) {
        shopListWindowCtor(w, 0x12c, 0x66, 0x158, 0xda, 0x1c2, 0);
        w->vt = lbl_8038FA38;
        w->x70 = 0;
        ((VO0N*)w)->v2C();
    }
    w->x8 = 1;
    w->x28 = 8;
    ((VW*)w)->v38(0);
    w->x70 = 1;
    uiSlideTaskInsertEntry(o, w);
    setHelp(o, o->x48->x3c);
}

void sellShopDetailWindowSlideIn(Sc* o) {
    LW* w = (LW*)uiTaskWindowFindById(o, 1, 0);
    ((VW*)w)->v38(0);
    w->x70 = 1;
    if (w->xa != 0xd8) {
        s16 y = w->xc;
        Pt p;
        p.x = 0xd8;
        p.y = y;
        uiSlideTaskCreateModeB(o, w, &p, 1);
    }
    uiSlideTaskMoveEntryToEnd(o, w);
    setHelp(o, o->x48->x3c);
}

void sellShopDetailWindowWait(Sc* o) {
    LW* w = (LW*)uiTaskWindowFindById(o, 1, 0);
    if (inputBlocked()) {
        return;
    }
    if ((lbl_804CB5B8->v48() & 0x1c00) && !helpWindowIsOpen(lbl_8041EB20)) {
        s16 y = w->xc;
        Pt p;
        p.x = 0x12c;
        p.y = y;
        uiSlideTaskCreateModeC(o, w, &p, 0);
        sellShopListSlideIn(o);
        procScriptGotoState(o, 5);
        soundSfxStart(lbl_8036FBC0 + 0x34, 0.0f);
    }
}

void sellShopRefusalAck(Sc* o) {
    uiSlideTaskMoveEntryToEnd(o, uiTaskWindowFindById(o, -0x1000, 0));
    if (inputBlocked()) {
        return;
    }
    if (lbl_804CB5B8->v48() & 0xc00) {
        uiSlideTaskMoveEntryToEnd(o, o->x40);
        talkWindowResetForMessage(o->x48->x18);
        soundSfxStart(lbl_8036FBC0 + 0x58, 0.0f);
        nodeUnblock(o);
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
#if TARGET_PC
typedef struct PR { u8 pad[0x40]; FE10_P32(RO) x40; } PR;
#else
typedef struct PR { u8 pad[0x40]; RO* x40; } PR;
#endif
void procBaseSecondhandShopDtor(PR* o) {
    lbl_804CB878 &= ~0x10;
    if (o != NULL) {
        if (o->x40 != NULL) {
            RO* p = o->x40;
            if (--p->rc == 0) {
                if (p != NULL) {
                    p->destroy(1);
                }
            }
            o->x40 = NULL;
        }
        uiWindowTaskDestroy(o, 0);
    }
}

void transformItemSellCheckAdvance(void* o) {
    void* st;
    u8 f = 0;
#if TARGET_PC
    st = fe10_p32(lbl_803CA870[1]);
#else
    st = (void*)lbl_803CA870[1];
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
        procScriptGotoState(o, 0xb);
        break;
    case 0: case 1: case 2:
    default:
        muTransformSpawn(st, o);
        break;
    }
}

void sellShopRowListInit(RList* l) {
    LNode* e = (LNode*)&l->prev;
    l->size = 0;
    l->next = e;
    l->prev = e;
}

#if TARGET_PC
class V18 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24, a0); }
};
#else
class V18 {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(void*);
};
#endif
int iconButtonsDrawCursor(V18* o, void* a) { return o->v18(a); }
int iconButtonsUpdate(V18* o, void* a) { return o->v24(a); }

u8 shopRecipientCanReceiveItem(void* u, int n) {
    if (gameDataHasConvoy(lbl_803CAB38)) {
        int* g = convoyListForCurrentArmy();
        n -= *g - itemListOccupiedCount(g);
        if (n < 0) {
            n = 0;
        }
    }
    {
        u8 k = 7 - unitCountItems(u);
        u8 r = 0;
        if (k != 0 && n <= k) {
            r = 1;
        }
        return r;
    }
}

#if TARGET_PC
class V10 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
};
#else
class V10 {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
};
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct M50 { FE10_P32(void) vt; u8 pad[0x28 - 4]; } M50;
#else
typedef struct M50 { void* vt; u8 pad[0x28 - 4]; } M50;
#endif
typedef struct W50 { u8 pad[0x50]; M50 x50; M50 x78; } W50;
void* shopCountPanelDtor(W50* o, int del) {
    if (o != NULL) {
        {
            M50* m = &o->x78;
            if (m != NULL) {
                if (m != NULL) {
                    o->x78.vt = lbl_8038C294;
                    ((VO0N*)m)->v10();
                }
            }
        }
        {
            M50* m = &o->x50;
            if (m != NULL) {
                if (m != NULL) {
                    o->x50.vt = lbl_8038C294;
                    ((VO0N*)m)->v10();
                }
            }
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}


extern char lbl_803E7290[];
extern char lbl_8036F328[];
#if TARGET_PC
FE10_PROTO char * itemSlotNameText(void*);
#else
int itemSlotNameText(void*);
#endif
#if TARGET_PC   /* Wii-order words (fe10/endian.h fe10_wii_u64) */
fe10_wii_u64* itemSlotAttrsPtr(void*);
#else
u64* itemSlotAttrsPtr(void*);
#endif
void gfxClearStateCallback(void);
void gfxSetRgbScale(int);
struct DB { u8 pad[0x44]; };
#if TARGET_PC
class DV : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
};
#else
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#endif
typedef struct UI { u8 pad[0x16]; u16 x16; u8 p18[3]; u8 x1b; } UI;
#if TARGET_PC
typedef struct UU { FE10_P32(UI) x0; u8 x4; u8 q:4; u8 b:1; u8 c:1; u8 p:2; } UU;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct UU { UI* x0; u8 x4; u8 p:2; u8 c:1; u8 b:1; u8 q:4; } UU;
#endif
#if TARGET_PC
typedef struct WU { u8 pad[0x1e]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; FE10_P32(UU) x40; } WU;
#else
typedef struct WU { u8 pad[0x1e]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; UU* x40; } WU;
#endif
static inline void dr2(WU* o, int x, int y2) {
    const char* base = lbl_8036F328;
    uiTextDrawColour((s16)(x + 0xa8), (s16)y2, 0x31, base + 0x66, o->x40->x4);
    uiTextDrawColour((s16)(x + 0xcb), (s16)y2, 0x28, base + 0x6b, o->x40->x0 ? o->x40->x0->x1b : 0);
}
void shopItemSlotPanelDrawContent(WU* o) {
    ((VO0N*)o)->v18();
    if (o->x40 != NULL) {
        s16 x = o->x1e;
        s16 y = o->x20;
        int dy;
        int col;
        int y2;
        s16 w;
        gfxStateBegin();
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, (u16)(o->x38 | 3));
        gfxStateEnd();
        col = 0x31;
        if (o->x40->c) {
            col = 0x32;
        }
        w = ((DV*)lbl_803E7290)->v4C();
        dy = (0x20 - textLineHeightScaled(-1, 1.0f)) >> 1;
        uiTextDrawColour((s16)(x + w), (s16)(y + dy), col, (const char*)itemSlotNameText(o->x40));
        if ((*itemSlotAttrsPtr(o->x40) & 0x1000000000040ULL) == 0 && o->x40->b == 0) {
            y2 = y + ((0x20 - textLineHeightScaled(-1, 1.0f)) >> 1);
            dr2(o, x, y2);
        }
        {
            int d = (0x20 - ((DV*)lbl_803E7290)->v50()) >> 1;
            ((DV*)lbl_803E7290)->v18(x, y + d, (u8)(o->x40->x0 ? o->x40->x0->x16 : 0) + 0x81);
        }
    }
}

#if TARGET_PC
class MV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C, a0); }
    int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0, a1, a2, a3, a4); }
};
#else
class MV {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(int);
    virtual int v30(); virtual int v34(int, int, int, int, int);
};
#endif
typedef struct KB2 { u8 pad[0x2d]; u8 x2d; u8 x2e; u8 pad2f[5]; RList l; } KB2;
static inline BOOL kbTest(KB2* a) { return a->x2d != 0 || a->x2e != 0; }
class WS : public MV {
public:
    u8 p4[0x3c];
    int x40;
    int x44;
    s16 x48, x4a;
    u8 x4c;
    u8 p4d[3];
    MV m50;
    u8 p54[8];
    u8 x5c;
    u8 x5d;
    u8 p5e[6];
    s16 x64;
    u8 p66[0x12];
    MV m78;
    u8 p7c[8];
    u8 x84;
    u8 x85;
    u8 p86[6];
    s16 x8c;
};
void shopCountPanelDrawCursor(WS* o, KB2* a) {
    ((VO0N*)o)->v18();
    if (o->x40 == 1 && o->x4c != 0 && o->x44 != 0) {
        int sel = 0;
        if (!kbTest(a)) {
            if ((a->l.size != 0 ? a->l.prev->val : NULL) == (RObj*)o) {
                sel = 1;
            }
        }
        if (sel != 0) {
            gfxStateBegin();
            gfxDepthAdd(1.0f);
            gfxStateEnd();
            o->v34(0xbc, 0, 0xc, 0x20, sel);
            o->x5c = o->x48 < o->x4a;
            o->x84 = o->x48 > 1;
            o->m50.v2C(0x10);
            o->m78.v2C(0x10);
        }
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

void shopCountPanelMoveCursor(WS* o) {
    int k, k2;
    s16 old;
    if (inputBlocked()) {
        return;
    }
    k = lbl_804CB5B8->v3C();
    k2 = lbl_804CB5B8->v48();
    old = o->x48;
    if (k & 0x800008) {
        if (old == o->x4a) {
            if (k == k2) {
                o->x48 = 1;
            }
        } else {
            o->x48 = old + 1;
        }
        if (old != o->x48) {
            o->x5d = 1;
            o->x64 = 0x1e;
        }
    } else if (k & 0x400004) {
        if (old == 1) {
            if (k == k2) {
                o->x48 = o->x4a;
            }
        } else {
            o->x48 = old - 1;
        }
        if (old != o->x48) {
            o->x85 = 1;
            o->x8c = 0x1e;
        }
    }
    if (old != o->x48) {
        soundSfxStart(lbl_8036F328 + 0x6f, 0.0f);
    }
}

}
