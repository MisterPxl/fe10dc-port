#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
struct XY { s16 x, y; };
struct Ms { u8 p[8]; s16 a8; u8 pa[0x5a]; C4 c; };
#if TARGET_PC
struct Ef { u8 p[0x30]; FE10_P32(Ms) a30; };
#else
struct Ef { u8 p[0x30]; Ms* a30; };
#endif
void* convoyListForCurrentArmy(void);
#if TARGET_PC
FE10_PROTO void itemListStoreByNameDiscardingCheapest(void*, p32arg);
#else
void itemListStoreByNameDiscardingCheapest(void*, int);
#endif
#if TARGET_PC
FE10_PROTO int shopItemOwnedCount(ptr32<const void>);
#else
int shopItemOwnedCount(void*);
#endif
void fn_80291CEC(int, char*, int);
int textWidthEscaped(f32, const char*, int);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
#if TARGET_PC
FE10_PROTO Ef* effectNodeCreateByNameOnScreen(const char*, p32arg);
#else
Ef* effectNodeCreateByNameOnScreen(const char*, int);
#endif
void uiNodeMapPoint(void*, XY*, XY*);
void effectSetPosition(Ef*, f32, f32, f32);
void effectSetUniformSize(Ef*, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxSetAlphaScale(int);
void gfxSetRgbScale(int);
void gfxClearStateCallback(void);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
#if TARGET_PC
void drawStateCallbackSetAlt(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSetAlt(void*, void*);
#endif
#if TARGET_PC
FE10_PROTO void uiTexObjectSelect(ptr32<const void>);
FE10_PROTO void uiTexObjectSelectNext(ptr32<const void>, int);
#else
void uiTexObjectSelect(void*);
void uiTexObjectSelectNext(void*, int);
#endif
void textDrawFormattedSimple(int, int, int, const char*, ...);
f32 uiWindowChainAlpha(void*);
f32 uiWindowChainBrightness(void*);
#if TARGET_PC
FE10_PROTO void forgeCardPanelDrawScaled(void* p, void* a, ptr32<const void>, ptr32<const void>, f32 t);
#else
void forgeCardPanelDrawScaled(void* p, void* a, void* b, void* c, f32 t);
#endif
extern char lbl_80371974[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct MP { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; u8 p28[0x1c]; FE10_P32(int) a44; u8 a48; u8 p49[3]; f32 a4c; };
#else
struct MP { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; u8 p28[0x1c]; int* a44; u8 a48; u8 p49[3]; f32 a4c; };
#endif
static inline s16 mW(MP* o) { return o->ix1 - o->ix0; }
static inline void setC(Ms* m, C4 t) { m->c.r = t.r; m->c.g = t.g; m->c.b = t.b; m->c.a = t.a; }
void forgeParamUpApply(MP* o, s8 d) {
    if (d < 0) d = 0;
    if (d != 0 && convoyListForCurrentArmy() != NULL) {
/*P*/
        int n;
        int* p;
        s16 y;
        s16 x;
        s16 w;
        int i;
/*E*/
        p = o->a44;
        if (p != NULL) {
            o->a48 |= 1;
            x = o->tx;
            y = o->ty;
            w = mW(o) - x * 2;
            o->a4c = 2.0f;
            shopItemOwnedCount(p);
            n = d;
            for (i = 0; i < n; i++) {
                itemListStoreByNameDiscardingCheapest(convoyListForCurrentArmy(), *p);
            }
            {
                char buf[8];
                s16 sw;
                s16 tx;
                s16 ty;
                fn_80291CEC(shopItemOwnedCount(o->a44), buf, 10);
                sw = textWidthEscaped(1.0f, buf, -1);
                tx = x + w - 8 - (sw >> 1);
                ty = y + 0x46;
                {
                    Ef* e = effectNodeCreateByNameOnScreen(lbl_80371974 + 0x121, 4);
                    XY in;
                    XY out;
                    in.x = tx;
                    in.y = ty;
                    uiNodeMapPoint(o, &out, &in);
                    effectSetPosition(e, out.x, out.y, 0.0f);
                    e->a30->a8 = o->a26 - 3.0f;
                }
                {
                    Ef* e = effectNodeCreateByNameOnScreen(lbl_80371974 + 0x12c, 4);
                    XY in;
                    XY out;
                    XY in2;
                    XY out2;
                    C4 c;
                    in.x = tx;
                    in.y = ty;
                    uiNodeMapPoint(o, &out, &in);
                    in2.x = tx + 0x18;
                    in2.y = ty - 7;
                    uiNodeMapPoint(o, &out2, &in2);
                    effectSetPosition(e, out2.x, out2.y, 0.0f);
                    e->a30->a8 = o->a26 - 3.0f;
                    effectSetUniformSize(e, 0.05f);
                    {
                        Ms* m = e->a30;
                        c.a = 0xff;
                        c.r = m->c.r;
                        c.g = m->c.g;
                        c.b = m->c.b;
                        setC(m, c);
                    }
                }
            }
        }
    }
}
#if TARGET_PC
struct N3 { u8 p[0x30]; f32 sy, sz; u8 p38[4]; FE10_P32(N3) parent; };
#else
struct N3 { u8 p[0x30]; f32 sy, sz; u8 p38[4]; N3* parent; };
#endif
#if TARGET_PC
struct LY { FE10_P32(void) o; f32 a4; };
#else
struct LY { void* o; f32 a4; };
#endif
#if TARGET_PC
class FX { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(N3) parent; u8 a40; u8 p41[3]; f32 a44; FE10_P32(LY) a48; };
#else
class FX { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; N3* parent; u8 a40; u8 p41[3]; f32 a44; LY* a48; };
#endif
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    N3* p; N3* q; N3* r; N3* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
void forgeCardPanelDrawSetup(FX* o) {
    f32 e, d, b, a;
    u8 buf[0x20];
    LY* l;
    o->v18();
    l = o->a48;
    l->o = o;
    l->a4 = o->a44;
    gfxStateBegin();
    if (90.0f <= l->a4 && l->a4 < 270.0f) {
        uiTexObjectSelect(buf);
    } else {
        uiTexObjectSelectNext(buf, (s8)o->a40);
    }
    gfxStateLoadTexture((int)buf, (u16)(o->flags | 0x411));
    CHAIN(o, sy, uiWindowChainAlpha, a, b, d, e)
    gfxSetAlphaScale((u8)(255.99f * a));
    CHAIN(o, sz, uiWindowChainBrightness, e, d, b, a)
    gfxSetRgbScale((u8)(128.99f * e));
    gfxStateEnd();
    gfxDrawBegin(0xc);
    drawStateCallbackSetAlt(forgeCardPanelDrawScaled, l);
    gfxDrawEnd();
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
}
