#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
struct Wx { u8 pad[0x31]; u8 x31; };
#if TARGET_PC
struct MA { u8 pad[0x18]; FE10_P32(Wx) x18; };
#else
struct MA { u8 pad[0x18]; Wx* x18; };
#endif
#if TARGET_PC
class VO { public: u8 pad[0x6C]; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v(Vec* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } };
#else
class VO { public: u8 pad[0x6C]; virtual void v(Vec*); };
#endif
#if TARGET_PC
struct H44 { u8 pad[0x44]; FE10_P32(VO) x44; };
#else
struct H44 { u8 pad[0x44]; VO* x44; };
#endif
struct Grid { s32 w, h; u8 pad[0x20000]; };
struct P14 { u8 pad[8]; f32 x8, xc; };
#if TARGET_PC
struct C5 { u8 pad[0x14]; FE10_P32(P14) x14; };
#else
struct C5 { u8 pad[0x14]; P14* x14; };
#endif
struct Cm { f32 x0, x4, x8, xc, x10; };
extern "C" {
extern u8 lbl_804CB834;
extern void weatherNodeSetKind(Wx*, int);
extern void weatherSparksFromLamps(Wx*);
void sceneryApplyWeather(MA* m) {
    Wx* w = m->x18;
    if (w) {
        int cur = lbl_804CB834;
        if (cur != w->x31) weatherNodeSetKind(w, cur);
        weatherSparksFromLamps(w);
    }
}
void procMapQuakeDtor(H44* h) {
    Vec a = {0.0f, 0.0f, 0.0f};
    Vec b = {0.0f, 0.0f, 0.0f};
    VO* o = h->x44;
    o->v(&a);
}
}
