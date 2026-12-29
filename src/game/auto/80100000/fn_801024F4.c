#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * effectSpawnByName(char *, void *, ...);
FE10_PROTO void effectSetSlotAlt(char *, int, void *, ...);
FE10_PROTO void effectAimAtUnit(void *, void *);
FE10_PROTO typedef struct FE10_Vec3 { f32 x, y, z; } FE10_Vec3;
FE10_PROTO FE10_Vec3 /* by value */ unitModelCentrePosition(void *);
#else
s8 * effectSpawnByName();
M2C_UNK effectSetSlotAlt();
M2C_UNK effectAimAtUnit();
M2C_UNK unitModelCentrePosition();
#endif
extern u8 transformEffectFlashStart[0x144];
extern u8 transformEffectModelSwap[0x1a8];
extern u8 lbl_80367D50[0x140];

void procMuTransformEffectSpawn(s8 *arg0) {
#if !TARGET_PC
    M2C_UNK sp8;   /* really the 12-byte Vec unitModelCentrePosition returns */
#endif
    s8 *temp_r3;
    s8 *temp_r6;

    temp_r3 = effectSpawnByName(lbl_80367D50 + 0x10C, arg0, lbl_80367D50);
    if (temp_r3 != NULL) {
#if TARGET_PC
        unitModelCentrePosition(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)));
        effectAimAtUnit(temp_r3, fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x30)));
#else
        unitModelCentrePosition(&sp8, M2C_FIELD(arg0, s32 *, 0x30));
        effectAimAtUnit(temp_r3, M2C_FIELD(arg0, s32 *, 0x30));
#endif
#if TARGET_PC
        M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30))), u32 *, 0x98) = fe10_c32((const void*)(transformEffectFlashStart));
#else
        M2C_FIELD(M2C_FIELD(temp_r3, s8 **, 0x30), M2C_UNK **, 0x98) = transformEffectFlashStart;
#endif
#if TARGET_PC
        temp_r6 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0x30)));
#else
        temp_r6 = M2C_FIELD(temp_r3, s8 **, 0x30);
#endif
#if TARGET_PC
        M2C_FIELD(temp_r6, u32 *, 0x9C) = fe10_c32((const void*)(transformEffectModelSwap));
#else
        M2C_FIELD(temp_r6, M2C_UNK **, 0x9C) = transformEffectModelSwap;
#endif
        effectSetSlotAlt(temp_r3, 0, arg0, temp_r6, transformEffectModelSwap);
    }
}
