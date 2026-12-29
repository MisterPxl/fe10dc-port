#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class V { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int s0() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int s1() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int s2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int s3() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } };
#else
class V { public: virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); };
#endif
extern "C" {
void conversationFrameDraw(s32, s32, s32, s32);
void conversationFrameDrawFrame(V *arg0) {
    arg0->s3();
    conversationFrameDraw(0, 0, (s16) (M2C_FIELD(arg0, s16 *, 0xE) - M2C_FIELD(arg0, s16 *, 0xA)), M2C_FIELD(arg0, s32 *, 0x38));
}
}
