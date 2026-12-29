#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
FE10_PROTO char * messageTextResolve(p32arg);
#else
int messageTextResolve(int);
#endif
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
int textLineHeightScaled(f32, int);
void uiTextDrawColour(int, int, int, const char*, ...);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(void*);
#endif
void gfxAppendText(const char*);
void gfxDrawEnd(void);
void fn_803080DC(int, int, int, int);
extern char lbl_8036ED78[];
struct Rect16 { s16 x, y, w, h; };
void uiNodeMapPoint(void*, s16*, s16*);
struct GXC { u8 r, g, b, a; };
#if TARGET_PC
class Lbl { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
 void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } GXC* v34() { return fe10_vcall_vt<GXC*>(this, this->fe10_vt, 0x34); }
 void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } const char* v40() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
 u8 pad[0xe]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e, x20; u8 p2[0x16]; int x38; u8 p3[4]; int x40; s16 x44; u8 p4[2]; s16 x48, x4a, x4c, x4e; };
#else
class Lbl { public:
 virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
 virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual GXC* v34();
 virtual void v38(); virtual void v3C(); virtual const char* v40(); virtual int v44();
 u8 pad[0xe]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e, x20; u8 p2[0x16]; int x38; u8 p3[4]; int x40; s16 x44; u8 p4[2]; s16 x48, x4a, x4c, x4e; };
#endif
void uiWindowApplyScissor(void*, Rect16*);
static inline void rectSet(Lbl* o, s16 a, s16 b, s16 c, s16 d) {
    o->x48 = a;
    o->x4a = b;
    o->x4c = c;
    o->x4e = d;
}
void uiTextLineWindowDrawText(Lbl* o) {
    
    const char* s;
    int x;
    int h;
    int y;
    int hh;

    o->v18();
    x = o->x1e;
    h = o->x44;
    y = o->x20;
    hh = (s16)(y + ((h - textLineHeightScaled(1.0f, -1)) >> 1));
    s = o->x40 ? (const char*)messageTextResolve(o->x40) : lbl_8036ED78;
    if (s != NULL) {
        rectSet(o, 0, 0, o->x16 - o->x12, o->x18 - o->x14);
        uiNodeMapPoint(o, &o->x48, &o->x48);
        uiNodeMapPoint(o, &o->x4c, &o->x4c);
        gfxStateBegin();
        gfxSetStateCallback((void*)uiWindowApplyScissor, &o->x48);
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, (u16)(o->x38 | 3));
        gfxStateEnd();
        uiTextDrawColour(x, hh, 0x1f, s);
        gfxStateBegin();
        gfxClearStateCallback();
        gfxStateEnd();
    }
}
static inline void sr5(s16 w, s16 h, const Rect16& r) { fn_803080DC(r.x, r.y, w, h); }
void uiWindowApplyScissor(void* a, Rect16* src) {
    Rect16 r = *src;
    r.x = r.x < 0 ? 0 : r.x > 0x7ff ? 0x7ff : r.x;
    r.y = r.y < 0 ? 0 : r.y > 0x7ff ? 0x7ff : r.y;
    r.w = r.w < 0 ? 0 : r.w > 0x7ff ? 0x7ff : r.w;
    r.h = r.h < 0 ? 0 : r.h > 0x7ff ? 0x7ff : r.h;
    sr5(r.w - r.x, r.h - r.y, r);
}
}
