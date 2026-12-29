#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class V { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int s0() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int s1() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int s2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int s3() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int s4() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int s5() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int s6() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int s7() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int s8() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int s9() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int s10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int s11() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int s12() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int s13() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int s14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int s15() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int s16() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } };
#else
class V { public: virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); };
#endif
extern "C" {
#if TARGET_PC
FE10_PROTO void procScriptGotoState(p32arg, s32);
#else
void procScriptGotoState(s32, s32);
#endif
s8 *saveGameBlockAddress();
extern V *lbl_804CB5B8;
#if TARGET_PC
void finEffectSkipOnInput(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void finEffectSkipOnInput(s32 arg0)
#endif
{
    if (((u8) M2C_FIELD(saveGameBlockAddress(), u8 *, 0x34) > 1U) && (lbl_804CB5B8->s16() & 0x4000)) {
        procScriptGotoState(arg0, 0x63);
    }
}
}
