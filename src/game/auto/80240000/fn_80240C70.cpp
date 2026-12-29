#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class VObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void vcall() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
};
#else
class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void vcall();
};
#endif
extern "C" {
void windowResizableDraw(s32, s32, s32, s32, s32);
void conversationListBorderDraw(s8 *arg0) {
    ((VObj *) arg0)->vcall();
    windowResizableDraw(0, 0, (s16) (M2C_FIELD(arg0, s16 *, 0xE) - M2C_FIELD(arg0, s16 *, 0xA)), (s16) (M2C_FIELD(arg0, s16 *, 0x10) - M2C_FIELD(arg0, s16 *, 0xC)), M2C_FIELD(arg0, s32 *, 0x38));
}
}
