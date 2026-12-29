#include "game/names.h"
#include "hdr.h"
extern "C" {
extern char lbl_8036EF28[];
extern C4 lbl_804CF9CC;
s8 unitWeightBase(void*);
s8 unitWeightEffective(void*);
s8 unitEffectiveMovement(void*);
int unitWeaponRankFor(void*, u8);
int buttonKindToGlyphIndex(u8);
const char* weaponRankTextFromExp(s16);
}
struct UF { u8 p[0xd0]; s16 a[12]; };
struct UO { u8 p[0xf0]; UF* xf0; };
#if TARGET_PC
class WO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
  u32 x4; u8 p8[0xa]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; FE10_P32(UO) x40; u8 p44[2]; s16 x46, x48, x4a, x4c; };
#else
class WO { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(void*); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34();
  u32 x4; u8 p8[0xa]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; UO* x40; u8 p44[2]; s16 x46, x48, x4a, x4c; };
#endif
static inline void ZS(WO* o) { gfxStateBegin(); gfxStateLoadTexture(0, (u16)(o->x38 | 3)); gfxStateEnd(); }
#define TXT(x, y, s) textDrawFormattedSized((s16)(x), (s16)(y), 0x1d, 1, 0, 1.0f, 0.0f, messageTextResolve(s))
static inline void row(s16 x, int y0, const char* s, s8 (*f)(void*), UO* u) {
    int y = y0 - 2;
    TXT(x + 0x8e, y, s);
    gfxDrawBegin(5);
    gfxTextSetOffsetX(1, 2.0f);
    textDrawNumberAligned(x + 0xee, y, 0, 0, f(u));
    gfxDrawEnd();
}
extern "C" void unitStatListDraw(WO* o, void* a) {
/*P*/
    int yb;
    int w;
    int dy2;
    int dy;
    UO* u;
    s16 x;
    int i;
    int yy;
    int h;
    int n;
    int e;
    int y1;
    int rx;
    int ry;
    const char* base;
/*E*/
    u = o->x40;
    o->v34();
    o->v18(a);
    {
    s16 hh = o->x18 - o->x14;
    s16 ww = o->x16 - o->x12;
    o->x46 = 0;
    o->x48 = 0;
    o->x4a = ww;
    o->x4c = hh;
    }
    uiNodeMapPoint(o, &o->x46, &o->x46);
    uiNodeMapPoint(o, &o->x4a, &o->x4a);
    gfxStateBegin();
    gfxSetStateCallback(uiWindowApplyScissor, &o->x46);
    gfxStateEnd();
    ALPHA(-1.0f);
    x = o->x1e;
    yb = o->x20;
    h = o->v30();
    dy = ((s16)h - textLineHeightScaled(-1, 1.0f)) >> 1;
    dy2 = ((s16)h - FONT->v50()) >> 1;
    ZS(o);
    gfxDrawBegin(5);
    y1 = yb + dy;
    gfxSetQuadPos(x, y1);
    gfxSetColourPacked(lbl_804CF9CC);
    gfxTextSetOffsetX(1, 2.0f);
    base = lbl_8036EF28;
    gfxAppendText(messageTextResolve(base + 0x55));
    gfxDrawEnd();
    row(x, y1, base + 0x5e, unitWeightBase, u);
    yy = yb + h;
    row(x, (s16)yy + dy, base + 0x67, unitWeightEffective, u);
    yy += h;
    row(x, (s16)yy + dy, base + 0x6e, unitEffectiveMovement, u);
    yy = (s16)(h + o->x20);
    n = 0;
    for (i = 0; i < 12; i++) {
        w = unitWeaponRankFor(u, i);
        if ((s16)w == 0) continue;
        if (n >= 4) break;
        ry = (s16)(yy + h * (n >> 1));
        rx = (s16)(x + (n & 1) * 0x39);
        e = u->xf0->a[(u8)i];
        FONT->v18(rx + 4, ry + dy2, (u16)buttonKindToGlyphIndex(i));
        ZS(o);
        gfxDrawBegin(5);
        gfxTextSetOffsetX(1, 2.0f);
        {
            int ci = 1;
            if (e <= (s16)w) ci = 0x27;
            gfxSetColourPacked(*textColourGet(ci));
        }
        textDrawAligned(rx + 0x2c, ry + dy, 2, weaponRankTextFromExp(w));
        gfxDrawEnd();
        n++;
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
