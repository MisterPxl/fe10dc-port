#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
int textLineHeightScaled(f32, int);
void cursorArrowBounceDraw(int, int, int);
int fn_8028DB44(int);
void shopListWindowMoveCursor(void*, void*);
void uiFadeTaskCreateOut(void*, void*, int);
void uiWindowAddChild(void*, void*);
void uiFadeTaskCreate(void*, void*, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiPagedWindowSetPage(void*, s16);
typedef void (RObj::*MF)(void*);
#if TARGET_PC
struct FnT { MF f; FE10_P32(void) arg; };
#else
struct FnT { MF f; void* arg; };
#endif
extern MF lbl_803904C4;
static inline FnT forEach(LNode*& n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
struct KB;
const char* messageTextResolve(const char*);
int textWidthEscaped(const char*, int, f32);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void forgeCaptionRuleDraw(int, int, int);
void forgeCaptionRuleAltDraw(int, int, int);
extern const char* lbl_803904A8[];
extern char lbl_80372034[];
extern MF lbl_803904B8;
#if TARGET_PC
struct KVX { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v5c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } };
#else
struct KVX { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual int v34(); virtual int v38(); virtual int v3c(); virtual void v40(); virtual int v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2[5]; int x34; struct Ctx_x38_t { u8 p[8]; FE10_P32(void) x8; }; FE10_P32(Ctx_x38_t) x38; };
#else
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2[5]; int x34; struct { u8 p[8]; void* x8; }* x38; };
#endif
#if TARGET_PC
struct KV { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } KB* v10(int a0, int a1) { return fe10_vcall_vt<KB*>(this, this->fe10_vt, 0x10, a0, a1); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } };
#else
struct KV { virtual void v08(); virtual void v0c(); virtual KB* v10(int, int); virtual void v14(); virtual void v18(void*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual int v34(); virtual int v38(); virtual int v3c(); };
#endif
#if TARGET_PC
struct KB { u8 p[0x1e]; s16 x1e, x20; u8 p2[0x22]; FE10_P32(LNode) x44; FE10_P32(LNode) x48; s16 p4c; u8 p3[2]; s16 x50, x52, x54; u8 p4[6]; f32 x5c; u8 p5[0x10]; int x70; FE10_P32(void) x74; u8 p6[4]; FE10_P32(void) x7c[2]; };
#else
struct KB { u8 p[0x1e]; s16 x1e, x20; u8 p2[0x22]; LNode* x44; LNode* x48; s16 p4c; u8 p3[2]; s16 x50, x52, x54; u8 p4[6]; f32 x5c; u8 p5[0x10]; int x70; void* x74; u8 p6[4]; void* x7c[2]; };
#endif
struct KL { u8 p[0x40]; s16 x40, x42, x44; };
void nameEntryCommandListDrawCursor(KB* o, Ctx* a) {
    ((KV*)o)->v18(a);
        int hl;
    LNode* n;
    s16 k;
    int h;
    LNode* sent;
    s16 px;
    s16 x;
    s16 y;
    s16 py;
    k = o->x54;
    {
    int i = ((KV*)o)->v34();
    x = o->x1e - 0x5f;
    y = o->x20 + 3;
    switch ((s16)i) {
    case 0: y += i * k; break;
    case 1: y = 0x78; break;
    case 2: y = 0x99; break;
    case 3: y = 0xba; break;
    }
    }
    px = o->x50;
    if (px == -0x8000 || (py = o->x52) == -0x8000 || (fn_8028DB44(px - x) <= 1 && fn_8028DB44(py - y) <= 1)) {
        o->x50 = x;
        o->x52 = y;
    } else {
        o->x50 = (px + x + 1) >> 1;
        o->x52 = (y + o->x52 + 1) >> 1;
    }
    if (((KV*)o)->v3c()) {
        hl = 0;
        int f = 0;
        int b = 0;
        if (a->x2d || a->x2e) b = 1;
        if (!b) {
            void* t;
            if (a->x34) t = a->x38->x8; else t = 0;
            if (t == o) f = 1;
        }
        if (f && o->x70 == 0) hl = 1;
        gfxStateBegin();
        gfxDepthAdd(-2.0f);
        gfxStateEnd();
        h = o->x54;
        h = (h - textLineHeightScaled(1.0f, -1)) >> 1;
        cursorArrowBounceDraw(o->x50, o->x52 + h, hl);
    }
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
    {
        FnT ft;
        ft.f = lbl_803904C4;
        ft.arg = a;
        sent = (LNode*)&o->x44;
        forEach((n = o->x48), sent, ft);
    }
}
void nameEntryCommandListMoveCursor(KB* o, void* p) {
    int prev = ((KV*)o)->v34();
    shopListWindowMoveCursor(o, p);
    if ((s16)prev != (s16)((KV*)o)->v34()) {
        prev = -1;
        switch ((s16)((KV*)o)->v34()) {
        case 0: prev = 0; break;
        }
        if (prev >= 0) {
            KB* c = ((KV*)o)->v10(0x81, 0);
            KB* q = (KB*)((u8*)o + prev * 4);
            if (c != q->x7c[0]) {
                if (c) uiFadeTaskCreateOut(p, c, 0);
                uiWindowAddChild(o, q->x7c[0]);
                uiFadeTaskCreate(p, q->x7c[0], 1);
                uiSlideTaskMoveEntryToEnd(p, o);
            }
        }
    }
    {
        KB* c = ((KV*)o)->v10(0x81, 0);
        if (c) {
            int m = ((KV*)c)->v38();
            int s = (int)c->x5c;
            int h = ((KV*)c)->v34();
            uiPagedWindowSetPage(o->x74, m * h - s);
        }
    }
}
}
