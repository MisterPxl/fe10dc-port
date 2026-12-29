#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * effectSpawnByName(char *, void *);
#else
s8 * effectSpawnByName();
#endif
#if TARGET_PC
FE10_PROTO void effectSetPosition(void *, float, float, float);
#else
M2C_UNK effectSetPosition();
#endif
#if TARGET_PC
FE10_PROTO int skillTableHasName(void *, void *);
FE10_PROTO void procFocusSpawn(int, int, char, int, void *);
#else
s32 skillTableHasName();
M2C_UNK procFocusSpawn();
#endif
extern u8 warpSourceFlashStart[0xe0];
extern u8 lbl_80367D50[0x140];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA524;
#else
extern s32 lbl_804CA524;
#endif

void warpEffectChainInit(s8 *arg0) {
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    u8 var_r3;
    s8 *temp_r31;
    s8 *temp_r3;
    s8 *var_r3_2;

#if TARGET_PC
    temp_r31 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r31 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    temp_f31 = M2C_FIELD(temp_r31, f32 *, 4);
    temp_f30 = M2C_FIELD(temp_r31, f32 *, 8);
    temp_f29 = M2C_FIELD(temp_r31, f32 *, 0xC);
    if (skillTableHasName(temp_r31 + 0x12C, lbl_804CA524) != 0) {
        var_r3 = M2C_FIELD(temp_r31, u8 *, 0x118);
        if ((s8) var_r3 == -1) {
#if TARGET_PC
            var_r3 = M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0xEC))), u8 *, 0xE1);
#else
            var_r3 = M2C_FIELD(M2C_FIELD(temp_r31, s8 **, 0xEC), u8 *, 0xE1);
#endif
        }
        switch ((s8) var_r3) {                      /* irregular */
        case 1:
            var_r3_2 = lbl_80367D50 + 0x53;
            break;
        case 2:
            var_r3_2 = lbl_80367D50 + 0x67;
            break;
        case 3:
            var_r3_2 = lbl_80367D50 + 0x7B;
            break;
        default:
            var_r3_2 = lbl_80367D50 + 0x8F;
            break;
        }
    } else {
        var_r3_2 = lbl_80367D50 + 0xA1;
    }
    temp_r3 = effectSpawnByName(var_r3_2, arg0);
    if (temp_r3 != NULL) {
#if TARGET_PC
        effectSetPosition(temp_r3, temp_f31, temp_f30, temp_f29);
#else
        effectSetPosition(temp_f31, temp_f30, temp_f29);
#endif
#if TARGET_PC
        M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30))), u32 *, 0x9C) = fe10_c32((const void*)(warpSourceFlashStart));
#else
        M2C_FIELD(M2C_FIELD(temp_r3, s8 **, 0x30), M2C_UNK **, 0x9C) = warpSourceFlashStart;
#endif
        if (M2C_FIELD(arg0, u16 *, 0x34) & 0x10) {
            procFocusSpawn((s32) temp_f31, (s32) temp_f30, 0, 0, temp_r3);
        }
    }
}

