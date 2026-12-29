#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class V {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void s0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void s1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void s2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void s3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void s4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void s5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void s6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void s7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void s8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void s9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void s10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void s11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void s12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void s13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
};
#else
class V {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13();
};
#endif
extern "C" {
V *inputSlotAt(int);
void scriptGetRepeat(int i) {
    inputSlotAt(i)->s13();
}
}
