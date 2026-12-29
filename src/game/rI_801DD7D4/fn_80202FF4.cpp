#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
extern u8 lbl_8041EB20[];
extern u8 lbl_8036FBC0[];
struct Ps { s16 x, y; };
void uiTaskWindowUpdateFirst(void*);
int helpWindowIsOpen(void*);
void helpWindowClose(void*);
#if TARGET_PC
FE10_PROTO void helpWindowShowItem(void*, p32arg, f32, f32);
FE10_PROTO void helpWindowOpenForItem(void*, void*, p32arg, f32, f32);
#else
void helpWindowShowItem(void*, int, f32, f32);
void helpWindowOpenForItem(void*, void*, int, f32, f32);
#endif
void* uiTaskWindowFindById(void*, int, int);
void soundSfxStart(void*, f32);
#if TARGET_PC
FE10_PROTO u32* itemSlotAttrsPtr(p32arg);
FE10_PROTO int itemSlotSellPrice(p32arg);
#else
u32* itemSlotAttrsPtr(int);
int itemSlotSellPrice(int);
#endif
void messageArgSetInt(int, int);
#if TARGET_PC
FE10_PROTO void talkWindowResetForMessage(p32arg);
#else
void talkWindowResetForMessage(int);
#endif
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
}
#if TARGET_PC
class Pad { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } };
#else
class Pad { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual int v3C(); virtual void v40(); virtual void v44(); virtual int v48(); };
#endif
extern "C" Pad* lbl_804CB5B8;
#if TARGET_PC
struct LN { FE10_P32(LN) prev; FE10_P32(LN) next; u8 val[4]; };
#else
struct LN { LN* prev; LN* next; u8 val[4]; };
#endif
#if TARGET_PC
struct RG { int size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct RG { int size; LN* prev; LN* next; };
#endif
#if TARGET_PC
struct W { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } Ps v48() { return fe10_vcall_vt<Ps>(this, this->fe10_vt, 0x48); } };
#else
struct W { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual Ps v48(); };
#endif
struct SS { u8 p[0x50]; u8 x50, x51; u8 p52[0x68 - 0x52]; s16 cur[12]; u8 p80[8]; RG l[12]; };
struct Hd { u8 p[0x40]; int x40; int x44; };
struct Ctx { u8 p[0x10]; int x10; int x14; u8 p18[0x34-0x18]; int x34; };
#if TARGET_PC
struct Sc { u8 p[0x40]; FE10_P32(W) x40; u8 p44[4]; FE10_P32(Ctx) x48; };
#else
struct Sc { u8 p[0x40]; W* x40; u8 p44[4]; Ctx* x48; };
#endif
static inline LN* adv(LN* p, s16 n) {
    if (n >= 0) {
        for (s16 k = n; k > 0; k--) p = p->next;
    } else {
        for (s16 k = n; k < 0; k++) p = p->prev;
    }
    return p;
}
static inline int* curVal(W* b) {
    int i = b->v34();
    SS* s = (SS*)b;
    s16* c = &s->cur[i];
    RG* r = &s->l[i];
    if (r->size == 0) return 0;
    return (int*)adv(r->next, *c)->val;
}
static inline void setX(void* o, void* w, s16 x, int f) { s16 yy = *(s16*)((u8*)w + 0xc); Ps t; t.x = x; t.y = yy; uiSlideTaskCreateModeC(o, w, &t, f); }
static inline void setX2(void* o, void* w, s16 x, int f) { setX(o, w, x, f); }
static inline void setX3(void* o, void* w, s16 x, int f) { setX2(o, w, x, f); }
struct PC : Ps { PC(s16 a, s16 b) { x = a; y = b; } };
static inline Ps mkp(s16 a, s16 b) { Ps t; t.x = a; t.y = b; return t; }
static inline void mv(void* o, void* w, Ps t, int f) { uiSlideTaskCreateModeC(o, w, &t, f); }
static inline void mvr(void* o, void* w, const Ps& t, int f) { uiSlideTaskCreateModeC(o, w, (Ps*)&t, f); }
static inline void mv2(void* o, void* w, s16 x, s16 y, int f) { Ps t; t.x = x; t.y = y; uiSlideTaskCreateModeC(o, w, &t, f); }
static inline Ps getPr(W* w) { Ps r = w->v48(); return r; }
static inline BOOL fA(int id) { return *itemSlotAttrsPtr(id) & 0x20000; }
#if TARGET_PC   /* id: 32-bit Wii address of the item slot (convoy slots at 0x84..: no sign extension) */
static inline BOOL fB(int id) { return (((u8*)fe10_p32((u32)id))[5] >> 4) & 1; }
#else
static inline BOOL fB(int id) { return (((u8*)id)[5] >> 4) & 1; }
#endif
static inline Ps getP(W* w) { return w->v48(); }
static inline BOOL isOk(int id) { return fA(id) || fB(id); }
static inline void chk(int id, BOOL& r) { r = fA(id) || fB(id); }
static inline void act(Sc* o, int id) {
    BOOL ok;
            soundSfxStart(lbl_8036FBC0 + 0x24, 0.0f);
            chk(id, ok);
            if (ok) {
                talkWindowResetForMessage(o->x48->x14);
                {
                int s = o->x48->x34;
                void* w = uiTaskWindowFindById(o, -0x1000, 0);
                if (w) *(int*)((u8*)w + 0x64) = s;
                }
                procScriptGotoState(o, 10);
            } else {
                messageArgSetInt(0, itemSlotSellPrice(id));
                talkWindowResetForMessage(o->x48->x10);
                nodeUnblock(o);
            }
}
extern "C" void sellShopSellListRun(Sc* o) {
/*P*/
    W* b;
    int* a;
    Hd* h;
    u32 e;
/*E*/
    b = o->x40;
    a = curVal(b);
    ((SS*)b)->x51 = 1;
    uiTaskWindowUpdateFirst(o);
    if (a != curVal(b)) {
        a = curVal(b);
        if (helpWindowIsOpen(lbl_8041EB20)) {
            if (a) {
                Ps q = getPr(b);
                helpWindowShowItem(lbl_8041EB20, *a, q.x, q.y);
            } else {
                helpWindowClose(lbl_8041EB20);
            }
        }
    }
    h = (Hd*)uiTaskWindowFindById(o, 2, 0);
    h->x40 = a ? a[1] : 0;
    h->x44 = a ? a[0] : 0;
    if (((SS*)b)->x50 == 0 && !inputBlocked()) {
        e = lbl_804CB5B8->v48();
        if ((e & 0x400) && a && !helpWindowIsOpen(lbl_8041EB20)) {
            act(o, a[0]);
        } else if ((e & 0x2000) && !helpWindowIsOpen(lbl_8041EB20) && a) {
            Ps q = getPr(b);
            helpWindowOpenForItem(lbl_8041EB20, o, *a, q.x, q.y);
            *(u32*)lbl_8041EB20 |= 2;
        } else if ((e & 0x2800) && helpWindowIsOpen(lbl_8041EB20)) {
            helpWindowClose(lbl_8041EB20);
        } else if ((e & 0x800) && !helpWindowIsOpen(lbl_8041EB20)) {
            ((SS*)b)->x51 = 0;
            mv2(o, h, 0x144, *(s16*)((u8*)h + 0xc), 0);
            procScriptGotoState(o, 11);
            soundSfxStart(lbl_8036FBC0 + 0x34, 0.0f);
        }
    }
}
