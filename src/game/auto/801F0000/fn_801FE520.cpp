#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
class V { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int s0() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int s1() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int s2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int s3() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int s4() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int s5() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int s6() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int s7() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int s8() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int s9() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int s10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int s11() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int s12() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } };
#else
class V { public:
 virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5();
 virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); };
#endif
extern "C" {
#if TARGET_PC
FE10_PROTO s8 * spriteCreateActive(void *, p32arg);
#else
s8 * spriteCreateActive(void *, s32);
#endif
void uiWindowTaskInit(s8 *);
void uiSlideTaskInsertEntry(s8 *, V *);
extern u8 lbl_8038DDC0[0x38];
void outfitScrollListPageFlipSpawn(V *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s8 *temp_r3;
    if (arg2 != arg0->s11()) {
        temp_r3 = spriteCreateActive(lbl_8038DDC0, arg1);
        if (temp_r3 != NULL) {
            uiWindowTaskInit(temp_r3);
        }
        uiSlideTaskInsertEntry(temp_r3, arg0);
        M2C_FIELD(arg0, s8 *, 0x50) = 1;
        M2C_FIELD(temp_r3, s16 *, 0x42) = 4;
        M2C_FIELD(temp_r3, s32 *, 0x44) = arg2;
        M2C_FIELD(temp_r3, s32 *, 0x48) = arg3;
    }
}
}
