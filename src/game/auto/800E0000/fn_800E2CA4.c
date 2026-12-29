#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
FE10_PROTO void effectRecordPreload(char *);
#else
M2C_UNK procScriptGotoState();
M2C_UNK effectRecordPreload();
#endif
s32 gameTimeCounterGet();

void procEffectTaskInit(s8 *arg0) {
    s32 var_r3;
    s8 *temp_r3;
    s8 *temp_r3_2;

#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), s32 *, 0x14) = gameTimeCounterGet();
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), s32 *, 0x14) = gameTimeCounterGet();
#endif
#if TARGET_PC
    temp_r3 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r3 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    if (M2C_FIELD(temp_r3, s32 *, 0x18) & 0x8000) {
#if TARGET_PC
        temp_r3_2 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0xC4)));
#else
        temp_r3_2 = M2C_FIELD(temp_r3, s8 **, 0xC4);
#endif
        if (temp_r3_2 == NULL) {
            var_r3 = 0;
        } else {
#if TARGET_PC
            var_r3 = (s32)fe10_ld32(temp_r3_2 + 4);   /* ModelDef name (FE10Data file data: big-endian) */
#else
            var_r3 = M2C_FIELD(temp_r3_2, s32 *, 4);
#endif
        }
#if TARGET_PC
        effectRecordPreload((char *)fe10_p32((u32)var_r3));
#else
        effectRecordPreload(var_r3);
#endif
        return;
    }
    procScriptGotoState(arg0, 0);
}
