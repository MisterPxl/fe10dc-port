#include "game/names.h"
/* windowCaptionTextDraw: exact (round m1: scale read into a local before the vertical-position read, `sh` after `room`,
 * `int y;` declared at function level). Earlier header (round 22, agent r22b, was `sched`):
 * Help/text window draw: alignment of the label (+0x4C: 0 left, 1 centred, 2 right, using
 * the text width textWidthEscaped(str, -1, scale)), vertical centring with the font height
 * textLineHeightScaled(scale, -1), then draws the small-string text at +0x40 (inline at +0x41 or
 * heap pointer at +0x48) in colour +0x50 at scale +0x54.
 * Built with tools/equiv/mkself.py from rR_80175E5C/fn_801D41FC.cpp and the old fragment in
 * rR_80175E5C/wip/fn_801D41FC.cpp, with three fixes:
 *  - `case 0: x = (s16)x;` keeps case 0 as its own block (the original's extra
 *    `cmpwi 0; bge` and lone `b`); the statement does nothing (x already holds an s16);
 *  - the text width goes through textW(), an inline with the callee's own parameter order,
 *    so the scale is loaded before the string-select branch;
 *  - textLineHeightScaled is declared with its catalogued order (f32 scale, int idx), which also
 *    fixes its argument load order. The parent file declares it (int, f32): same registers.
 * Remaining: the font-height lfs and one subtraction are scheduled one slot apart, and the
 * registers of x/vp/y differ. symcheck --anon --xargs: 41 blocks, 0 differ.
 */
/* Title menu items: each draws a help text or opens its screen. */
#include "game/rR_80175E5C/menu.h"

#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif

extern "C" {
extern volatile u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern u8 lbl_8041EB20[];
extern u8 lbl_8038B160[];
extern u8 lbl_8038C028[], lbl_8038BFE8[], lbl_8038BFBC[], lbl_8038BF90[], lbl_8038BF64[], lbl_8038BF2C[];
extern u8 lbl_8038BEF0[], lbl_8038BEC0[], lbl_8038BE88[];
void procBasePopupHelpSpawn(void*, void*, f32, f32);
void* procFindByScript(void*);
void procScriptGotoState(void*, int);
void* textColourGet(int);
void gfxSetColourPacked(Color);
void gfxTextSetOffsetX(int, f32);
ItemProc* nodeTableAt(u8);
int helpWindowIsOpen(void*);

static inline BOOL inputBlocked(void) {
    u32 f1 = lbl_804CB700;
    u32 f2 = lbl_804CB700;
    BOOL b = 0;
    if ((f1 & 0x10) && !(f2 & 0x20)) {
        b = 1;
    }
    return b;
}

#define HELPITEM(name, tbl, sc) \
int name(void*, MenuProc* m, ItemProc* it) { \
    if (it->state == 2) { \
        s16 ix = it->x; \
        int a = (s16)m->def->v60(); \
        f32 fx = a + ix; \
        s16 iy = it->y; \
        int b = (s16)m->def->v64(); \
        procBasePopupHelpSpawn(tbl, m, fx, b + iy); \
        return 0; \
    } \
    void* p = procFindByScript(lbl_8038B160); \
    F(p, MenuProc*, 0x50) = m; \
    procScriptGotoState(p, sc); \
    return 4; \
}

int baseMenuSelectConversation(void*, MenuProc* m, ItemProc* it);

int baseMenuSelectSupport(void*, MenuProc* m, ItemProc* it);

void baseMenuRowDrawConversation(u8* obj, void*, ItemProc* it);

void baseMenuRowDrawSupport(void*, void*, ItemProc* it);

void basesMenuInputSelect(void* a, MenuProc* m);


struct WStr {
    u32 heap : 1;
    u32 len7 : 7;
    u8 inl[3];
    int len;
    char* ptr;
};

#define WIDS(w) (F(w, u32, 0x40) >> 31 == 0 ? (char*)(w) + 0x41 : F(w, char*, 0x48))

#if TARGET_PC
class Widget {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
};
#else
class Widget {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(void*);
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
};
#endif

int saveSystemHeaderIsValid(void*);
void* saveSystemBlockAddress();
int baseMenuRowStateSave();


void fn_80079210(void*);
u8* windowTextBufferDtor(u8* w, int del);


void bandsThreeDraw(int, int, int, int, int);
void windowBandsDraw(Widget* w);


#define LAZY(g, v, val) if ((s8)g == 0) { g = 1; v = val; }
#define G(n) extern u8 lbl_##n; extern void* lbl_##n##_v;
extern u8 lbl_804CBA40, lbl_804CBA48, lbl_804CBA50, lbl_804CBA58, lbl_804CBA60, lbl_804CBA70, lbl_804CBA78, lbl_804CBA80;
extern void* lbl_804CBA44, *lbl_804CBA4C, *lbl_804CBA54, *lbl_804CBA5C, *lbl_804CBA68, *lbl_804CBA74, *lbl_804CBA7C, *lbl_804CBA84;
extern u8 lbl_804CB9F8, lbl_804CBA00, lbl_804CBA08, lbl_804CBA10, lbl_804CBA18, lbl_804CBA20, lbl_804CBA28, lbl_804CBA30, lbl_804CBA38;
extern void* lbl_804CB9FC, *lbl_804CBA04, *lbl_804CBA0C, *lbl_804CBA14, *lbl_804CBA1C, *lbl_804CBA24, *lbl_804CBA2C, *lbl_804CBA34, *lbl_804CBA3C;
extern u8 lbl_8038BBE8[], lbl_8038BB90[], lbl_8038BB38[], lbl_8038BAE0[], lbl_8038BA88[], lbl_8038BA30[], lbl_8038B9D8[], lbl_8038B980[];
extern u8 lbl_8038B718[], lbl_8038B6C0[], lbl_8038B668[], lbl_8038B7C8[], lbl_8038B770[], lbl_8038B928[], lbl_8038B8D0[], lbl_8038B878[], lbl_8038B820[];
extern u8 lbl_8038B138[], lbl_8038C8A8[], lbl_8038BCE8[], lbl_8038B108[], lbl_8038BC40[], lbl_8038B118[], lbl_8038B124[];
extern char lbl_8038BE7C[], lbl_8038BE70[], lbl_8038BE60[], lbl_8038BE54[], lbl_8038BE44[], lbl_8038BE38[], lbl_8038BE28[], lbl_8038BE1C[];
void* fn_80079150(int);
void* menuNodeCreate(void*, void*, int);
void nodeReleaseParent(void*);
void effectRecordPreload(const char*);
void facePreloadForId(const char*, int);
u8 shopPersonLookup();

#define MENUDEF2(p, vt, vt2, a, b, c, d, e, f0, g, h) \
    if (p != NULL) { \
        F(p, void*, 0) = vt; \
        F(p, void*, 4) = lbl_8038C8A8; \
        F(p, s16, 8) = 0; \
        F(p, s16, 0xA) = 0; \
        F(p, s16, 0xC) = a; \
        F(p, s16, 0xE) = b; \
        F(p, s16, 0x10) = c; \
        F(p, s16, 0x12) = d; \
        F(p, s16, 0x14) = e; \
        F(p, s16, 0x16) = 0; \
        F(p, f32, 0x18) = f0; \
        F(p, s16, 0x1C) = g; \
        F(p, void*, 4) = vt2; \
        F(p, s16, 0x1E) = h; \
    }

#define MENUDEF(p, vt, vt2, a, b, c, d, e, f0, g, h, i, j, k) \
    if (p != NULL) { \
        F(p, void*, 0) = vt; \
        F(p, void*, 4) = lbl_8038C8A8; \
        F(p, s16, 8) = 0; \
        F(p, s16, 0xA) = 0; \
        F(p, s16, 0xC) = a; \
        F(p, s16, 0xE) = b; \
        F(p, s16, 0x10) = c; \
        F(p, s16, 0x12) = d; \
        F(p, s16, 0x14) = e; \
        F(p, s16, 0x16) = 0; \
        F(p, f32, 0x18) = f0; \
        F(p, s16, 0x1C) = g; \
        F(p, s16, 0x1E) = h; \
        F(p, void*, 4) = vt2; \
    }

int baseMenuSelectLibrary(void*, MenuProc* m, ItemProc* it);

int baseMenuSelectEducate(void*, MenuProc* m, ItemProc* it);


extern u8 lbl_8038BE88[];
int baseMenuSelectShop(void*, MenuProc* m, ItemProc* it);


#define MENU0(d) \
    LAZY(lbl_804CBA40, lbl_804CBA44, lbl_8038BBE8) \
    LAZY(lbl_804CBA48, lbl_804CBA4C, lbl_8038BB90) \
    LAZY(lbl_804CBA50, lbl_804CBA54, lbl_8038BB38) \
    LAZY(lbl_804CBA58, lbl_804CBA5C, lbl_8038BAE0) \
    LAZY(lbl_804CBA60, lbl_804CBA68, lbl_8038BA88) \
    LAZY(lbl_804CBA70, lbl_804CBA74, lbl_8038BA30) \
    LAZY(lbl_804CBA78, lbl_804CBA7C, lbl_8038B9D8) \
    LAZY(lbl_804CBA80, lbl_804CBA84, lbl_8038B980) \
    u8* d = (u8*)fn_80079150(0x20); \
    MENUDEF2(d, lbl_8038B138, lbl_8038BCE8, 0xC0, 0x1C0, -0x20, 0x59, 0, 10.0f, 0x22, 0) \
    F(d, f32, 0x18) = 890.0f; \
    F(d, s16, 0x1E) = 0;

void nodeReleaseParent(void*);
void basesMenuNodeCreate(u8* p);

void basesMenuCreateAtEducate(u8* p);


int textWidthEscaped(const char*, int, f32);
int textLineHeightScaled(f32, int);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
void gfxSetQuadCorner1Y(f32);
void gfxAppendText(const char*);
void gfxDrawEnd();
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void*, u16);
void gfxDepthAdd(f32);
#if TARGET_PC
#define WIDSEL(w, sh) ((sh) ? (char*)(w) + 0x41 : (char*)F(w, char*, 0x48))
#else
#define WIDSEL(w, sh) ((sh) ? (char*)(w) + 0x41 : F(w, char*, 0x48))
#endif



u8 shopPersonLookupItem();
u8 shopPersonLookupWeapon();
int baseMenuRowStateItemShop();

int baseMenuRowStateWeaponShop();

}

/* ---- from build/tmp/r22b/fr_y5.cpp ---- */
extern "C" {
extern "C" {
static inline int textW(const char* s, int i, f32 f) { return textWidthEscaped(s, i, f); }
void windowCaptionTextDraw(Widget* w, void* a) {
    int ww;
    int y;
    s16 pad;
    w->v2C();
    w->v18(a);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, F(w, int, 0x38) | 0x13);
    gfxStateEnd();
    pad = F(w, s16, 0x5C);
    ww = F(w, s16, 0xE) - F(w, s16, 0xA);
    int x = F(w, s16, 0x58);
    s16 room = (s16)ww - (x + pad);
#if TARGET_PC
    int sh = !(F(w, be32, 0x40) >> 31);
#else
    int sh = !(F(w, u32, 0x40) >> 31);
#endif
    if (WIDSEL(w, sh) != NULL) {
        switch (F(w, int, 0x4C)) {
        case 0:
            x = (s16)x;
            break;
        case 1:
            x = (s16)(x + ((room - textW(WIDSEL(w, sh), -1, F(w, f32, 0x54))) >> 1));
            break;
        case 2:
            x = (s16)((s16)ww - (pad + textW(WIDSEL(w, sh), -1, F(w, f32, 0x54))));
            break;
        default:
            break;
        }
        int h = (s16)(F(w, s16, 0x10) - F(w, s16, 0xC));
        f32 sc = F(w, f32, 0x54);
        y = F(w, s16, 0x5A);
        y = (y + (h - textLineHeightScaled(sc, -1))) >> 1;
        gfxDrawBegin(5);
        gfxSetQuadPos((s16)x, y);
        gfxSetQuadCorner1Y(F(w, f32, 0x54));
        gfxSetColourPacked(*(Color*)textColourGet(F(w, u8, 0x50)));
#if TARGET_PC
        gfxAppendText((F(w, be32, 0x40) >> 31) == 0 ? (char*)w + 0x41 : (char*)F(w, char*, 0x48));
#else
        gfxAppendText((F(w, u32, 0x40) >> 31) == 0 ? (char*)w + 0x41 : F(w, char*, 0x48));
#endif
    gfxDrawEnd();
    }
}

}
}
