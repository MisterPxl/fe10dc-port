#include "game/names.h"
/* procFileMenuStep: file menu sound fade; saveStreamDtor: buffer holder destructor; helpWindowSetScissorFromRect: help window scissor callback. */
#include "game/rF_8017F400/types.h"
extern "C" {
#if TARGET_PC
class Snd { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); } void v28(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); } };
#else
class Snd { public: virtual void v08(); virtual void v0C(); virtual int v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(int); virtual void v28(int); };
#endif
typedef struct Fm { u8 pad[0x14]; u8 x14; } Fm;
#if TARGET_PC
typedef struct Buf { void* p; void* q; u32 n, nHi; u8 own; void* vt; } Buf;   /* host MemStream layout (rD fn_80089AA8.cpp) */
#else
typedef struct Buf { void* p; u8 pad4[0xc-4]; u8 own; u8 padd[3]; void* vt; } Buf;
#endif
typedef struct HW { u8 pad[0xf4]; f32 xf4, xf8; u8 padfc[0x10c-0xfc]; f32 x10c, x110; } HW;
extern Fm* lbl_804CB934;
extern int gameControllerWord60(void);
extern Snd* soundBgmSlotGet(int);
extern void soundBgmVolumeRamp(int, f32, f32);
extern char lbl_80380940[];
extern void gameHeapFree(void*);
extern void fn_80079210(void*);
extern HW lbl_8041EB20;
extern void fn_803080DC(u32, u32, u32, u32);
void procFileMenuStep(void) {
    f32 v = 500.0f;
    switch (lbl_804CB934->x14) {
    case 5:
    case 0:
        if (gameControllerWord60() != 0x1e) {
            Snd* s = soundBgmSlotGet(3);
            if (s && s->v10()) {
                int k = gameControllerWord60();
                switch (k) {
                case 0x1f: case 0x20: case 0x21:
                    v = 1500.0f;
                    s->v24(0x5dc);
                    break;
                default:
                    s->v28(0xfa);
                    break;
                }
            }
        }
        break;
    }
    soundBgmVolumeRamp(6, 1.0f, v);
}
Buf* saveStreamDtor(Buf* b, int del) {
    if (b) {
        if (b) {
            if (b) {
                b->vt = lbl_80380940;
                if (b->own) {
                    gameHeapFree(b->p);
                    b->p = 0;
                    b->own = 0;
                }
            }
        }
        if (del > 0) fn_80079210(b);
    }
    return b;
}
void helpWindowSetScissorFromRect(void) {
    HW* w = &lbl_8041EB20;
    f32 c, b, a;
    c = w->x10c;
    b = w->xf8;
    a = w->xf4;
    fn_803080DC(8.0f + a, 8.0f + b, c - 16.0f, w->x110 - 8.0f);
}
}
