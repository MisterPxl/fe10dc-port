#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
u32 strlen(const char*);
void* spriteCreateActive(void*, void*);
void uiWindowTaskInit(void*);
void actionStateSet(void*, int);
void* fn_80079150(u32);
void shopListWindowCtor(void*, int, int, int, int, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void* uiTaskWindowFindById(void*, int, int);
void nameEntryBufferSet(void*, const char*);
struct E { E() {} char c; };
void stringReplaceRange(void*, int, u32, const char*, const char*, E);
extern u8 lbl_803904D0[], lbl_803CA870[], lbl_80390540[];
#if TARGET_PC
struct V { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void* v10(int a0, int a1) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10, a0, a1); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0); } };
#else
struct V { virtual void v08(); virtual void v0c(); virtual void* v10(int, int); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(int); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct W80 { FE10_P32(void) vt; u8 p[4]; s16 x8; u8 p2[0x1e]; s16 x28; u8 p3[6]; f32 x30; u8 p4[0x3c]; int x70, x74, x78, x7c; };
#else
struct W80 { void* vt; u8 p[4]; s16 x8; u8 p2[0x1e]; s16 x28; u8 p3[6]; f32 x30; u8 p4[0x3c]; int x70, x74, x78, x7c; };
#endif
struct Str { u32 w; u32 sz; u32 x; };
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct P1 { u8 p[0x40]; FE10_P32(const char) x40; union { struct { u8 b0; }; u32 u; } x44; u32 x48; u32 x4c; };
#else
struct P1 { u8 p[0x40]; const char* x40; union { struct { u8 b0; }; u32 u; } x44; u32 x48; u32 x4c; };
#endif
P1* procBaseStringEditorSpawn(const char* a, const char* b, int c, void* d) {
    P1* o = (P1*)spriteCreateActive(lbl_803904D0, d);
    W80* w;
    if (o) {
        uiWindowTaskInit(o);
        o->x40 = 0;
        o->x44.u = 0;
        o->x48 = 0;
        o->x4c = 0;
    }
    actionStateSet(lbl_803CA870, 0);
    w = (W80*)fn_80079150(0x80);
    if (w) {
        shopListWindowCtor(w, 0x7a, 0x5e, 0x1ce, 0x11c, 0x1f4, 0);
        w->vt = lbl_80390540;
        w->x70 = 0;
        w->x74 = 0;
        w->x78 = 0;
        w->x7c = 0;
        ((V*)w)->v2c();
    }
    w->x8 = 0;
    w->x28 = 8;
    w->x30 = 0.0f;
    ((V*)w)->v38(0);
    uiSlideTaskInsertEntry(o, w);
    ((W80*)((V*)uiTaskWindowFindById(o, 0, 0))->v10(0x80, 0))->x7c = c;
    {
    V* q = (V*)uiTaskWindowFindById(o, 0, 0);
    o->x40 = a;
    nameEntryBufferSet(q->v10(0x80, 0), a);
    }
    {
    u32 sz;
    if ((o->x44.u >> 31) == 0) sz = o->x44.b0 & 0x7f; else sz = o->x48;

    stringReplaceRange(&o->x44, 0, sz, b, b + strlen(b), E());
    }
    return o;
}
}
