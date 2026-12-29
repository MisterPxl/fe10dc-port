#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
extern u8 lbl_8041EB20[];
extern char lbl_8036F03C[];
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
void soundSfxStart(const char*, f32);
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
struct SS { u8 p[0x50]; u8 x50, x51, x52; u8 p53[0x70 - 0x53]; s16 cur[12]; s16 x88; u8 p8a[0xe]; RG l[12]; };
struct Hd { u8 p[0x40]; int x40; int x44; };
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
static inline Ps getPr(W* w) { Ps r = w->v48(); return r; }
static inline void help(void* o, const char* const& s) {
    void* w = uiTaskWindowFindById(o, -0x1000, 0);
#if TARGET_PC
    if (w) *(u32*)((u8*)w + 0x64) = fe10_c32((const void*)s);   /* help text: 32-bit slot */
#else
    if (w) *(const char**)((u8*)w + 0x64) = s;
#endif
}
#if TARGET_PC
struct Sc { u8 p[0x54]; FE10_P32(W) x54; FE10_P32(Hd) x58; };
#else
struct Sc { u8 p[0x54]; W* x54; Hd* x58; };
#endif
extern "C" {
#if TARGET_PC
FE10_PROTO u32* itemSlotAttrsPtr(p32arg);
#else
u32* itemSlotAttrsPtr(int);
#endif
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
#if TARGET_PC   /* unit command state: +0 unit, +4 ... are 32-bit Wii slots (an 8-byte read crashed in 1-5) */
extern u32 lbl_803CA870[];
#define CMDUNIT() fe10_p32(lbl_803CA870[0])
#else
extern void* lbl_803CA870[];
#define CMDUNIT() (lbl_803CA870[0])
#endif
extern u8 lbl_804CA990[8];
int unitEquippedWeaponIndex(void*);
void unitEquipWeapon(void*, int);
void unitAnimRecordStartByName(void*, void*, int, int, int);
#if TARGET_PC
FE10_PROTO void unitPanelModelAttach(void*, p32arg);
#else
void unitPanelModelAttach(void*, int);
#endif
}
#if TARGET_PC
struct Sc2 { u8 p[0x44]; FE10_P32(Hd) x44; u8 p48[0xc]; FE10_P32(W) x54; FE10_P32(Hd) x58; };
#else
struct Sc2 { u8 p[0x44]; Hd* x44; u8 p48[0xc]; W* x54; Hd* x58; };
#endif
static inline void setI3(Hd* h, int t) { h->x44 = t; if (h->x44 == 0) h->x40 = 0; }
static inline Ps getPr2(W* w) { Ps r = w->v48(); return r; }
static inline BOOL fA(int id) { return *itemSlotAttrsPtr(id) & 0x1000000; }
#if TARGET_PC   /* id is a 32-bit Wii address (item slot): rebase into the window, no sign extension */
static inline BOOL fB(int id) { return (((u8*)fe10_p32((u32)id))[5] >> 2) & 1; }
#else
static inline BOOL fB(int id) { return (((u8*)id)[5] >> 2) & 1; }
#endif
static inline BOOL isOk(int* a) { int id = a[0]; BOOL ok; ok = fA(id) || fB(id); return ok; }
static inline void flush(Sc2* o) {
    s8 v = unitEquippedWeaponIndex(CMDUNIT());
    if (v < 0) unitEquipWeapon(CMDUNIT(), -1);
    {
    void* p = CMDUNIT();
    if (p) unitAnimRecordStartByName(p, lbl_804CA990, 4, 0, 0);
    }
    {
    Hd* g = o->x44;
    if (g && g->x40) unitPanelModelAttach(g, g->x40);
    }
}
extern "C" void itemTradeListRun(Sc2* o) {
/*P*/
    W* b;
    Hd* h;
    int* a;
    u32 e;
/*E*/
    b = o->x54;
    h = o->x58;
    a = curVal(b);
    if (a) {
        help(o, lbl_8036F03C + 0xb0);
    } else {
        help(o, lbl_8036F03C + 0xca);
    }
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
    if (a) { h->x40 = a[1]; setI3(h, a[0]); } else { h->x40 = 0; setI3(h, 0); }
    if (((SS*)b)->x50 == 0 && !inputBlocked()) {
        e = lbl_804CB5B8->v48();
        if ((e & 0x400) && a && !helpWindowIsOpen(lbl_8041EB20)) {
            if ((itemSlotAttrsPtr(a[0])[1] & 4) || isOk(a)) {
                Ps q = getPr(b);
                procBasePopupHelpSpawn(lbl_8036F03C + 0xe5, o, q.x, q.y);
            } else {
                if (a[1] == 0) {
                    ((SS*)b)->x52 = 1;
                    {
                    int i = b->v34();
                    ((SS*)b)->x88 = ((SS*)b)->cur[i];
                    }
                    ((SS*)b)->x51 = 0;
                    procScriptGotoState(o, 0x10);
                } else {
                    flush(o);
                    ((int*)lbl_803CA870)[1] = a[1];
                    procScriptGotoState(o, 0x11);
                }
                soundSfxStart(lbl_8036F03C + 0x2b, 0.0f);
            }
        } else if ((e & 0x2000) && !helpWindowIsOpen(lbl_8041EB20) && a) {
            Ps q = getPr(b);
            helpWindowOpenForItem(lbl_8041EB20, o, *a, q.x, q.y);
            *(u32*)lbl_8041EB20 |= 2;
        } else if ((e & 0x1000) && !helpWindowIsOpen(lbl_8041EB20)) {
            flush(o);
            procScriptGotoState(o, 10);
            soundSfxStart(lbl_8036F03C + 0x94, 0.0f);
        } else if ((e & 0x2800) && helpWindowIsOpen(lbl_8041EB20)) {
            helpWindowClose(lbl_8041EB20);
        } else if ((e & 0x800) && !helpWindowIsOpen(lbl_8041EB20)) {
            flush(o);
            procScriptGotoState(o, 0x12);
            soundSfxStart(lbl_8036F03C + 0x3b, 0.0f);
        }
    }
}
