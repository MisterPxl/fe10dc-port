#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#pragma pool_strings on
extern "C" {
struct C4 { u8 r, g, b, a; };
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
int textHeightMeasureEscaped(f32, const char*, int);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void uiTextDrawColour(int, int, int, const char*, ...);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetColourPacked(C4);
void gfxTextSetOffsetXColour(int, void*, f32);
void gfxSetQuadCorner1Y(f32);
void gfxSetAlpha(u8);
C4* textColourGet(int);
void textDrawNumberAligned(int, int, int, int, int);
void textDrawAligned(int, int, int, const char*);
const char* itemDisplayName(void*);
#if TARGET_PC
FE10_PROTO int shopItemOwnedCount(ptr32<const void>);
#else
int shopItemOwnedCount(void*);
#endif
void fn_80291CEC(int, char*, int);
extern u8 lbl_803E7290[];
struct D44 { u8 p[0x44]; };
#if TARGET_PC
struct FontV : D44 { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(int a0, int a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } int v4c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } };
#else
struct FontV : D44 { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(int, int, int); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual int v4c(); };
#endif
#define FONT ((FontV*)lbl_803E7290)
struct It { u8 p[0x16]; u16 a16; };
#if TARGET_PC
struct MV {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; s8 a40; u8 p41[3]; FE10_P32(It) a44; u8 a48; u8 p49[3]; f32 a4c;
};
#else
struct MV {
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; s8 a40; u8 p41[3]; It* a44; u8 a48; u8 p49[3]; f32 a4c;
};
#endif
#define SCALE(k) gfxStateBegin(); gfxDepthAdd(k); gfxStateEnd();
#define FLAGS(o, m) gfxStateBegin(); gfxStateLoadTexture(0, (u16)(o->flags | m)); gfxStateEnd();
void dummy1(const char** p) {
    *p = "FSHOP_ITEMS_%s";
    *p = "xwp/";
    *p = "forge/";
    *p = "_b.cmp";
    *p = "_b.g";
    *p = "_b.gs";
    *p = "_b.tpl";
    *p = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    *p = "MESS_FORGE_KIND";
    *p = "MESS_FORGE_POINT";
    *p = "MESS_FORGE_ABLE";
    *p = "MESS_SHOPINFO_NUM";
    *p = "#E%s";
    *p = "MESS_FORGE_INITIAL_PARAM";
    *p = "MP_POW";
    *p = "MP_HIT";
    *p = "MP_CRIT";
    *p = "MP_WGT";
    *p = "MESS_SHOPINFO_GOLD";
    *p = "MESS_FORGE_COLOR";
    *p = "MMM_DECIDE";
    *p = "MMM_GOBACK";
    *p = "SFX_SYS_ALLOT_EVENT_EXP1";
    *p = "EID_STATUS";
    *p = "EID_ARROW2";
}
static inline s16 gx(MV* o) { return o->tx; }
void forgeCoinPanelDrawContent(MV* o) {
/*P*/
    int y3;
    int yy;
    int e;
    int r;
    int r2;
    s16 x;
    s16 w;
    int xx;
    const char* s5;
    int y2;
    const char* s1;
    const char* s6;
    const char* s2;
    const char* s3;
    const char* s4;
    s16 ty;
    s16 cw;
    int cw0;
    const char* s0;
    int k;
    int n;
    s16 y;
    s16 dw;
    s16 dh;
    int t;
    int t2;
/*E*/
    o->v18();
    y = o->ty + 6;
    x = gx(o);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    w = (s16)((s16)(o->ix1 - o->ix0) - o->tx * 2);
    ty = (0x1c - textLineHeightScaled(1.0f, -1)) >> 1;
    s0 = messageTextResolve("MESS_FSHOP_COININFO");
    textDrawFormattedSimple((s16)(x + ((w - (s16)textWidthEscaped(1.0f, s0, -1)) >> 1)), (s16)(y + ty), 0x1e, s0);
    y += 0x1a;
    if (o->a44 != NULL) {
        s1 = itemDisplayName(o->a44);
        yy = y + ty;
        uiTextDrawColour((s16)(x + FONT->v4c()), (s16)yy, 0x1f, s1);
        FONT->v18(x, yy, o->a44->a16 + 0x81);
        FLAGS(o, 3)
    } else {
        s6 = "\x81\x7c\x81\x7c\x81\x7c";
        k = (s16)textWidthEscaped(1.0f, s6, -1);
        yy = y + ty;
        uiTextDrawColour((s16)(x + ((w - k) >> 1)), (s16)yy, 0x1f, s6);
    }
    s2 = messageTextResolve("MESS_SHOPINFO_CHIP");
    cw0 = (s16)textWidthEscaped(1.0f, s2, -1);
    e = x + w;
    r = e - cw0;
    textDrawFormattedSimple((s16)r, (s16)yy, 0x1e, s2);
    if (o->a44 != NULL && o->a40 >= 0) {
        gfxDrawBegin(5);
        gfxSetColourPacked(*textColourGet(0x1f));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        textDrawNumberAligned(r - 8, yy, 0, 0, o->a40);
        gfxDrawEnd();
    } else {
        s3 = "\x81\x7c\x81\x7c";
        gfxDrawBegin(5);
        gfxSetColourPacked(*textColourGet(0x1f));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        textDrawAligned(r - 8, y, 0, s3);
        gfxDrawEnd();
    }
    y3 = y + 0x1c;
    s4 = messageTextResolve("MESS_SHOPINFO_CHIP");
    cw = (s16)textWidthEscaped(1.0f, s4, -1);
    y2 = (s16)y3 + ty;
    textDrawFormattedSimple(x, (s16)y2, 0x1e, messageTextResolve("MESS_SHOPINFO_HAVE"));
    r2 = e - cw;
    textDrawFormattedSimple((s16)r2, (s16)y2, 0x1e, s4);
    n = 0;
    if (o->a44 != NULL) {
        n = shopItemOwnedCount(o->a44);
        gfxDrawBegin(5);
        gfxSetColourPacked(*textColourGet(0x1f));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        xx = r2 - 8;
        textDrawNumberAligned(xx, y2, 0, 0, n);
        gfxDrawEnd();
    } else {
        s5 = "\x81\x7c\x81\x7c";
        gfxDrawBegin(5);
        gfxSetColourPacked(*textColourGet(0x1f));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        xx = r2 - 8;
        textDrawAligned(xx, (s16)y3, 0, s5);
        gfxDrawEnd();
    }
    if (o->a48 & 1) {
        char buf[8];
        SCALE(-1.0f)
        fn_80291CEC(n, buf, 10);
        t = textWidthEscaped(o->a4c, buf, -1);
        dw = (s16)(t - textWidthEscaped(1.0f, buf, -1));
        t2 = textHeightMeasureEscaped(o->a4c, buf, -1);
        dh = (s16)(t2 - textHeightMeasureEscaped(1.0f, buf, -1));
        gfxDrawBegin(5);
        gfxSetColourPacked(*textColourGet(0x1f));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        gfxSetQuadCorner1Y(o->a4c);
        gfxSetAlpha(255.99f * (o->a4c - 1.0f));
        textDrawNumberAligned((dw >> 1) + xx, y2 - (dh >> 1), 0, 0, n);
        gfxDrawEnd();
        SCALE(1.0f)
        o->a4c -= 0.05f;
        if (o->a4c <= 1.0f) {
            o->a4c = 1.0f;
            o->a48 &= 0xFE;
        }
    }
}
}
