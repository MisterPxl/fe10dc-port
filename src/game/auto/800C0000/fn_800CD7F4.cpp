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
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    s32 v4() { return fe10_vcall_vt<s32>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
};
#else
class VObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual s32 v4();
    virtual void v5();
};
#endif
#if TARGET_PC   /* sound record (sound_data*.cms): big-endian */
#include "fe10/endian.h"
#define ROOM_INDEX(p) ((s16)fe10_ld16((p) + 0x22))
#else
#define ROOM_INDEX(p) M2C_FIELD(p, s16 *, 0x22)
#endif
extern "C" {
#if TARGET_PC
FE10_PROTO p32ret saveSystemBlockAddress(void);
#else
s32 saveSystemBlockAddress();
#endif
#if TARGET_PC
FE10_PROTO s32 saveSystemTestUnlockBit(p32arg, s32);
FE10_PROTO void saveSystemSetUnlockBit(p32arg, s32);
#else
s32 saveSystemTestUnlockBit(s32, s32);
void saveSystemSetUnlockBit(s32, s32);
#endif
s32 soundMarkHeard(VObj *arg0) {
    s8 *temp_r31;
    s32 x;

#if TARGET_PC
    if ((arg0 == NULL) || (arg0->v4() == 0) || (temp_r31 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0xC))), (((s16) ROOM_INDEX(temp_r31) < 0) != 0)))
#else
    if ((arg0 == NULL) || (arg0->v4() == 0) || (temp_r31 = M2C_FIELD(arg0, s8 **, 0xC), (((s16) ROOM_INDEX(temp_r31) < 0) != 0)))
#endif
    {
        return 1;
    }
    x = saveSystemBlockAddress();
    if (saveSystemTestUnlockBit(x, ROOM_INDEX(temp_r31)) == 0) {
        x = saveSystemBlockAddress();
        saveSystemSetUnlockBit(x, ROOM_INDEX(temp_r31));
    }
    return 1;
}
}
