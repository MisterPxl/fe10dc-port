#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* NEAR MISS: battleForecastWindowDraw, 13 positions of 1620 (not counting the pool label): after the arrow draws, xb wants r29 and yc r27; this gives r27 and r25 (yc takes y's register). See NOTES.md round 14. */
#include "game/rE_800E5DE4/types.h"
typedef unsigned long long u64;
#pragma pool_strings on
#pragma inline_max_size(4000)
#pragma inline_depth(20)
typedef GXColor C4;
struct ItemD { u8 pad[0x16]; u16 x16; };
#if TARGET_PC
struct Slot { FE10_P32(ItemD) data; };
#else
struct Slot { ItemD* data; };
#endif
struct UD { u8 pad[0x10c]; u32 x10c; };
#if TARGET_PC
struct BU {
    u8 pad0[0xec];
    FE10_P32(void) xec;
    u8 padf0[0x114 - 0xf0];
    s8 x114;
    u8 pad115[0x3f0 - 0x115];
    FE10_P32(UD) x3f0;
    u8 pad3f4[0x446 - 0x3f4];
    u8 x446;
    u8 pad447;
    s16 x448, x44a, x44c;
    u8 pad44e[0x452 - 0x44e];
    s16 x452;
    u8 pad454[0x458 - 0x454];
    s16 x458;
    u8 pad45a[0x476 - 0x45a];
    s16 x476;
    u8 pad478[0x4a0 - 0x478];
};
#else
struct BU {
    u8 pad0[0xec];
    void* xec;
    u8 padf0[0x114 - 0xf0];
    s8 x114;
    u8 pad115[0x3f0 - 0x115];
    UD* x3f0;
    u8 pad3f4[0x446 - 0x3f4];
    u8 x446;
    u8 pad447;
    s16 x448, x44a, x44c;
    u8 pad44e[0x452 - 0x44e];
    s16 x452;
    u8 pad454[0x458 - 0x454];
    s16 x458;
    u8 pad45a[0x476 - 0x45a];
    s16 x476;
    u8 pad478[0x4a0 - 0x478];
};
#endif
#if TARGET_PC
struct Opt { u32 : 22; u32 k : 2; u32 a : 8; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Opt { u32 a : 8; u32 k : 2; };
#endif
struct Ctl { u8 pad[0x10]; u8 alpha; u8 pad11[7]; u32 flags; };
#if TARGET_PC
struct Cmd { u8 pad[0x30]; FE10_P32(Ctl) ctl; };
#else
struct Cmd { u8 pad[0x30]; Ctl* ctl; };
#endif
#if TARGET_PC
struct Arw { u8 pad[8]; FE10_P32(Cmd) c[4]; };
#else
struct Arw { u8 pad[8]; Cmd* c[4]; };
#endif
#if TARGET_PC
struct Pt4 { FE10_P32(Cmd) c[4]; };
#else
struct Pt4 { Cmd* c[4]; };
#endif
struct DB { u8 pad[0x44]; };
#if TARGET_PC
class DV : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C(int a0, int a1, int a2, int a3, int a4, int a5) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0, a1, a2, a3, a4, a5); }
};
#else
class DV : public DB {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(int, int, int, int, int, int);
};
#endif
extern u8 lbl_803C8E80[];
extern u8 lbl_803CAB38[];
extern char lbl_803E7290[];
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(u8);
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, int, int);
#endif
void gfxDepthAdd(f32);
void gfxDrawBegin(int);
void gfxSetQuadCorner0(f32, f32, f32, f32);
void gfxSetQuadCorner1(f32, f32, f32, f32);
void gfxSetColourPacked(C4);
void gfxSetAlpha(u8);
void gfxDrawEnd(void);
C4* textColourGet(int);
Opt* gameDataSettingsPtr(void*);
void pathBuildLanguage(const char*, const char*, char*);
int fileTableIsReady(char*);
#if TARGET_PC
FE10_PROTO ptr32<void> fileTableDataOfName(char*);
#else
void* fileTableDataOfName(char*);
#endif
#if TARGET_PC
void tplLoadAndBind(void*, char*);
#else
void tplLoadAndBind(void**, char*);
#endif
u64 OSGetTime(void);
u64 fn_8028C418(u64, u64);
u64 fn_8028C634(u64, u64);
f32 easeValue(int, f32, f32, f32, f32);
void textDrawFormattedSized(f32 s, f32 t, s16 x, s16 y, int a, int b, int c, const char* f, ...);
int battleBlowCountOfSide(void*, int);
void gfxSelectScreenMatrix(void);
const char* personDisplayName(void*);
int textWidthEscaped(const char*, int, f32);
void biorhythmIconDraw(int, int, BU*);
Slot* battleUnitSecondSlotPtr(BU*);
const char* itemSlotNameText(Slot*);
u16** tplGetEntry(void*, int);
int widescreenFlagGet(void);
void effectSetPosition(Cmd*, f32, f32, f32);
#define B ((BU*)lbl_803C8E80)
#define PRN(x, y, a, s, ...) textDrawFormattedSized(1.0f, 0.0f, x, y, 1, a, 0, s, __VA_ARGS__)
#define PR3(x, y, v) textDrawFormattedSized(1.0f, 0.0f, x, y, 1, 1, 0, "%3d", v)
#define PRS(x, y, a, s) textDrawFormattedSized(1.0f, 0.0f, x, y, 1, a, 0, s)
void pool_15a8(void) {
    const char* volatile s;
    s = "EID_ARROW4"; s = "SFX_SYS_SELECT4"; s = "IID_REST"; s = "IID_RELIVE"; s = "window/btl_mae/btl_mae"; s = ".cms"; s = "%3d"; s = " ??"; s = "\x81|\x81|";
}
static inline void Name(BU* u, int y1, int y2, f32 c) {
    f32 w = textWidthEscaped(personDisplayName(u->xec), -1, 1.0f);
    textDrawFormattedSized(1.0f, 0.0f, c - w / 2.0f, y1, 1, 1, 0, personDisplayName(u->xec));
    biorhythmIconDraw(2.0f + (c + w / 2.0f), y2, u);
}
static inline void Set(const C4& v) { gfxSetColourPacked(v); }
static inline void U(void* tex, int k, f32 x, f32 y, f32 w, f32 h, u8 a, f32 sc) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, k, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(x, (y + h) - h * sc, 0.0f, 0.0f);
    gfxSetQuadCorner1(w * sc + x, y + h, w, h);
    Set(*textColourGet(1));
    gfxSetAlpha(a);
    gfxDrawEnd();
}
static inline void D(void* tex, int k, f32 x, f32 y, f32 w, f32 h, u8 a, f32 sc) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, k, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(x, y, 0.0f, 0.0f);
    gfxSetQuadCorner1(w * sc + x, h * sc + y, w, h);
    Set(*textColourGet(1));
    gfxSetAlpha(a);
    gfxDrawEnd();
}
#define AR(F, k, Y, cnt) { \
    y##cnt = Y; \
    x##cnt = 20.0f; \
    tx##cnt = tex; \
    d##cnt = *tplGetEntry(tx##cnt, k); \
    w##cnt = d##cnt[1]; \
    h##cnt = d##cnt[0]; \
    F(tx##cnt, k, x##cnt, y##cnt, w##cnt, h##cnt, show, 1.0f); }
static inline void Icon(BU* u, int side, int y) {
    if (battleUnitSecondSlotPtr(u)->data) {
        int k = 0;
        if (u->x446 && battleBlowCountOfSide(lbl_803C8E80, side) >= 1) k = 1;
        ItemD* d = battleUnitSecondSlotPtr(u)->data;
        ((DV*)lbl_803E7290)->v1C(10, y, (u8)(d ? d->x16 : 0) + 0x81, k, 0xff, 0x258);
    }
}
static inline void Act(Cmd* c, f32 x, f32 y, u8 a) {
    effectSetPosition(c, x, y, 0.0f);
    c->ctl->alpha = a;
    c->ctl->flags &= ~0x10;
}
static inline void body(Arw* o, int sh, int x, int y, int alpha, int& show, char* buf, Pt4& cp, int* xs, C4& c, void*& tex) {
    /*P*/
    f32 x8;
    f32 y8;
    f32 w8;
    f32 h8;
    f32 x7;
    f32 y7;
    f32 w7;
    f32 h7;
    f32 x6;
    f32 y6;
    f32 w6;
    f32 h6;
    f32 x5;
    f32 y5;
    f32 w5;
    f32 h5;
    f32 x4;
    f32 y4;
    f32 w4;
    f32 h4;
    f32 x3;
    f32 y3;
    f32 w3;
    f32 h3;
    f32 x2;
    f32 y2;
    f32 w2;
    f32 h2;
    f32 x1;
    f32 y1;
    f32 w1;
    f32 h1;
    f32 v;
    u16* d8;
    void* tx8;
    u16* d7;
    void* tx7;
    u16* d6;
    void* tx6;
    u16* d5;
    void* tx5;
    u16* d4;
    void* tx4;
    u16* d3;
    void* tx3;
    u16* d2;
    void* tx2;
    u16* d1;
    void* tx1;
    int yc;
    int xa;
    int xb;
    Opt* opt;
    const char* n2;
    const char* n4;
    const char* n3;
    int j;
    int i;
    int un;
    BU* du;
    BU* au;
    const char* n1;
    /*E*/
    c = *textColourGet(1);
    au = B;
    du = B + 1;
    opt = gameDataSettingsPtr(lbl_803CAB38);
    un = 0;
    if (du->x3f0 && (du->x3f0->x10c & 0x10000000)) un = 1;
    pathBuildLanguage("window/btl_mae/btl_mae", ".cms", buf);
    if (sh == 0) return;
    if (opt->k == 2) return;
    if (!fileTableIsReady(buf)) return;
    tex = fileTableDataOfName(buf);
    if (!tex) tplLoadAndBind(&tex, buf);
#if TARGET_PC
    show = fn_8028C634(fn_8028C418(OSGetTime(), (*(u32*)FE10_ABS(0x800000F8) >> 2) / 1000), 500);
#else
    show = fn_8028C634(fn_8028C418(OSGetTime(), (*(u32*)0x800000F8 >> 2) / 1000), 500);
#endif
    if ((u32)show <= 200) {
        v = easeValue(4, 0.0f, 4.0f, (u32)show, 200.0f);
        show = easeValue(4, 128.0f, 255.0f, (u32)show, 200.0f);
    } else {
        v = easeValue(4, 4.0f, 0.0f, (u32)(show - 200), 300.0f);
        show = easeValue(4, 255.0f, 128.0f, (u32)(show - 200), 300.0f);
    }
    cp = *(Pt4*)o->c;
    if (opt->k == 0) {
        u32 kw = 0xc0;
        u32 kh = 0x120;
        gfxStateBegin();
        transformSetTranslateScale(x + 0x1c, y + 0x50, 120.0f, 1.0f);
        gfxSetAlphaScale((u8)alpha);
        gfxStateEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(tex, 1, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
        gfxSetQuadCorner1(kw, kh, kw, kh);
        Set(c);
        gfxDrawEnd();
        gfxStateBegin();
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        PR3(0x8a, 0x54, au->x114);
        { int dm = au->x448 - du->x44a; PR3(0x8a, 0x72, dm < 0 ? 0 : dm); }
        PR3(0x8a, 0x90, au->x452);
        PR3(0x8a, 0xae, au->x458);
        if (un) {
            PRS(0xc, 0x54, 0, " ??");
            PRS(0xc, 0x72, 1, " ??");
            PRS(0xc, 0x90, 1, " ??");
            PRS(0xc, 0xae, 1, " ??");
        } else {
            textDrawFormattedSized(1.0f, 0.0f, 0xc, 0x54, 1, 0, 0, "%3d", du->x114);
            if (battleBlowCountOfSide(lbl_803C8E80, 1)) {
                int dm = du->x448 - au->x44a;
                PR3(0xc, 0x72, dm < 0 ? 0 : dm);
                PR3(0xc, 0x90, du->x452);
                PR3(0xc, 0xae, du->x458);
            } else {
                PRS(0xc, 0x72, 1, "\x81|\x81|");
                PRS(0xc, 0x90, 1, "\x81|\x81|");
                PRS(0xc, 0xae, 1, "\x81|\x81|");
            }
        }
        gfxSelectScreenMatrix();
        Name(au, 0xc, 0xe, 84.0f);
        gfxSelectScreenMatrix();
        Name(du, 0xd6, 0xd8, 84.0f);
        gfxSelectScreenMatrix();
        n1 = itemSlotNameText(battleUnitSecondSlotPtr(au));
        n2 = itemSlotNameText(battleUnitSecondSlotPtr(du));
        if (battleUnitSecondSlotPtr(au)->data) PRS(0x22, 0x24, 1, n1);
        if (battleUnitSecondSlotPtr(du)->data) PRS(0x22, 0xee, 1, n2);
        if (au->x476 > 0) AR(U, 3, 38.0f - v, 1);
        if (au->x476 < 0) AR(D, 4, 44.0f + v, 2);
        if (du->x476 > 0) AR(U, 3, 240.0f - v, 3);
        if (du->x476 < 0) AR(D, 4, 246.0f + v, 4);
        Icon(au, 0, 0x24);
        Icon(du, 1, 0xee);
        if (!un) {
            xa = x + 0xe3;
            xb = x + 0x66;
            yc = y + 0xcf;
            if (widescreenFlagGet()) {
                xa -= 0xc;
                xb -= 0xc;
            }
            xs[0] = xa;
            xs[1] = xb;
            xs[2] = xa;
            xs[3] = xb;
            i = -1;
            j = -1;
            if (battleBlowCountOfSide(lbl_803C8E80, 0) == 2) i = 0;
            if (battleBlowCountOfSide(lbl_803C8E80, 1) == 2) j = 1;
            if (battleBlowCountOfSide(lbl_803C8E80, 0) == 4) i = 2;
            if (battleBlowCountOfSide(lbl_803C8E80, 1) == 4) j = 3;
            if (i != -1) { int xv = xs[i]; Act(cp.c[i], xv, yc, alpha); }
            if (j != -1) { int xv = xs[j]; Act(cp.c[j], xv, yc, alpha); }
        }
    } else {
        u32 kw = 0xc0;
        u32 kh = 0x1c0;
        gfxStateBegin();
        transformSetTranslateScale(x + 0x1c, y, 120.0f, 1.0f);
        gfxSetAlphaScale((u8)alpha);
        gfxStateEnd();
        gfxStateBegin();
        gfxStateLoadSheetTexture(tex, 0, 0x11);
        gfxStateEnd();
        gfxDrawBegin(1);
        gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
        gfxSetQuadCorner1(kw, kh, kw, kh);
        Set(c);
        gfxDrawEnd();
        gfxStateBegin();
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        PR3(0x8a, 0x86, au->x114);
        PR3(0x8a, 0xa4, au->x448);
        PR3(0x8a, 0xc2, au->x44a);
        PR3(0x8a, 0xe0, au->x452);
        PR3(0x8a, 0xfe, au->x458);
        PR3(0x8a, 0x11c, au->x44c);
        if (un) {
            PRS(0xc, 0x86, 1, " ??");
            PRS(0xc, 0xc2, 1, " ??");
            PRS(0xc, 0x11c, 1, " ??");
            PRS(0xc, 0xa4, 1, " ??");
            PRS(0xc, 0xe0, 1, " ??");
            PRS(0xc, 0xfe, 1, " ??");
        } else {
            PR3(0xc, 0x86, du->x114);
            PR3(0xc, 0xc2, du->x44a);
            PR3(0xc, 0x11c, du->x44c);
            if (battleBlowCountOfSide(lbl_803C8E80, 1)) {
                PR3(0xc, 0xa4, du->x448);
                PR3(0xc, 0xe0, du->x452);
                PR3(0xc, 0xfe, du->x458);
            } else {
                PRS(0xc, 0xa4, 1, "\x81|\x81|");
                PRS(0xc, 0xe0, 1, "\x81|\x81|");
                PRS(0xc, 0xfe, 1, "\x81|\x81|");
            }
        }
        gfxSelectScreenMatrix();
        Name(au, 0x3e, 0x40, 93.0f);
        gfxSelectScreenMatrix();
        Name(du, 0x142, 0x144, 93.0f);
        gfxSelectScreenMatrix();
        n3 = itemSlotNameText(battleUnitSecondSlotPtr(au));
        n4 = itemSlotNameText(battleUnitSecondSlotPtr(du));
        if (battleUnitSecondSlotPtr(au)->data) PRS(0x22, 0x56, 1, n3);
        if (battleUnitSecondSlotPtr(du)->data) PRS(0x22, 0x15a, 1, n4);
        if (au->x476 > 0) AR(U, 3, 88.0f - v, 5);
        if (au->x476 < 0) AR(D, 4, 94.0f + v, 6);
        if (du->x476 > 0) AR(U, 3, 348.0f - v, 7);
        if (du->x476 < 0) AR(D, 4, 354.0f + v, 8);
        Icon(au, 0, 0x56);
        Icon(du, 1, 0x15a);
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}
void battleForecastWindowDraw(Arw* o, int sh, int x, int y, int alpha) {
#if TARGET_PC
    fe10_menu_begin(o, o, FE10_FORECAST);
#endif
    char buf[0x60]; Pt4 cp; int xs[4]; C4 c; void* tex; int show; body(o, sh, x, y, alpha, show, buf, cp, xs, c, tex);
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
