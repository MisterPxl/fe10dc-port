#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#if TARGET_PC   /* second argument (r4) that the Wii code hands on without naming it */
#define R4_ARG , void* r4arg
#define LW_V24(o) fe10_vcall_vt<int>(o, (o)->fe10_vt, 0x24, r4arg)
#else
#define R4_ARG
#define LW_V24(o) o->v24()
#endif
#ifndef FE10_SLOT   /* MWCC: the plain slot read (fe10/endian.h has the host one) */
#define FE10_SLOT(T, lv) *(T**)&lv
#endif
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void* fn_80079150(u32);

#if TARGET_PC
class V3x { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C, a0); } };
#else
class V3x { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(int); };
#endif
void supportUnitRowDraw(V3x* o, int a) {
    o->v34();
    o->v3C(a);
}

#if TARGET_PC
FE10_PROTO void uiLabelWindowDraw(void*, ptr32<const void>);
#else
void uiLabelWindowDraw(void*, void*);
#endif
int unitSupportAtThreshold(void*, int);
u8 unitSupportPartnerCount(void*);
void* unitSupportPartnerAt(void*, int);
void* unitFindSupportTargetUnit(void*);
void gfxStateBegin(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxStateEnd(void);
int textLineHeightScaled(f32, int);
void gfxDrawBegin(int);
void textDrawNumberAligned(int, int, int, int, int);
void gfxDrawEnd(void);
void supportPartnerFaceRuleDraw(int, int, int);
void uiWindowTaskDestroy(void*, int);
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void* unitListWindowEntryAtCursor(void*);
int sallyProcIsRunning(void);
int reinforceProcIsRunning(void);

extern void* lbl_8038C294[];
extern char lbl_803712F8[];

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct W {
    FE10_P32(void) vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    u8 pad1a[4];
    s16 tx, ty;
    u8 c[4];
    u8 pad26[0x12];
    u32 flags;
};
#else
struct W {
    void* vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    u8 pad1a[4];
    s16 tx, ty;
    u8 c[4];
    u8 pad26[0x12];
    u32 flags;
};
#endif

#pragma use_lmw_stmw off
#if TARGET_PC
class V18 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } };
#else
class V18 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); };
#endif
void supportCountLabelDraw(V18* o, void* a) {
    s16 n;
    s16 h;
    int i;
    s16 y;
    void* t;
    s16 x;
    W* w = (W*)o;
    uiLabelWindowDraw(o, a);
    o->v18(a);
#if TARGET_PC
    t = ((void*)fe10_p32(*(u32*)((u8*)o + 0x50)));
#else
    t = *(void**)((u8*)o + 0x50);
#endif
    if (t != NULL) {
        n = 0;
        for (i = 0; i < unitSupportPartnerCount(t); i++) {
            if (unitSupportAtThreshold(t, i) != 0) {
                n++;
            }
        }
        gfxStateBegin();
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, (u16)(w->flags | 3));
        gfxStateEnd();
        x = w->tx + (s16)(w->ix1 - w->ix0);
        y = w->ty;
        h = w->iy1 - w->iy0;
        y += (h - textLineHeightScaled(1.0f, -1)) >> 1;
        gfxDrawBegin(5);
        textDrawNumberAligned(x, y, 0, 0, n);
        gfxDrawEnd();
    }
}

void supportPartnerFaceDrawFrame(VO0* o) {
    o->v14();
    supportPartnerFaceRuleDraw(0, 0, 0x10);
    supportPartnerFaceRuleDraw(0x90, 0, 0x10);
}

#if TARGET_PC
struct P44 { u8 pad[0x44]; FE10_P32(void) vt; };
#else
struct P44 { u8 pad[0x44]; void* vt; };
#endif
static inline void m44dtor(P44* p) {
#if TARGET_PC
    VO0N* m = (VO0N*)((u8*)p + 0x44);
#else
    VO0N* m = (VO0N*)((u32)p + 0x44);
#endif
    if (m != NULL) {
        if (m != NULL) {
            p->vt = lbl_8038C294;
            m->v10();
        }
    }
}

void* supportRowFrameDtor(void* p, int del) {
    if (p != NULL) {
        m44dtor((P44*)p);
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void* supportUnitRowDtor(void* p, int del) {
    if (p != NULL) {
        if (p != NULL) {
            m44dtor((P44*)p);
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

#define FREE_FN(name) \
void* name(void* p, int del) { \
    if (p != NULL && del > 0) { \
        fn_80079210(p); \
    } \
    return p; \
}
FREE_FN(supportCountLabelDtor)
FREE_FN(supportPartnerFaceDtor)

static inline s16 wW(W* w) { return w->x1 - w->x0; }
static inline s16 wH(W* w) { return w->y1 - w->y0; }
static inline s16 wH2(W* w) { s16 a = w->y0; s16 b = w->y1; return b - a; }
static inline void setI(W* w, s16 a, s16 b, s16 c, s16 d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
static inline void setI2(W* w, int a, int b, int c, int d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
void supportPartnerFaceLayout(W* w) { setI2(w, 0, 0, wW(w), wH(w)); }
void supportCountLabelLayout(W* w) { setI(w, 0x20, 0, wW(w) - 0x20, wH(w)); }

#if TARGET_PC
class RObj2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RObj2 { public: virtual void destroy(int); int rc; };
#endif
#define REL(f) if (o->f != NULL) { RObj2* r = o->f; if (--r->rc == 0) { if (r != NULL) { r->destroy(1); } } o->f = NULL; }
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S54 { u8 pad[0x44]; FE10_P32(RObj2) a; FE10_P32(RObj2) b; FE10_P32(RObj2) c; FE10_P32(RObj2) d; FE10_P32(RObj2) e; };
#else
struct S54 { u8 pad[0x44]; RObj2* a, *b, *c, *d, *e; };
#endif
void procBaseSupportDtor(S54* o) {
    if (o != NULL) {
        REL(a) REL(b) REL(c) REL(d) REL(e)
        uiWindowTaskDestroy(o, 0);
    }
}

#if TARGET_PC
struct Wi { u8 p[0xa]; s16 x, y; u8 p2[0x32]; FE10_P32(void) a40; u8 p3[0xc]; u8 b50; u8 p4[3]; FE10_P32(void) a54; u8 p5[0xc]; FE10_P32(void) a64; };
#else
struct Wi { u8 p[0xa]; s16 x, y; u8 p2[0x32]; void* a40; u8 p3[0xc]; u8 b50; u8 p4[3]; void* a54; u8 p5[0xc]; void* a64; };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Sc { u8 p[0x40]; int a40; FE10_P32(Wi) a44; FE10_P32(Wi) a48; FE10_P32(Wi) a4c; FE10_P32(Wi) a50; FE10_P32(Wi) a54; };
#else
struct Sc { u8 p[0x40]; int a40; Wi* a44, *a48, *a4c, *a50, *a54; };
#endif
struct Pt { s16 x, y; };

static inline void mv(Sc* s, Wi* w, s16 x, s16 y, int f) { Pt p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
static inline void setHelp(Sc* s, char* const& str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }


#define FIND(res, id, fld) res = (Wi*)uiTaskWindowFindById(s, id, 0); if (res == NULL) { res = s->fld; uiSlideTaskInsertEntry(s, res); }

#if TARGET_PC   /* w0 is a 32-bit slot (read only) */
static inline Wi* findOr(Sc* s, int id, Wi* w0) { Wi* r = (Wi*)uiTaskWindowFindById(s, id, 0); if (r == NULL) { r = w0; uiSlideTaskInsertEntry(s, r); } return r; }
#else
static inline Wi* findOr(Sc* s, int id, Wi*& w0) { Wi* r = (Wi*)uiTaskWindowFindById(s, id, 0); if (r == NULL) { r = w0; uiSlideTaskInsertEntry(s, r); } return r; }
#endif
void supportSidePanelsDoneAndCaption(Sc* s) {
    Wi* a = findOr(s, 0x81, s->a44);
    Wi* b; Wi* c; Wi* d;
    if (a->y != 0x1c) { Pt p; p.x = a->x; p.y = 0x1c; uiSlideTaskCreateModeB(s, a, &p, 1); }
    a->b50 = 0;
    b = findOr(s, 0x83, s->a4c);
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    b->a40 = unitListWindowEntryAtCursor(a);
    c = findOr(s, 0x87, s->a50);
    if (c->x != 0x12c) mv(s, c, 0x12c, c->y, 0);
#if TARGET_PC
    *(u32*)((u8*)c + 0x50) = fe10_c32((const void*)(unitListWindowEntryAtCursor(a)));
#else
    *(void**)((u8*)c + 0x50) = unitListWindowEntryAtCursor(a);
#endif
    d = findOr(s, 0x86, s->a54);
    if (d->x != 0x12c) mv(s, d, 0x12c, d->y, 0);
    d->a40 = unitListWindowEntryAtCursor(a);
    {
        Wi* t = (Wi*)uiTaskWindowFindById(s, 0x80, 0);
        t->a40 = lbl_803712F8;
        uiSlideTaskMoveEntryToEnd(s, a);
        setHelp(s, lbl_803712F8 + 0x1a);
    }
}

int unitHasSupportAvailable(void* u) {
    void* c = unitFindSupportTargetUnit(u);
    if (c != NULL) {
#if TARGET_PC
        switch (*(u8*)(((u8*)fe10_p32(*(u32*)((u8*)c + 0xf4))) + 8))
#else
        switch (*(u8*)(*(u8**)((u8*)c + 0xf4) + 8))
#endif
        {
        case 0:
        case 5:
            return 1;
        }
    }
    {
        int i;
        int r;
        int n = unitSupportPartnerCount(u);
        r = 0;
        for (i = 0; i < n; i++) {
            void* e = unitSupportPartnerAt(u, i);
            if (e != NULL) {
#if TARGET_PC
                switch (*(u8*)(((u8*)fe10_p32(*(u32*)((u8*)e + 0xf4))) + 8))
#else
                switch (*(u8*)(*(u8**)((u8*)e + 0xf4) + 8))
#endif
                {
                case 0:
                case 5:
                    if (unitSupportAtThreshold(u, i) != 0) {
                        r = 1;
                        goto end;
                    }
                }
            }
        }
    end:
        return r;
    }
}

void supportSidePanelsReturn(Sc* s) {
    Wi* a;
    Wi* w = (Wi*)uiTaskWindowFindById(s, 0x84, 0);
    if (w->x != 0x20) mv(s, w, 0x20, w->y, 1);
    FIND(a, 0x82, a48)
    if (a->x != 0x138) mv(s, a, 0x138, a->y, 0);
    a->b50 = 0;
    {
        Wi* t = (Wi*)uiTaskWindowFindById(s, 0x80, 0);
        t->a40 = lbl_803712F8 + 0x66;
        uiSlideTaskMoveEntryToEnd(s, a);
        setHelp(s, lbl_803712F8 + 0x7f);
    }
}

extern void* lbl_8038CB1C[]; extern void* lbl_8038CA50[]; extern void* lbl_8038CA18[]; extern void* lbl_8038C1C0[];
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
struct WA { WF w; FE10_P32(void) a40; s16 a44; u8 a46; };
#else
struct WA { WF w; void* a40; s16 a44; u8 a46; };
#endif
#if TARGET_PC
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; FE10_P32(void) a64; };
#else
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; void* a64; };
#endif
static inline void wbInit(WB* b, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
        wfInit(&b->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
        b->a40 = 0; b->a44 = 0; b->a48 = 0; b->a4c = 0;
        b->a50 = 1;
        b->a5a = 0; b->a5e = 0;
        b->w.vt = lbl_8038C1C0;
        b->a60 = 0; b->a64 = 0;
        b->a58 = iy1; b->a5c = iy1;
        b->a54 = 0.75f;
}
/* supportHeaderAndHelpBuild: near miss, see wip/fn_802135E0.cpp */
void supportHeaderAndHelpBuild(Sc* s);


#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiTaskWindowUpdateFirst(void*);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
#if TARGET_PC
FE10_PROTO void procBaseXinfoSpawn(void*, void*, p32arg);
#else
void procBaseXinfoSpawn(void*, void*, int);
#endif
void procBaseUlistSpawn(void*, void*);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void soundSfxStart(const char*, f32);
int helpWindowIsOpen(void*);
extern char lbl_8041EB20[];
#if TARGET_PC
class WV { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }
 int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); }
};
#else
class WV { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual u32 v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*);
};
#endif
static inline void mv2(Sc* s, Wi* w, s16 x, s16 y, int f) { Pt p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }

#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt wpos(WV* a) { u32 r = a->v3C(); Pt p0; p0.x = (s16)r; p0.y = (s16)(r >> 16); return p0; }
#else
static inline Pt wpos(WV* a) { u32 r = a->v3C(); Pt p0; p0.x = r >> 16; p0.y = r; return p0; }
#endif
static inline void msgAt(const char* m, void* s, s16 x, s16 y) { f32 fx = x; f32 fy = y; procBasePopupHelpSpawn(m, s, fx, fy); }
static inline void msgAt2(const char* const& m, void* s, f32 x, f32 y) { procBasePopupHelpSpawn(m, s, x, y); }
void supportRosterRun(Sc* s) {
    Wi* a;
    Wi* b;
    Wi* c;
    Wi* d;
    void* sel;

    a = (Wi*)uiTaskWindowFindById(s, 0x81, 0);
    b = (Wi*)uiTaskWindowFindById(s, 0x83, 0);
    c = (Wi*)uiTaskWindowFindById(s, 0x87, 0);
    d = (Wi*)uiTaskWindowFindById(s, 0x86, 0);
    sel = unitListWindowEntryAtCursor(a);
    a->b50 = 1;
    uiTaskWindowUpdateFirst(s);
    if (sel != unitListWindowEntryAtCursor(a)) {
        sel = unitListWindowEntryAtCursor(a);
    }
    b->a40 = sel;
#if TARGET_PC
    *(u32*)((u8*)c + 0x50) = fe10_c32((const void*)(sel));
#else
    *(void**)((u8*)c + 0x50) = sel;
#endif
    d->a40 = sel;
    if (!inputBlocked()) {
        u32 btn = lbl_804CB5B8->v48();
        if ((btn & 0x400) && sel != NULL) {
            if (((WV*)a)->v50(sel) == 0) {
                Pt p1 = wpos((WV*)a);
                msgAt(lbl_803712F8 + 0x2e, s, p1.x, p1.y);
            } else {
                mv2(s, a, a->x, -0x24, 1);
                mv2(s, b, -0x34, b->y, 0);
                mv2(s, c, 0x180, c->y, 0);
                mv2(s, d, 0x180, d->y, 0);
                nodeUnblock(s);
                soundSfxStart(lbl_803712F8 + 0x46, 0.0f);
            }
        } else if ((btn & 0x2000) && sel != NULL) {
            procBaseXinfoSpawn(sel, s, 1);
            s->a40 = 6;
            procScriptGotoState(s, 0xf);
        } else if ((btn & 0x1000) && sel != NULL) {
            procBaseUlistSpawn(sel, s);
            s->a40 = 6;
            procScriptGotoState(s, 0x10);
        } else if (btn & 0x800) {
            procScriptGotoState(s, 0x11);
            soundSfxStart(lbl_803712F8 + 0x56, 0.0f);
        }
    }
}

#if TARGET_PC
struct SP { u8 p[0x3c]; FE10_P32(struct SP) parent; u8 p40[0]; };
#else
struct SP { u8 p[0x3c]; struct SP* parent; u8 p40[0]; };
#endif
#if TARGET_PC
struct N34 { u8 p[0x34]; f32 z; u32 p38; FE10_P32(struct N34) parent; };
#else
struct N34 { u8 p[0x34]; f32 z; u32 p38; struct N34* parent; };
#endif
f32 uiWindowChainBrightness(N34*);
static inline f32 z3(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= uiWindowChainBrightness(o->parent); } return v; }
static inline f32 z2(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z3(o->parent); } return v; }
static inline f32 z1(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z2(o->parent); } return v; }
static inline f32 z0(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z1(o->parent); } return v; }

void uiBrightnessTaskCreate(void*, void*, int, f32);
static inline void animTo(void* s, N34* w, f32 v) { if (v != z0(w)) uiBrightnessTaskCreate(s, w, 0, v); }
#define animB(s, a, k) { \
    f32 v3; f32 v2; f32 v1; f32 v0; N34* p; N34* q; N34* r; N34* o; \
    v0 = a->z; p = a->parent; \
    if (p) { v1 = p->z; q = p->parent; if (q) { v2 = q->z; r = q->parent; if (r) { v3 = r->z; o = r->parent; if (o) { v3 *= uiWindowChainBrightness(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) uiBrightnessTaskCreate(s, a, 0, k); \
}
#define animA(s, a, k) { \
    f32 v0; f32 v1; f32 v2; f32 v3; N34* p; N34* q; N34* r; N34* o; \
    v0 = a->z; p = a->parent; \
    if (p) { v1 = p->z; q = p->parent; if (q) { v2 = q->z; r = q->parent; if (r) { v3 = r->z; o = r->parent; if (o) { v3 *= uiWindowChainBrightness(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) uiBrightnessTaskCreate(s, a, 0, k); \
}
extern u8 lbl_803CA870[0x130];
void supportConfirmAnswer(Sc* s) {
    N34* a; N34* b;
    a = (N34*)uiTaskWindowFindById(s, 0x84, 0);
    b = (N34*)uiTaskWindowFindById(s, 0x85, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        procScriptGotoState(s, (u8)s->a40);
        break;
    case 0x80:
        animA(s, a, 1.0f);
        animTo(s, b, 1.0f);
        procScriptGotoState(s, 0xb);
        break;
    }
}

void* askWindowBuildMultiLine(const char*);
void* messageWindowBuildYesNo(const char*, const char*);
void* menuNodeCreate(void*, void*, int);
void menuNodeRebuildRows(void*);
s8 unitSupportIndexOfUnit(void*, void*);
s8 unitSupportIndexOfPerson(void*, void*);
u8 unitSupportRankAt(void*, int);
void unitClearSupportPoints(void*, int);
void unitAddSupportPoint(void*, int);
void* unitGetSupportTarget(void*);
#if TARGET_PC
FE10_PROTO void unitSetSupportTarget(void*, p32arg);
#else
void unitSetSupportTarget(void*, int);
#endif
void unitSetSupportPartner(void*, void*);
void* nodeTableAt(u8);
void* messageTextResolve(const char*);
#if TARGET_PC
FE10_PROTO void procReportSpawn(void*, ptr32<const void>, void*, int);
#else
void procReportSpawn(void*, const char*, void*, int);
#endif
extern u32 lbl_804CB728;

static inline void mv48(Sc* s) { s16 y2 = s->a48->y; Pt p2; p2.x = 0x18c; p2.y = y2; uiSlideTaskCreateModeC(s, s->a48, &p2, 0); }
void supportPartnerListRun(Sc* s) {
    void* sel;
    Wi* w;
    w = (Wi*)uiTaskWindowFindById(s, 0x84, 0);
    s->a48->b50 = 1;
    sel = unitListWindowEntryAtCursor(s->a48);
    uiTaskWindowUpdateFirst(s);
    if (sel != unitListWindowEntryAtCursor(s->a48)) {
        sel = unitListWindowEntryAtCursor(s->a48);
    }
    if (!inputBlocked()) {
        u32 btn = lbl_804CB5B8->v48();
        if ((btn & 0x400) && sel != NULL) {
            Pt p1 = wpos((WV*)s->a48);
            u8 k;
            f32 fx = p1.x; f32 fy = p1.y;
#if TARGET_PC
            if (sel == NULL || ((k = *(u8*)(((u8*)fe10_p32(*(u32*)((u8*)sel + 0xf4))) + 8)) != 0 && k != 5))
#else
            if (sel == NULL || ((k = *(u8*)(*(u8**)((u8*)sel + 0xf4) + 8)) != 0 && k != 5))
#endif
            {
                procBasePopupHelpSpawn(lbl_803712F8 + 0x93, s, fx, fy);
            } else if (((WV*)s->a48)->v50(sel) == 0) {
                procBasePopupHelpSpawn(lbl_803712F8 + 0xa8, s, fx, fy);
            } else {
                mv48(s);
                nodeUnblock(s);
                soundSfxStart(lbl_803712F8 + 0x46, 0.0f);
            }
        } else if ((btn & 0x2000) && sel != NULL) {
            procBaseXinfoSpawn(sel, s, 1);
            s->a40 = 9;
            procScriptGotoState(s, 0xf);
        } else if ((btn & 0x1000) && sel != NULL) {
            procBaseUlistSpawn(sel, s);
            s->a40 = 9;
            procScriptGotoState(s, 0x10);
        } else if ((btn & 0x800) && helpWindowIsOpen(lbl_8041EB20) == 0) {
            mv2(s, w, -0x34, w->y, 0);
            mv48(s);
            {
                RObj2* r = (RObj2*)s->a48;
                if (r != NULL) {
                    if (--r->rc == 0) { if (r != NULL) r->destroy(1); }
                    s->a48 = NULL;
                }
            }
            procScriptGotoState(s, 5);
            soundSfxStart(lbl_803712F8 + 0x56, 0.0f);
        }
    }
}

static inline u8* dlg2(const char* no, const char* yes) { return (u8*)messageWindowBuildYesNo(yes, no); }
#pragma use_lmw_stmw on
/* supportTalkAskOpen: near miss, see wip/fn_802135E0.cpp */
void supportTalkAskOpen(Sc* s);


#pragma use_lmw_stmw off
void supportTalkAskAnswer(Sc* s) {
    void* u = unitListWindowEntryAtCursor(s->a44);
    void* v = unitListWindowEntryAtCursor(s->a48);
    Wi* w;
    uiTaskWindowFindById(s, 0x84, 0);
    w = (Wi*)uiTaskWindowFindById(s, 0x85, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        if ((unitGetSupportTarget(u) == NULL && unitGetSupportTarget(v) == NULL) || unitFindSupportTargetUnit(u) == v) {
            procScriptGotoState(s, 0xd);
        } else {
            s->a40 = 0xd;
            procScriptGotoState(s, 0xc);
        }
        break;
    case 0x80:
        if (unitFindSupportTargetUnit(u) == v && !(*(u8*)&lbl_804CB728 & 8)) {
            s->a40 = 0xe;
            procScriptGotoState(s, 0xc);
        } else {
            mv2(s, w, 0x18c, w->y, 0);
            procScriptGotoState(s, 8);
        }
        break;
    }
}

void supportTalkConfirmOpen(Sc* s) {
    N34* a;
    N34* b;
    a = (N34*)uiTaskWindowFindById(s, 0x84, 0);
    b = (N34*)uiTaskWindowFindById(s, 0x85, 0);
    animA(s, a, 0.5f);
    animTo(s, b, 0.5f);
    {
        u8* m = (u8*)askWindowBuildMultiLine(lbl_803712F8 + 0xfa);
        m[0x24] = 1;
        menuNodeCreate(m, s, 0);
    }
    setHelp(s, lbl_803712F8 + 0xe7);
}

static inline void bl1(void* u, void* v) {
}
#if TARGET_PC
#define UNLINK(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = ((void*)fe10_p32(*(uint32_t*)((u8*)y + 0xec))); if (unitGetSupportTarget(x) != e) { \
    int k = unitSupportIndexOfPerson(x, unitGetSupportTarget(x)); \
    unitClearSupportPoints(x, k); \
    { void* o = unitFindSupportTargetUnit(x); if (o != NULL) { k = unitSupportIndexOfPerson(o, ((void*)fe10_p32(*(uint32_t*)((u8*)x + 0xec)))); unitClearSupportPoints(o, k); } } } \
}
#else
#define UNLINK(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = *(void**)((u8*)y + 0xec); if (unitGetSupportTarget(x) != e) { \
    int k = unitSupportIndexOfPerson(x, unitGetSupportTarget(x)); \
    unitClearSupportPoints(x, k); \
    { void* o = unitFindSupportTargetUnit(x); if (o != NULL) { k = unitSupportIndexOfPerson(o, *(void**)((u8*)x + 0xec)); unitClearSupportPoints(o, k); } } } \
}
#endif
#if TARGET_PC
#define UNLINK2(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = ((void*)fe10_p32(*(uint32_t*)((u8*)y + 0xec))); if (unitGetSupportTarget(x) != e) { \
    unitSetSupportTarget(unitFindSupportTargetUnit(x), 0); } \
}
#else
#define UNLINK2(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = *(void**)((u8*)y + 0xec); if (unitGetSupportTarget(x) != e) { \
    unitSetSupportTarget(unitFindSupportTargetUnit(x), 0); } \
}
#endif
void unitPairLink(Sc* s) {
    N34* a; N34* b; void* u; void* v;
    u = unitListWindowEntryAtCursor(s->a44);
    v = unitListWindowEntryAtCursor(s->a48);
    a = (N34*)uiTaskWindowFindById(s, 0x84, 0);
    b = (N34*)uiTaskWindowFindById(s, 0x85, 0);
    animA(s, a, 0.5f);
    animTo(s, b, 0.5f);
    UNLINK(u, v)
    UNLINK(v, u)
    UNLINK2(u, v)
    UNLINK2(v, u)
    unitSetSupportPartner(u, v);
    unitSetSupportPartner(v, u);
    {
        s8 a1 = unitSupportIndexOfUnit(u, v);
        s8 b1 = unitSupportIndexOfUnit(v, u);
        unitAddSupportPoint(u, a1);
        unitAddSupportPoint(v, b1);
        switch (unitSupportRankAt(u, a1)) {
        case 1:
            procReportSpawn(messageTextResolve(lbl_803712F8 + 0x113), lbl_803712F8 + 0x125, s, 2);
            break;
        case 2:
            procReportSpawn(messageTextResolve(lbl_803712F8 + 0x136), lbl_803712F8 + 0x125, s, 2);
            break;
        case 3:
            procReportSpawn(messageTextResolve(lbl_803712F8 + 0x148), lbl_803712F8 + 0x125, s, 2);
            break;
        }
    }
}

void supportTalkFinish(Sc* s) {
    N34* a = (N34*)uiTaskWindowFindById(s, 0x84, 0);
    Wi* b = (Wi*)uiTaskWindowFindById(s, 0x85, 0);
    animB(s, a, 1.0f);
    mv2(s, b, 0x18c, b->y, 0);
    procScriptGotoState(s, 8);
}

void unitPairUnlink(Sc* s) {
    void* e; N34* a; void* u; void* v; N34* b;
    u = unitListWindowEntryAtCursor(s->a44);
    v = unitListWindowEntryAtCursor(s->a48);
    a = (N34*)uiTaskWindowFindById(s, 0x84, 0);
    b = (N34*)uiTaskWindowFindById(s, 0x85, 0);
    animA(s, a, 0.5f);
    animTo(s, b, 0.5f);
    if (unitGetSupportTarget(u) != NULL) {
        int k = unitSupportIndexOfPerson(u, unitGetSupportTarget(u));
        unitClearSupportPoints(u, k);
    }
    if (unitGetSupportTarget(v) != NULL) {
        int k = unitSupportIndexOfPerson(v, unitGetSupportTarget(v));
        unitClearSupportPoints(v, k);
    }
    if (unitGetSupportTarget(u) != NULL) {
        unitSetSupportTarget(unitFindSupportTargetUnit(u), 0);
    }
    if (unitGetSupportTarget(v) != NULL) {
#if TARGET_PC
        e = ((void*)fe10_p32(*(u32*)((u8*)u + 0xec)));
#else
        e = *(void**)((u8*)u + 0xec);
#endif
        if (unitGetSupportTarget(v) != e) {
            unitSetSupportTarget(unitFindSupportTargetUnit(v), 0);
        }
    }
    unitSetSupportTarget(u, 0);
    unitSetSupportTarget(v, 0);
    procReportSpawn(messageTextResolve(lbl_803712F8 + 0x15a), lbl_803712F8 + 0x16c, s, 2);
}

void supportPanelsSlideBack(Sc* s) {
    N34* a = (N34*)uiTaskWindowFindById(s, 0x84, 0);
    Wi* b = (Wi*)uiTaskWindowFindById(s, 0x85, 0);
    animB(s, a, 1.0f);
    mv2(s, b, 0x18c, b->y, 0);
    procScriptGotoState(s, 8);
}

extern char lbl_803CAB38[];
u8* gameDataSettingsPtr(void*);
#if TARGET_PC
FE10_PROTO void unitListWindowCursorToEntry(void*, p32arg);
#else
void unitListWindowCursorToEntry(void*, int);
#endif
#define HLP(name, off) \
void name(Sc* s) { \
    switch (s->a40) { \
    case 6: { void* w = uiTaskWindowFindById(s, 0x81, 0); if (w != NULL) unitListWindowCursorToEntry(w, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); break; } \
    case 9: { void* w = uiTaskWindowFindById(s, 0x82, 0); if (w != NULL) unitListWindowCursorToEntry(w, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); break; } \
    } \
    procScriptGotoState(s, (u8)s->a40); \
}
HLP(supportRosterRestoreRow, 0x24)
HLP(supportRosterRestoreRowAlt, 0x28)

#if TARGET_PC
FE10_PROTO void* procCreate(void*, p32arg);
#else
void* procCreate(void*, int);
#endif
#if TARGET_PC
FE10_PROTO void* spriteCreateActive(void*, p32arg);
#else
void* spriteCreateActive(void*, int);
#endif
void uiWindowTaskInit(void*);
extern void* lbl_8038F5C8[];
struct P58 { u8 p[0x40]; int a, b, c, d, e, f; };
P58* procBaseSupportSpawn(int x) {
    P58* o;
    if (x != 0) {
        o = (P58*)spriteCreateActive(lbl_8038F5C8, x);
    } else {
        o = (P58*)procCreate(lbl_8038F5C8, x);
    }
    if (o != NULL) {
        uiWindowTaskInit(o);
        o->a = 0; o->b = 0; o->c = 0; o->d = 0; o->e = 0; o->f = 0;
    }
    return o;
}

void captionLabelDraw(int, int, int, int, int, int, int);
void shopListWindowMarkerDraw(void* o, int x, int y, int w, int h, int c) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x18, 0x19, 0x4c, c);
}

void gSceneDeferredCallAdd(void*, void*); extern void* lbl_8038FAA0[];
void shopPreviewModelFree(void*);
void gActorDestroy(void*);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
void uiListWindowDtor(void*, int);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct S6C { FE10_P32(void) vt; u8 p[0x5c]; FE10_P32(void) a60; FE10_P32(void) a64; FE10_P32(void) a68; };
#else
struct S6C { void* vt; u8 p[0x5c]; void* a60; void* a64; void* a68; };
#endif
S6C* shopListWindowDtorBase(S6C* o, int del) {
    if (o != NULL) {
        o->vt = lbl_8038FAA0;
        if (o->a60 != NULL) gSceneDeferredCallAdd(shopPreviewModelFree, o->a60);
        if (o->a64 != NULL) gSceneDeferredCallAdd(gActorDestroy, o->a64);
        if (o->a68 != NULL) gSceneDeferredCallAdd(fileTableReleaseByHandle, o->a68);
        uiListWindowDtor(o, 0);
        if (del > 0) fn_80079210(o);
    }
    return o;
}

#if TARGET_PC
class LW { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } s16 v34() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
 int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } s16 v54() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x54); } int v58(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58, a0, a1, a2, a3, a4); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0); }
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; u8 p26[0x12]; u32 flags; u8 p3c[0x4e - 0x3c];
 s16 cur; s16 a50, a52, rowH; u8 p56[0x6c-0x56]; FE10_P32(struct Slot) tbl; int a70; u8 p74[0x24]; int page; FE10_P32(void) a9c;
};
#else
class LW { public:
 virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual s16 v34(); virtual int v38(); virtual int v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); virtual s16 v54(); virtual int v58(int, int, int, int, int); virtual int v5C(); virtual int v60(int);
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; u8 p26[0x12]; u32 flags; u8 p3c[0x4e - 0x3c];
 s16 cur; s16 a50, a52, rowH; u8 p56[0x6c-0x56]; struct Slot* tbl; int a70; u8 p74[0x24]; int page; void* a9c;
};
#endif
typedef struct XY { s16 x, y; } XY;
void* uiNodeMapPoint(void*, void*, void*);
static inline void* mp(void* o, void* r, s16 x, s16 y) { XY p; p.x = x; p.y = y; return uiNodeMapPoint(o, r, &p); }
u32 shopListWindowCursorPoint(const LW* o) {
    u32 r[3]; XY p;
    s16 h = o->rowH;
    int c = ((VO0N*)o)->v34();
    int m = c * h;
    int y = m + o->ty;
    p.x = o->tx;
    p.y = y;
    return *(u32*)uiNodeMapPoint((void*)o, r, &p);
}
u32 shopGridWindowCursorPoint(const LW* o) {
    u32 r[3]; XY p;
    s16 h = o->rowH;
    int c = ((VO0N*)o)->v34();
    int m = c * h;
    int y = m + o->ty;
    p.x = 0;
    p.y = y;
    return *(u32*)uiNodeMapPoint((void*)o, r, &p);
}

extern char lbl_80371974[];
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the draw (shopListWindowDrawCursor / shopGridWindowDrawCursor) finds the
                   row under the mouse, this input step sets it so the screen sees the move */
extern "C" int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m60);
extern "C" void fe10_mouse_grid_defer(const void* o, int t);
extern "C" int fe10_mouse_grid_take(const void* o);
extern "C" int fe10_mouse_grid_stale(const void* o);
extern "C" f32* drawStateMatrixGet(f32*);
static void mouseLW(LW* o, int x0, int y0, int w) {
    int n = o->v54();
    int t = fe10_mouse_grid_stale(o);   /* no input step took it */
    if (t >= 0 && t < n && t != o->cur) o->cur = t;
    t = fe10_mouse_rows(x0, y0, w, o->rowH, n, drawStateMatrixGet(0));
    if (t >= 0 && t != o->cur) fe10_mouse_grid_defer(o, t);
}
#endif
void shopListWindowMoveCursor(LW* o, void* a) {
#if TARGET_PC
    { int t = fe10_mouse_grid_take(o); if (t >= 0 && t < o->v54() && t != o->cur) { o->cur = t; soundSfxStart(lbl_80371974 + 0x34, 0.0f); } }
#endif
    s16 n = o->v54();
    s16 c = o->v34();
    if (!inputBlocked()) {
        int a = ((VO0N*)lbl_804CB5B8)->v3C();
        int b = lbl_804CB5B8->v48();
        s16 old = o->cur;
        if (a & 0x800008) {
            if (c == 0) {
                if (a == b) o->cur = n - 1;
            } else {
                o->cur = old - 1;
            }
        } else if (a & 0x400004) {
            if (c == n - 1) {
                if (a == b) o->cur = 0;
            } else {
                o->cur = old + 1;
            }
        }
        if (old != o->cur) {
            soundSfxStart(lbl_80371974 + 0x34, 0.0f);
        }
    }
}

/* forwarders: the caller's r4 goes on to v24 (shopListWindowMoveCursor uses it) */
void shopListWindowUpdate(LW* o R4_ARG) { LW_V24(o); }
void shopRowsFrameDraw(int, int, int, int);
void shopRowsWindowBorderDraw(LW* o) {
    o->v14();
    shopRowsFrameDraw(0, 0, (s16)(o->x1 - o->x0), 0x10);
}
int shopRowsWindowCursorSlot(LW* o) { return o->v34(); }
extern void* lbl_8038F758[];
void* shopRowsWindowHelpText(LW* o) { return lbl_8038F758[o->v34()]; }
void shopRowsWindowUpdate(LW* o R4_ARG) { if (o->a70 != 1) LW_V24(o); }
void unitInfoCardFrameDraw(int, int, u32);
void unitInfoCardWindowDraw(LW* o) {
    o->v14();
    unitInfoCardFrameDraw(0, 0, o->flags);
}
#if TARGET_PC
struct Slot { u32 a, b; FE10_P32(void) p; };
#else
struct Slot { u32 a, b; void* p; };
#endif
int shopRowsWindowRowFilled(LW* o, int i) {
    Slot* s = o->tbl + i * 10;
    int r = 0;
    int j;
    for (j = 0; j < 10; j++) {
        if (s->p != NULL) { r = 1; break; }
        s++;
    }
    return r;
}
s16 shopGridWindowRowCount(LW* o) {
    Slot* s = o->tbl + o->page * 10;
    s16 n = 0;
    int j;
    for (j = 0; j < 10; j++) {
        if (s->p != NULL) n++;
        s++;
    }
    return n;
}
void* itemRecordByName(void*);
void
#if TARGET_PC
*
#endif
shopGridCellItem(const LW* o) {
    Slot* s = o->tbl + o->page * 10;
    s16 c = ((LW*)o)->v34();
    s16 n = 0;
    int j;
    for (j = 0; j < 10; j++, s++) {
        if (s->p != NULL && n++ == c) break;
    }
#if TARGET_PC   /* forge list: file data or DOL default (fe10_ld32_fd) */
    return itemRecordByName(fe10_p32(fe10_ld32_fd(&s->p)));
#else
    itemRecordByName(s->p);
#endif
}
void listPanelDraw(int, int, int, int, int, u32);
void shopGridWindowBorderDraw(LW* o) {
    o->v14();
    {
        s16 w = o->x1 - o->x0;
        s16 n = o->v54();
        listPanelDraw(0, 0, w, o->v34(), n, o->flags);
    }
}
void itemRowDrawInfoPanel(void*, int, int, int);
void shopGridWindowDrawFrame(LW* o, void* a) {
    o->v30();
    o->v18(a);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
#if TARGET_PC
    { void* m = ((void*)fe10_p32(*(u32*)((u8*)o + 0x40))); int x = o->tx; int y = o->ty; if (m != NULL)
#else
    { void* m = *(void**)((u8*)o + 0x40); int x = o->tx; int y = o->ty; if (m != NULL)
#endif
    {
        itemRowDrawInfoPanel(m, 1, x, y);
    } }
}

int fn_8028DB44(int);
void cursorArrowBounceDraw(int, int, int);
void gfxSetRgbScale(int);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct Ctx_a38_t { u8 p[8]; FE10_P32(void) a8; }; FE10_P32(Ctx_a38_t) a38; };
#else
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct { u8 p[8]; void* a8; }* a38; };
#endif
static inline BOOL ctxBusy(Ctx* c) { BOOL b = FALSE; if (c->a2d != 0 || c->a2e != 0) b = TRUE; return b; }
static inline void* ctxTop(Ctx* c) { return c->a34 != 0 ? c->a38->a8 : NULL; }
static inline int ctxSel(Ctx* c, void* o) { int sel = 0; if (!ctxBusy(c)) { if (ctxTop(c) == o) sel = 1; } return sel; }

void shopListWindowDrawCursor(LW* o, Ctx* c) {
    s16 w, h, tx;
    int sel;
    s16 ax;
    s16 y;
    s16 hh;
    o->v18(c);
    w = o->ix1 - o->ix0;
    h = o->rowH;
    {
        int k = ((VO0N*)o)->v34();
        int m = k * h;
        ax = o->a50;
        tx = o->tx;
        y = m + o->ty;
    }
    {
    s16 ay;
    if (ax == -0x8000 || (ay = o->a52) == -0x8000 || (fn_8028DB44(ax - tx) <= 1 && fn_8028DB44(ay - y) <= 1)) {
        o->a50 = tx;
        o->a52 = y;
    } else {
        o->a50 = (ax + tx + 1) >> 1;
        o->a52 = (y + o->a52 + 1) >> 1;
    }
    }
    if (((VO0N*)o)->v3C() != 0) {
        sel = 0; if (!ctxBusy(c)) { if (ctxTop(c) == o) sel = 1; }
#if TARGET_PC
        if (sel) mouseLW(o, tx, o->ty, w);
#endif
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        {
            hh = o->rowH;
            cursorArrowBounceDraw(o->a50, o->a52 + ((hh - textLineHeightScaled(1.0f, -1)) >> 1), sel);
        }
        gfxStateBegin();
        gfxDepthAdd(3.0f);
        gfxStateEnd();
        o->v58((s16)(tx - o->tx), y, w, h, sel);
    }
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

void shopGridWindowDrawCursor(LW* o, Ctx* c) {
    s16 hh;
    s16 h;
    int sel;
    s16 ax, ay, y;
    o->v18(c);
    h = o->rowH;
    { int k = ((VO0N*)o)->v34(); y = k * h; }
    ax = o->a50;
    if (ax == -0x8000 || (ay = o->a52) == -0x8000 || (fn_8028DB44(ax) <= 1 && fn_8028DB44(ay - y) <= 1)) {
        o->a50 = 0;
        o->a52 = y;
    } else {
        o->a50 = (ax + 1) >> 1;
        o->a52 = (y + o->a52 + 1) >> 1;
    }
    if (((VO0N*)o)->v3C() != 0) {
        sel = ctxSel(c, o);
#if TARGET_PC
        if (sel) mouseLW(o, 0, 8, o->ix1 - o->ix0);
#endif
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        hh = o->rowH;
        { int d = (hh - textLineHeightScaled(1.0f, -1)) >> 1; cursorArrowBounceDraw(o->a50, d + o->a52 + 8, sel); }
    }
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

void textDrawFormattedSized(f32, f32, int, int, int, int, int, void*, ...);
void gfxTextSetOffsetX(f32, int);
void scrollListRowFrameDraw(int, int, int, int);
void shopGridWindowStatRowDraw(LW* o, int x, int y, const char* msg, int n) {
    s16 h = o->rowH;
    s16 w = (s16)(o->ix1 - o->ix0) - 0x65 - o->tx * 2;
    int t = (h - textLineHeightScaled(1.0f, -1)) >> 1;
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    t = (int)y + (int)t;
    textDrawFormattedSized(1.0f, 0.0f, (s16)(x + 8), (s16)t, 0x1d, 1, 0, messageTextResolve(msg));
    gfxDrawBegin(5);
    gfxTextSetOffsetX(2.0f, 1);
    textDrawNumberAligned(x + w - 8, t, 0, 0, n);
    gfxDrawEnd();
    scrollListRowFrameDraw(x, (s16)(y + o->rowH - 10), w, 0x10);
}

void* itemSlotInit(void*, void*);
void shopGridWindowMoveCursor(LW* o, void* a) {
    s16 c = o->v34();
    shopListWindowMoveCursor(o, a);
    if (c != o->v34()) {
        Slot* s = o->tbl + o->page * 10;
        s16 k = o->v34();
        int j;
        s16 n = 0;
        for (j = 0; j < 10; j++, s++) {
            if (s->p != NULL && n++ == k) break;
        }
#if TARGET_PC   /* forge list: file data or DOL default (fe10_ld32_fd) */
        itemSlotInit(&o->a70, itemRecordByName(fe10_p32(fe10_ld32_fd(&s->p))));
#else
        itemSlotInit(&o->a70, itemRecordByName(s->p));
#endif
        o->v50(&o->a70);
#if TARGET_PC
        *(u32*)((u8*)o->a9c + 0x40) = fe10_c32((const void*)(&o->a70));
#else
        *(void**)((u8*)o->a9c + 0x40) = &o->a70;
#endif
    }
}

extern void* lbl_8038F788[];
void* forgeOptionWindowHelpText(LW* o) { return lbl_8038F788[o->v34()]; }
void windowNinePatchDraw(int, int, int, u32);
void forgeOptionWindowBorderDraw(LW* o) {
    o->v14();
    windowNinePatchDraw(0, 0, (s16)(o->x1 - o->x0), o->flags);
}
void shopItemListFrameDraw(int, int, int, u32);
void shopItemListWindowBorderDraw(LW* o) {
    o->v14();
    shopItemListFrameDraw(0, 0, (s16)(o->x1 - o->x0), o->flags);
}
void uiWindowAddChild(void*, void*);
extern void* lbl_8038FA04[];
#if TARGET_PC
class LX { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
 int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); }
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; s16 a26; u8 p28[0x54-0x28];
 s16 rowH; u8 p56[0x88-0x56]; FE10_P32(void) a88;
};
#else
class LX { public:
 virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(int); virtual int v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*);
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; s16 a26; u8 p28[0x54-0x28];
 s16 rowH; u8 p56[0x88-0x56]; void* a88;
};
#endif
#if TARGET_PC
struct WD { WF w; FE10_P32(void) a40; };
#else
struct WD { WF w; void* a40; };
#endif
void shopItemListWindowLayout(LX* o) {
    setI((W*)o, 4, 4, wW((W*)o) - 4, wH((W*)o) - 4);
    o->tx = 0x12;
    o->ty = 8;
    o->rowH = 0x1c;
    o->v38(0);
    o->v50(0);
    if (o->a88 != NULL) {
        o->v0C(o->a88, 0);
    }
    {
        WD* d = (WD*)fn_80079150(0x44);
        if (d != NULL) {
            s16 a = o->a26;
            wfInit(&d->w, -4, -0x1c, 0x100, 4, 0x104, 0x20, a - 5, 0x10);
            d->w.vt = lbl_8038FA04;
            d->a40 = 0;
            ((VO0N*)d)->v2C();
        }
        o->a88 = d;
        uiWindowAddChild(o, d);
    }
}

void shopItemListWindowSetSelected(LW* o, void* a) {
    FE10_SLOT(void, o->a70) = a;
    o->v50(a);
#if TARGET_PC
    *(int*)((u8*)fe10_p32(*(u32*)((u8*)o + 0x88)) + 0x40) = *(int*)&o->a70;   /* 32-bit slots */
#else
    *(int*)((u8*)*(void**)((u8*)o + 0x88) + 0x40) = o->a70;
#endif
}
u32 forgeOptionWindowCursorPoint(const LW* o) {
    u32 r[3]; XY p;
    s16 h = o->rowH;
    s16 c = ((LW*)o)->v34();
    s16 x = o->tx;
    s16 y = o->ty;
    switch (c) {
    case 0: case 1: case 2: case 3:
        y += c * h;
        break;
    case 4:
        y = 0x98;
        break;
    case 5:
        y = 0xc4;
        break;
    case 6:
        y = 0xe5;
        break;
    }
    p.x = x;
    p.y = y;
    return *(u32*)uiNodeMapPoint((void*)o, r, &p);
}

void itemSlotNameTruncate(void*, void*);
void* itemSlotNameText(void*);
struct C4 { u8 r, g, b, a; };
struct It { u8 p[5]; u8 fl; u8 p6[0x18]; s8 a1e, a1f, a20, a21; u8 a22[4]; };
extern const C4 lbl_804CFBDC;
#define COLK 0x80,0x80,0x80,0xff
void forgeOptionWindowSetItem(LW* o, It* it) {
    It* old = FE10_SLOT(It, o->a70);
    if (old != NULL) old->fl &= ~0x20;
    FE10_SLOT(It, o->a70) = it;
    if (!(it->fl >> 5 & 1)) {
        itemSlotNameTruncate(FE10_SLOT(It, o->a70), itemSlotNameText(it));
        (FE10_SLOT(It, o->a70))->a1e = 0;
        (FE10_SLOT(It, o->a70))->a1f = 0;
        (FE10_SLOT(It, o->a70))->a20 = 0;
        (FE10_SLOT(It, o->a70))->a21 = 0;
        {
            It* q;
            C4 c = {COLK};
            q = FE10_SLOT(It, o->a70);
            q->a22[0] = c.r;
            q->a22[1] = c.g;
            q->a22[2] = c.b;
            q->a22[3] = c.a;
        }
        (FE10_SLOT(It, o->a70))->fl |= 0x20;
    }
    o->v50(FE10_SLOT(It, o->a70));
#if TARGET_PC
    *(int*)((u8*)fe10_p32(*(u32*)((u8*)o + 0x1b8)) + 0x40) = *(int*)&o->a70;   /* 32-bit slots */
#else
    *(int*)((u8*)*(void**)((u8*)o + 0x1b8) + 0x40) = o->a70;
#endif
}

void forgeCoinFrameDraw(int, int, int);
void forgeCoinPanelDrawFrame(LW* o) { o->v14(); forgeCoinFrameDraw(0, 0, 0x10); }
void forgeCardListUpdate(LW* o) { o->v24(); }
void forgeItemCaptionFrameDraw(int, int, int, int, u32);
void forgeItemCaptionDrawFrame(LW* o) {
    o->v14();
    forgeItemCaptionFrameDraw(0, 0, (s16)(o->x1 - o->x0), (s16)(o->y1 - o->y0), o->flags);
}
#if TARGET_PC
void* forgeCardPanelItemName(u8* o) { return messageTextResolve(*(const FE10_BP32(const char)*)fe10_p32(*(u32*)(o + 0x44))); }   /* FSHOP_CARD_DATA: BE message-id pointer */
#else
void* forgeCardPanelItemName(u8* o) { return messageTextResolve(**(const char***)(o + 0x44)); }
#endif
u32 forgeCardPanelItemBonusData(u8* o) { return *(u32*)(o + 0x44) + 4; }
void* residentDataFindByName(void*);
struct Ent12 { u32 a, b, c; };
struct H12 { u32 n; Ent12 e[1]; };
void forgeCardPanelItemSet(u8* o, s8 k) {
    u8* d = (u8*)residentDataFindByName(lbl_80371974 + 0x17d) + 4;
    o[0x40] = k;
#if TARGET_PC
    *(u32*)(o + 0x44) = fe10_c32((const void*)(d + k * 0xc));
#else
    *(u8**)(o + 0x44) = d + k * 0xc;
#endif
}
void memcpy(void*, const void*, u32);
void forgeCardListCommitRandomState(u8* o) { memcpy((u8*)lbl_803CAB38 + 0x94, o + 0x62, 6); }
#if TARGET_PC
class V3C { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } };
#else
class V3C { public: virtual int v08(); virtual int v0C(void*, int); };
#endif
void forgeCardListRemoveCard(V3C* o, int i) {
#if TARGET_PC   /* +0x4C: five 32-bit card slots (Wii layout) */
    u32* s = (u32*)o + 0x13 + i;
    if (*s != 0) {
        o->v0C(fe10_p32(*s), 0);
        *s = 0;
    }
#else
    void** s = (void**)o + 0x13 + i;
    if (*s != NULL) {
        o->v0C(*s, 0);
        *s = NULL;
    }
#endif
}
u32 forgeCardListCursorPoint(const u8* o) {
    u32 r; XY p;
    p.y = *(s16*)(o + 0x20) + 0x5b;
    p.x = *(s16*)(o + 0x1e) + *(s16*)(o + 0x6a) * 0x78 + 0x3c;
    return *(u32*)uiNodeMapPoint((void*)o, &r, &p);
}
void forgeCardListMoveCursor(u8* o) {
    if (!inputBlocked() && o[0x60] == 1) {
        int a = ((VO0N*)lbl_804CB5B8)->v3C();
        int b = lbl_804CB5B8->v48();
        s16 old = *(s16*)(o + 0x6a);
        if (a & 0x100001) {
            if (old > 0) {
                *(s16*)(o + 0x6a) = old - 1;
            } else {
                if (a == b) *(s16*)(o + 0x6a) = 4;
            }
        } else if (a & 0x200002) {
            if (old < 4) {
                *(s16*)(o + 0x6a) = old + 1;
            } else {
                if (a == b) *(s16*)(o + 0x6a) = 0;
            }
        }
        if (old != *(s16*)(o + 0x6a)) {
            soundSfxStart(lbl_80371974 + 0x34, 0.0f);
        }
    }
}
extern void* lbl_8038F868[];
void forgeCardPanelFree(void*);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct S4C { FE10_P32(void) vt; u8 p[0x44]; FE10_P32(void*) a48; };
#else
struct S4C { void* vt; u8 p[0x44]; void** a48; };
#endif
S4C* forgeCardPanelDtor(S4C* o, int del) {
    if (o != NULL) {
        o->vt = lbl_8038F868;
        if (o->a48 != NULL) {
            *o->a48 = NULL;
            gSceneDeferredCallAdd(forgeCardPanelFree, o->a48);
        }
        if (del > 0) fn_80079210(o);
    }
    return o;
}
#if TARGET_PC
class V343 { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); }
};
#else
class V343 { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(int);
};
#endif
void forgeCoinPanelDraw(V343* o, int a) { o->v30(); o->v34(a); }
f64 fn_80295A9C(f64, f64);
#define MODK 360.0
#define ADDK 180.0f
struct A44 { u8 p[0x44]; f32 a44; };
#if TARGET_PC
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; FE10_P32(A44) a40; };
#else
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; A44* a40; };
#endif
void procFlipForgeCardDtor(S44* o) {
    f32 v = o->a3c;
    A44* t = o->a40;
    t->a44 = fn_80295A9C(v, MODK);
}
f32 easeValue(f32, f32, f32, f32, int);
/* procFlipForgeCardDraw: near miss, see wip/fn_802135E0.cpp */
void procFlipForgeCardDraw(S44* o);

extern void* lbl_8038F7BC[];
/* procFlipForgeCardSpawn: near miss, see wip/fn_802135E0.cpp */
void procFlipForgeCardSpawn(u8* t, s8 k, int n, void* par, int mode);

int textWidthEscaped(f32, const void*, int);
void fn_80290D04(void*, int, const char*, ...);

void forgeItemCaptionDrawContent(LW* o, s16 x, s16 y, const char* m, int k) {
    char buf[0x40];
    int fh;
    s16 w = (s16)(o->ix1 - o->ix0) - o->tx * 2;
    fh = (0x1b - textLineHeightScaled(1.0f, -1)) >> 1;
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    if (k > 0) {
        fn_80290D04(buf, 0x40, lbl_80371974 + 0x18d, messageTextResolve(m), 4, k);
    } else {
        fn_80290D04(buf, 0x40, lbl_80371974 + 0x19c, messageTextResolve(m));
    }
    {
        int tw = textWidthEscaped(1.0f, buf, -1);
        textDrawFormattedSized(1.0f, 0.0f, (s16)(x + ((w - tw) >> 1)), (s16)(y + fh), 1, 1, 0, buf);
    }
}
}
