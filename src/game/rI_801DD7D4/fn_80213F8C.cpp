#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#ifndef FE10_SLOT   /* MWCC: the plain slot read (fe10/endian.h has the host one) */
#define FE10_SLOT(T, lv) *(T**)&lv
#endif
#pragma auto_inline off
extern "C" {
void* fn_80079150(u32);
void uiSlideTaskInsertEntry(void*, void*);
void* unitListWindowEntryAtCursor(void*);
void* textColourGet(int);
extern u8 lbl_8038CB1C[], lbl_8038CAF0[], lbl_8038CD00[], lbl_8038F588[], lbl_8038C294[], lbl_8038C260[];
extern u8 lbl_8038C9C8[], lbl_8038F4F8[], lbl_8038F740[], lbl_8038F4C0[];
void unitHasSupportAvailable(void* p);
#if TARGET_PC   /* team array (rH Team: head/tail/n, 12 bytes): 32-bit slots */
extern ptr32<void>* lbl_804CB814;
#else
extern void** lbl_804CB814;
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF {
    FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; FE10_P32(void) a3c;
};
#else
struct WF {
    void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; void* a3c;
};
#endif
static inline void wfInit(WF* w, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    w->rc = 0;
    w->vt = lbl_8038CB1C;
    w->id = -1;
    w->x0 = x0; w->y0 = y0; w->x1 = x1; w->y1 = y1;
    w->ix0 = 0; w->iy0 = 0; w->ix1 = ix1; w->iy1 = iy1;
    w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
    w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
    w->a26 = a26; w->a28 = 0;
    w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
    w->flags = fl; w->a3c = 0;
}
#if TARGET_PC
struct LN { FE10_P32(void) prev; FE10_P32(void) next; };
#else
struct LN { void* prev; void* next; };
#endif
struct G40 { WF w; int a40; LN l44; };
static inline void lnInit(LN* l) { l->next = l; l->prev = l; }
static inline void gInit(G40* g, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    wfInit(&g->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
    g->w.vt = lbl_8038CAF0;
    g->a40 = 0;
    lnInit(&g->l44);
}
struct C4 { u8 r, g, b, a; };
#if TARGET_PC
struct L84 { WF w; int a40; LN l44; int a4c; u8 a50, a51; s16 a52; u8 p54[2]; s16 a56, a58, a5a, a5c, a5e; f32 a60; s16 a64; u8 p66[0xa]; int a70; LN l74; FE10_P32(void) a7c; int a80; };
#else
struct L84 { WF w; int a40; LN l44; int a4c; u8 a50, a51; s16 a52; u8 p54[2]; s16 a56, a58, a5a, a5c, a5e; f32 a60; s16 a64; u8 p66[0xa]; int a70; LN l74; void* a7c; int a80; };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct Eff { FE10_P32(void) vt; int a4; int a8; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[2]; f32 a18, a1c; u8 c[4]; f32 a24; };
#else
struct Eff { void* vt; int a4; int a8; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[2]; f32 a18, a1c; u8 c[4]; f32 a24; };
#endif
struct L6C { WF w; u8 p40[4]; Eff e; };
struct L54 { WF w; u8 c[4]; int a44; u8 p48[8]; int a50; };
#if TARGET_PC
struct L44 { WF w; FE10_P32(void) a40; };
#else
struct L44 { WF w; void* a40; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x44]; FE10_P32(L84) a44; u8 p48[4]; FE10_P32(L44) a4c; FE10_P32(L54) a50; FE10_P32(L44) a54; };
#else
struct Sc { u8 p[0x44]; L84* a44; u8 p48[4]; L44* a4c; L54* a50; L44* a54; };
#endif
#if TARGET_PC
class Lst { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } };
#else
class Lst { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(void*); virtual int v34(); virtual int v38(void*); };
#endif
#if TARGET_PC
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = ((u8*)fe10_p32(*(u32*)(u + 0xe8)))) l->v30(u); }
#else
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = *(u8**)(u + 0xe8)) l->v30(u); }
#endif
static inline void init2(L6C* o2) {
            wfInit(&o2->w, 0x20, 0xd8, 0x128, 0x17f, 0x108, 0xa7, 500, 0x10);
            o2->w.vt = lbl_8038F588;
            Eff* m = &o2->e;
            m->vt = lbl_8038C294;
            m->a4 = 0;
            m->a8 = 2;
            m->ac = 1;
            m->ad = 1;
            m->a14 = 0;
            m->a18 = 1.0f;
            m->a1c = 1.0f;
            m->c[0] = 0x80; m->c[1] = 0x80; m->c[2] = 0x80; m->c[3] = 0xff;
            m->a24 = 0.0f;
            ((VO0N*)m)->v0C();
            m->vt = lbl_8038C260;
            ((VO0N*)m)->v0C();
            ((Lst*)o2)->v2C();
}
static inline L54* new3() {
 L54* o = (L54*)fn_80079150(0x54);
        if (o != NULL) {
            wfInit(&o->w, 0x12c, 0xcb, 0x260, 0xeb, 0x134, 0x20, 500, 0x10);
            o->w.vt = lbl_8038C9C8;
            o->c[0] = 0xff; o->c[1] = 0xff; o->c[2] = 0xff; o->c[3] = 0xff;
            o->a44 = 0;
            ((Lst*)o)->v2C();
            o->w.vt = lbl_8038F4F8;
            o->a50 = 0;
            ((Lst*)o)->v2C();
            ((Lst*)o)->v38(lbl_8038F740);
        }
 return o;
}
static inline L44* new4() {
 L44* o = (L44*)fn_80079150(0x54);
        if (o != NULL) {
            wfInit(&o->w, 0x12c, 0xf0, 0x248, 0x17c, 0x11c, 0x8c, 500, 0x10);
            o->w.vt = lbl_8038F4C0;
            o->a40 = 0;
            ((Lst*)o)->v2C();
        }
 return o;
}
void supportWindowsBuild(Sc* s) {
/*P*/
    L84* o1;
    L6C* o2;
/*E*/
    {
        o1 = (L84*)fn_80079150(0x84);
        if (o1 != NULL) {
            gInit((G40*)o1, 0, 0x1c, 0x260, 0xe4, 0x260, 0xc8, 500, 0x10);
            o1->w.vt = lbl_8038CD00;
            o1->a4c = 0;
            o1->a50 = 1;
            o1->a51 = 0;
            o1->a52 = 0;
            o1->a56 = -0x8000;
            o1->a58 = -0x8000;
            o1->a5a = 0;
            o1->a5c = 3;
            o1->a5e = 0x1e;
            o1->a60 = 0.0f;
            o1->a64 = 0;
            o1->a70 = 0;
            {LN* l=&o1->l74; l->next = l; l->prev = l;}
            o1->a7c = 0;
            ((Lst*)o1)->v2C();
        }
        s->a44 = o1;
        if (o1 != NULL) o1->w.rc++;
    }
    s->a44->w.id = 0x81;
    s->a44->w.a28 = 8;
    {
        
        addAll((Lst*)s->a44, (u8*)lbl_804CB814[0]);
    }
    {
        
        addAll((Lst*)s->a44, (u8*)lbl_804CB814[0xf]);
    }
    {
        L84* l = s->a44;
        l->a7c = unitHasSupportAvailable;
        l->a80 = 0;
    }
    uiSlideTaskInsertEntry(s, s->a44);
    {
        o2 = (L6C*)fn_80079150(0x6c);
        if (o2 != NULL) {
init2(o2);
        }
        s->a4c = (L44*)o2;
        if (o2 != NULL) o2->w.rc++;
    }
    s->a4c->w.id = 0x83;
    s->a4c->w.a28 = 8;
    s->a4c->a40 = unitListWindowEntryAtCursor(s->a44);
    uiSlideTaskInsertEntry(s, s->a4c);
    {
        L54* r = new3(); s->a50 = r; if (r != NULL) r->w.rc++;
    }
    s->a50->w.id = 0x87;
    {
        C4 c;
        C4* p = (C4*)textColourGet(0x1d);
        c.r = p->r; c.g = p->g; c.b = p->b; c.a = p->a;
        ((Lst*)s->a50)->v30(&c);
    }
    s->a50->w.a28 = 8;
    FE10_SLOT(void, s->a50->a50) = unitListWindowEntryAtCursor(s->a44);
    uiSlideTaskInsertEntry(s, s->a50);
    {
        L44* r = new4(); s->a54 = r; if (r != NULL) r->w.rc++;
    }
    s->a54->w.id = 0x86;
    s->a54->w.a28 = 8;
    s->a54->a40 = unitListWindowEntryAtCursor(s->a44);
    uiSlideTaskInsertEntry(s, s->a54);
}
}
