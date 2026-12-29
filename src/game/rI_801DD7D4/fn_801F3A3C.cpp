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
extern char lbl_8036F03C[];
extern u8 lbl_803CA870[0x10];
struct W;
struct Pu { u16 x, y; };
struct Fl2 { s16 x, y; };
void* unitListWindowEntryAtCursor(void*);
void uiTaskWindowUpdateFirst(void*);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
int unitInventoryIsEmpty(void*);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
void soundSfxStart(const char*, f32);
#if TARGET_PC
FE10_PROTO void procBaseXinfoSpawn(void*, void*, p32arg);
#else
void procBaseXinfoSpawn(void*, void*, int);
#endif
void gridCursorToCellScrolling(W*, int);
void uiBrightnessTaskCreate(void*, W*, int, f32);
void uiSlideTaskCreateModeC(void*, W*, void*, int);
void uiTaskWindowRemove(void*, W*, int);
f32 uiWindowChainBrightness(W*);
}
#if TARGET_PC
class VI { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } Pu v3C() { return fe10_vcall_vt<Pu>(this, this->fe10_vt, 0x3C); } };
#else
class VI { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(void*); virtual void v38(); virtual Pu v3C(); };
#endif
#if TARGET_PC
class IN { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class IN { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern "C" IN* lbl_804CB5B8;
#if TARGET_PC
struct SA { u8 p[0x40]; FE10_P32(VI) x40; u8 p44[0xc]; FE10_P32(VI) x50; u8 p54[0x18]; u8 x6c; };
#else
struct SA { u8 p[0x40]; VI* x40; u8 p44[0xc]; VI* x50; u8 p54[0x18]; u8 x6c; };
#endif
static inline BOOL blk(void) {
    u32 f1 = *(volatile u32*)&lbl_804CB700;
    u32 f2 = *(volatile u32*)&lbl_804CB700;
    BOOL b = FALSE;
    if ((f1 & 0x10) && !(f2 & 0x20)) b = TRUE;
    return b;
}
static inline Pu getP(VI* w) { return w->v3C(); }
static inline void msgAt(VI* w, const char* s, void* o) {
    Pu r = getP(w);
    Fl2 q = *(Fl2*)&r;
    procBasePopupHelpSpawn(s, o, q.x, q.y);
}
extern "C" void tradePartnerPickRun(SA* o) {
    /*P*/
    VI* v;
    VI* w;
    void* it;
/*E*/
    w = o->x40;
    v = o->x50;
    it = unitListWindowEntryAtCursor(w);
    uiTaskWindowUpdateFirst(o);
    if (it != unitListWindowEntryAtCursor(w)) {
        it = unitListWindowEntryAtCursor(w);
        v->v34(it);
    }
    if (blk()) return;
    {
    u32 k = lbl_804CB5B8->v48();
    if ((k & 0x400) && it) {
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)(lbl_803CA870))) == it)
#else
        if (*(void**)lbl_803CA870 == it)
#endif
        {
            msgAt(w, lbl_8036F03C + 0x78, o);
        }
#if TARGET_PC
        else if (unitInventoryIsEmpty(((void*)fe10_p32(*(u32*)(lbl_803CA870)))) && unitInventoryIsEmpty(it))
#else
        else if (unitInventoryIsEmpty(*(void**)lbl_803CA870) && unitInventoryIsEmpty(it))
#endif
        {
            msgAt(w, lbl_8036F03C + 0x86, o);
        } else {
#if TARGET_PC   /* 32-bit slots (Wii layout) */
            ((u32*)lbl_803CA870)[1] = fe10_c32(it);
#else
            ((void**)lbl_803CA870)[1] = it;
#endif
            nodeUnblock(o);
            soundSfxStart(lbl_8036F03C + 0x2b, 0.0f);
        }
    } else if ((k & 0x2000) && it) {
        procBaseXinfoSpawn(it, o, 1);
        o->x6c = 0xb;
        procScriptGotoState(o, 0x2d);
    } else if ((k & 0x1000) && it) {
        procScriptGotoState(o, 0xe);
        soundSfxStart(lbl_8036F03C + 0x94, 0.0f);
    } else if (k & 0x800) {
        procScriptGotoState(o, 0xc);
        soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
    }
    }
}
#if TARGET_PC
struct W { u8 p[0xa]; s16 xa, xc; u8 pe[0x34 - 0xe]; f32 x34; u8 p38[4]; FE10_P32(W) x3c; u8 p40[0x11]; u8 x51; u8 p52[2]; s16 x54; u8 p56[0x26]; int x7c, x80; };
#else
struct W { u8 p[0xa]; s16 xa, xc; u8 pe[0x34 - 0xe]; f32 x34; u8 p38[4]; W* x3c; u8 p40[0x11]; u8 x51; u8 p52[2]; s16 x54; u8 p56[0x26]; int x7c, x80; };
#endif
#if TARGET_PC
class RC { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RC { public: virtual void v08(int); int rc; };
#endif
#if TARGET_PC
struct SB { u8 p[0x40]; FE10_P32(W) x40; u8 p44[0xc]; FE10_P32(W) x50; FE10_P32(W) x54; FE10_P32(W) x58; };
#else
struct SB { u8 p[0x40]; W* x40; u8 p44[0xc]; W* x50; W* x54; W* x58; };
#endif
struct Ps { s16 x, y; };
#define REL(f) { RC* p = (RC*)o->f; if (p) { if (--p->rc == 0 && p) p->v08(1); o->f = 0; } }
extern "C" void itemTradeScreenTearDown(SB* o) {
    /*P*/
    W* a;
    f32 k;
    f32 v4;
    f32 v3;
    f32 v2;
    f32 v1;
/*E*/
    a = o->x40;
    gridCursorToCellScrolling(a, a->x54);
    a->x51 = 0;
    a->x7c = 0;
    a->x80 = 0;
    {
    W* w1 = a;
    v1 = w1->x34;
    if (w1->x3c) {
        W* w2 = w1->x3c;
        v2 = w2->x34;
        if (w2->x3c) {
            W* w3 = w2->x3c;
            v3 = w3->x34;
            if (w3->x3c) {
                W* w4 = w3->x3c;
                v4 = w4->x34;
                if (w4->x3c) v4 *= uiWindowChainBrightness(w4->x3c);
                v3 *= v4;
            }
            v2 *= v3;
        }
        v1 *= v2;
    }
    k = v1;
    }
    { f32 one = 0.5f; if (one != k) uiBrightnessTaskCreate(o, a, 0, one); }
    {
    s16 y = o->x50->xc;
    Ps t;
    t.x = 0x18c;
    t.y = y;
    uiSlideTaskCreateModeC(o, o->x50, &t, 1);
    }
    REL(x50);
    uiTaskWindowRemove(o, o->x54, 0);
    REL(x54);
    uiTaskWindowRemove(o, o->x58, 0);
    REL(x58);
}
