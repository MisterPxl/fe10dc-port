#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class V { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int s0() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int s1() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int s2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int s3() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int s4() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int s5() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int s6() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int s7() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int s8() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int s9() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int s10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int s11() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int s12() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int s13(s32 a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C, a0); } };
#else
class V { public: virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(s32); };
#endif
extern "C" {
void shopCountPanelDraw(V *arg0, s32 arg1) {
    arg0->s12();
    arg0->s13(arg1);
}
}
