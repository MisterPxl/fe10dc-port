#include "game/names.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
struct C4 { u8 r, g, b, a; };
int textLineHeightScaled(int, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
void textDrawAligned(int, int, int, const char*);
void scrollListRowFrameDraw(int, int, int, int);
const char* messageTextResolve(const char*);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
void textDrawFormattedSimple(int, int, int, const char*, ...);
C4* textColourGet(int i);
void gfxSetColourPacked(C4);
void textDrawNumberAligned(int, int, int, int, int);
u32* uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
}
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
#define FONT ((DV*)lbl_803E7290)
#if TARGET_PC
class WV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class WV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
#endif
static inline void ALPHA(f32 f) { gfxStateBegin(); gfxDepthAdd(f); gfxStateEnd(); }

extern "C" {
extern char lbl_8036F328[];
extern u8 lbl_803CAB38[];
int textWidthEscaped(const char*, f32, int);
void uiTextDrawColour(int, int, int, const char*, ...);
int shopItemOwnedCountOfRow(void*);
int gameDataMoneyGet(void*);
void gfxTextSetOffsetXColour(int, void*, f32);
const char* personDisplayName(void*);
void* unitGetFaceId(void*);
void* portraitCardCreate(void*, int);
void faceMiniIconDraw(int, int, u8, void*, int);
void faceReleaseAlt(void*);
struct Nd;
f32 uiWindowChainAlpha(Nd*);
}
#if TARGET_PC
struct Nd { u8 p[0x30]; f32 x30, x34; u8 p38[4]; FE10_P32(Nd) x3c; };
#else
struct Nd { u8 p[0x30]; f32 x30, x34; u8 p38[4]; Nd* x3c; };
#endif
#if TARGET_PC
class WU { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } u32 x4; u8 p8[0x16]; s16 x1e, x20; u8 p22[0x16]; u32 x38; u8 p3c[0x4]; FE10_P32(struct UX) x40; int x44; };
#else
class WU { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); u32 x4; u8 p8[0x16]; s16 x1e, x20; u8 p22[0x16]; u32 x38; u8 p3c[0x4]; struct UX* x40; int x44; };
#endif
#if TARGET_PC
struct UX { u8 p[0xec]; FE10_P32(void) xec; };
#else
struct UX { u8 p[0xec]; void* xec; };
#endif
extern "C" void convoyCaptionPanelDrawContent(WU* o) {
/*P*/
    int xr;
    const char* b0;
    int y;
    int y2;
    int x;
    const char* s0;
    const char* b1;
    const char* b2;
    int xq;
    const char* s2;
    const char* d;
    s16 w2;
    int y1;
    s16 w1;
    const char* s1;
/*E*/
    o->v18();
    {
    int a = 0x1c - textLineHeightScaled(-1, 1.0f);
    a = (a + 0xa) >> 1;
    x = o->x1e + 0x68;
    y = a + o->x20;
    }
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->x38 | 3));
    gfxStateEnd();
    b0 = lbl_8036F328;
    textDrawFormattedSimple((s16)x, (s16)y, 0x1e, messageTextResolve(b0 + 0x8b));
    if (o->x44 == 0) {
        s0 = b0 + 0x25;
    } else if (o->x40) {
        s0 = personDisplayName(o->x40->xec);
    } else {
        s0 = messageTextResolve(b0 + 0x9d);
    }
    {
    int w0 = textWidthEscaped(s0, 1.0f, -1);
    xr = (s16)x + 0xbc;
    uiTextDrawColour((s16)(xr - (s16)w0), (s16)y, 0x1f, s0);
    }
    y1 = y + 0x1c;
    s1 = messageTextResolve(lbl_8036F328);
    w1 = textWidthEscaped(s1, 1.0f, -1);
    b1 = lbl_8036F328;
    textDrawFormattedSimple((s16)x, (s16)y1, 0x1e, messageTextResolve(b1 + 0x12));
    textDrawFormattedSimple((s16)(xr - w1), (s16)y1, 0x1e, s1);
    if (o->x44) {
        gfxDrawBegin(5);
        gfxSetColourPacked(*textColourGet(0x1f));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        {
#if TARGET_PC   /* x44: 32-bit address of the item slot (convoy items lie at 0x84..: no sign extension) */
        int v = shopItemOwnedCountOfRow(fe10_p32((u32)o->x44));
#else
        int v = shopItemOwnedCountOfRow((void*)o->x44);
#endif
        xq = (s16)x + 0xb4;
        textDrawNumberAligned(xq - w1, (s16)y1, 0, 0, v);
        }
        gfxDrawEnd();
    } else {
        int dw;
        d = b1 + 0x25;
        dw = textWidthEscaped(d, 1.0f, -1);
        xq = (s16)x + 0xb4;
        uiTextDrawColour((s16)((xq - w1) - (s16)dw), (s16)y1, 0x1f, d);
    }
    y2 = y1 + 0x1c;
    b2 = lbl_8036F328;
    s2 = messageTextResolve(b2 + 0x2c);
    w2 = textWidthEscaped(s2, 1.0f, -1);
    textDrawFormattedSimple((s16)x, (s16)y2, 0x1e, messageTextResolve(b2 + 0x3f));
    textDrawFormattedSimple((s16)(xr - w2), (s16)y2, 0x1e, s2);
    gfxDrawBegin(5);
    gfxSetColourPacked(*textColourGet(0x1f));
    gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
    textDrawNumberAligned(xq - w2, (s16)y2, 0, 0, gameDataMoneyGet(lbl_803CAB38));
    gfxDrawEnd();
    if (o->x44 && o->x40) {
        void* m = portraitCardCreate(unitGetFaceId(o->x40), 0);
        f32 v1;
        f32 v2;
        f32 v3;
        f32 v4;
        Nd* w1 = (Nd*)o;
        v1 = w1->x30;
        if (w1->x3c) {
            Nd* w2 = w1->x3c;
            v2 = w2->x30;
            if (w2->x3c) {
                Nd* w3 = w2->x3c;
                v3 = w3->x30;
                if (w3->x3c) {
                    Nd* w4 = w3->x3c;
                    v4 = w4->x30;
                    if (w4->x3c) v4 *= uiWindowChainAlpha(w4->x3c);
                    v3 *= v4;
                }
                v2 *= v3;
            }
            v1 *= v2;
        }
        faceMiniIconDraw(0x16, 0x11, (u8)(int)(255.99f * v1), m, 0);
        faceReleaseAlt(m);
    }
}
