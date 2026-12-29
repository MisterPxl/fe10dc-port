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
extern u8 lbl_8041EB20[0x100];
struct PtS { u16 x, y; };
struct Fl2 { s16 x, y; };
void* unitItemListSelectedSlot(void*);
void uiTaskWindowUpdateFirst(void*);
int helpWindowIsOpen(void*);
void helpWindowShowItem(void*, void*, f32, f32);
void helpWindowClose(void*);
void helpWindowOpenForItem(void*, void*, void*, f32, f32);
u32* itemSlotAttrsPtr(void*);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
int convoyExchangeSlotApply(void*);
void soundSfxStart(const char*, f32);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void procScriptGotoState(void*, int);
void uiPagedListScrollClamp(void*, int);
int unitItemListFirstEmptySlot(void*);
int unitItemListNextSlot(void*, int);
}
#if TARGET_PC
class VL { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } PtS v30() { return fe10_vcall_vt<PtS>(this, this->fe10_vt, 0x30); } };
#else
class VL { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual PtS v30(); };
#endif
#if TARGET_PC
class IN { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class IN { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern "C" IN* lbl_804CB5B8;
struct LL { u8 p[0xa]; s16 xa, xc; u8 pe[0x3e]; u8 x4c; u8 p4d[3]; s16 x50; u8 p52[2]; PtS x54; u8 p58[8]; int x60; };
struct LM { u8 p[0xa]; s16 xa, xc; u8 pe[0x43]; u8 x51, x52; u8 p53[0x35]; s16 x88; PtS x8a; };
#if TARGET_PC
struct It { FE10_P32(void) x0; u8 x4; u8 q:2; u8 b:1; u8 p:5; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct It { void* x0; u8 x4; u8 p:5; u8 b:1; u8 q:2; };
#endif
#if TARGET_PC
struct OO { u8 p[0x4c]; FE10_P32(LL) x4c; u8 p50[4]; FE10_P32(LM) x54; };
#else
struct OO { u8 p[0x4c]; LL* x4c; u8 p50[4]; LM* x54; };
#endif
static inline BOOL blk(void) {
    u32 f1 = *(volatile u32*)&lbl_804CB700;
    u32 f2 = *(volatile u32*)&lbl_804CB700;
    BOOL b = FALSE;
    if ((f1 & 0x10) && !(f2 & 0x20)) b = TRUE;
    return b;
}
static inline PtS getP(LL* l) { return ((VL*)l)->v30(); }
extern "C" void tradeItemListCursorReturn(OO* a) {
    /*P*/
    LM* m;
    LL* l;
    /*E*/
    l = a->x4c;
    m = a->x54;
    uiSlideTaskMoveEntryToEnd(a, l);
    l->x60 = 1;
    {
    int k = unitItemListFirstEmptySlot(l);
    if ((s16)k >= 0) l->x50 = k;
    else l->x50 = unitItemListNextSlot(l, 0);
    }
    {
    PtS r = m->x8a;
    int dx = m->xa - l->xa;
    int dy = m->xc - l->xc;
    r.x = (s16)r.x + dx;
    r.y = (s16)r.y + dy;
    l->x54 = r;
    l->x4c = 1;
    }
}
static inline void back(OO* o, LL* l, LM* m) {
    PtS r = l->x54;
    int dx = l->xa - m->xa;
    int dy = l->xc - m->xc;
    r.x = (s16)r.x + dx;
    r.y = (s16)r.y + dy;
    m->x8a = r;
}
static inline void a1(LL* l, It* it) { PtS p = getP(l); Fl2 q = *(Fl2*)&p; helpWindowShowItem(lbl_8041EB20, it, q.x, q.y); }
static inline void a2(LL* l, OO* o) { PtS p = getP(l); Fl2 q = *(Fl2*)&p; procBasePopupHelpSpawn(lbl_8036F03C + 0xe5, o, q.x, q.y); }
static inline void a3(LL* l, OO* o, It* it) { PtS p = getP(l); Fl2 q = *(Fl2*)&p; helpWindowOpenForItem(lbl_8041EB20, o, it, q.x, q.y); }
extern "C" void convoyExchangeSlotRun(OO* o) {
    /*P*/
    LM* m;
    LL* l;
    It* it;
    u32 k;
    int z;
    int bb;
/*E*/
    l = o->x4c;
    m = o->x54;
    it = (It*)unitItemListSelectedSlot(l);
    uiTaskWindowUpdateFirst(o);
    if (it != unitItemListSelectedSlot(l)) {
        it = (It*)unitItemListSelectedSlot(l);
        if (helpWindowIsOpen(lbl_8041EB20)) {
            if (it && it->x0) {
                a1(l, it);
            } else {
                helpWindowClose(lbl_8041EB20);
            }
        }
    }
    if (blk()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && it && !helpWindowIsOpen(lbl_8041EB20)) {
        if (itemSlotAttrsPtr(it)[1] & 4) goto msg;
        bb = 1;
        if ((itemSlotAttrsPtr(it)[0] & 0x1000000) == 0 && it->b == 0) bb = 0;
        if (bb) {
msg:
            a2(l, o);
            return;
        }
        if (!convoyExchangeSlotApply(o)) {
            soundSfxStart(lbl_8036F03C + 0xf3, 0.0f);
            return;
        }
        z = 0;
        m->x52 = z;
        back(o, l, m);
        uiSlideTaskMoveEntryToEnd(o, m);
        l->x60 = z;
        l->x4c = z;
        m->x51 = 1;
        procScriptGotoState(o, 0xf);
        soundSfxStart(lbl_8036F03C + 0x2b, 0.0f);
    } else if ((k & 0x2000) && !helpWindowIsOpen(lbl_8041EB20) && it && it->x0) {
        a3(l, o, it);
        *(u32*)lbl_8041EB20 |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(lbl_8041EB20)) {
        helpWindowClose(lbl_8041EB20);
    } else if ((k & 0x800) && !helpWindowIsOpen(lbl_8041EB20)) {
        z = 0;
        m->x52 = z;
        uiPagedListScrollClamp(m, m->x88);
        back(o, l, m);
        uiSlideTaskMoveEntryToEnd(o, m);
        l->x60 = z;
        l->x4c = z;
        m->x51 = 1;
        procScriptGotoState(o, 0xf);
        soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
    }
}
