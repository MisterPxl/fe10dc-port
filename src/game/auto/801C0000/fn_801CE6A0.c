#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO short unitEffectiveMaxHp(void *);
#else
s16 unitEffectiveMaxHp();
#endif

void fighterRecordInitFromUnit(s8 *arg0, s8 *arg1) {
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 0) = fe10_c32((const void*)(arg1));
#else
    M2C_FIELD(arg0, s8 **, 0) = arg1;
#endif
    if (arg1 != NULL) {
        if ((s32) M2C_FIELD(arg1, s32 *, 0x3F0) != 0) {
            M2C_FIELD(arg0, s16 *, 6) = (s16) (s8) M2C_FIELD(arg1, u8 *, 0x114);
            M2C_FIELD(arg0, s16 *, 8) = (s16) (s8) M2C_FIELD(arg1, u8 *, 0x114);
            M2C_FIELD(arg0, s16 *, 0xA) = (s16) (s8) M2C_FIELD(arg1, u8 *, 0x114);
            M2C_FIELD(arg0, s16 *, 0xC) = unitEffectiveMaxHp(arg1);
            M2C_FIELD(arg0, s16 *, 0xE) = 0;
        } else {
            M2C_FIELD(arg0, s16 *, 6) = 0;
            M2C_FIELD(arg0, s16 *, 8) = 0;
            M2C_FIELD(arg0, s16 *, 0xA) = 0;
            M2C_FIELD(arg0, s16 *, 0xC) = 0;
            M2C_FIELD(arg0, s16 *, 0xE) = 0;
        }
        M2C_FIELD(arg0, s16 *, 0x10) = (s16) M2C_FIELD(arg1, s16 *, 0x448);
        M2C_FIELD(arg0, s16 *, 0x12) = (s16) M2C_FIELD(arg1, s16 *, 0x44A);
        M2C_FIELD(arg0, s16 *, 0x14) = (s16) M2C_FIELD(arg1, s16 *, 0x44E);
        M2C_FIELD(arg0, s16 *, 0x16) = (s16) M2C_FIELD(arg1, s16 *, 0x458);
    }
}
