#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
struct PadBase { u8 pad[0x44]; };
#if TARGET_PC
class VObj : public PadBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
};
#else
class VObj : public PadBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
};
#endif
extern "C" {
void iconSheetReload(VObj *arg0) {
    arg0->v3();
    arg0->v1();
}
}
