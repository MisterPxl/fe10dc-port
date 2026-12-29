#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void effectSetPosition(s8 *arg0, f32 farg0, f32 farg1, f32 farg2) {
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), f32 *, 0x1C) = farg0;
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), f32 *, 0x1C) = farg0;
#endif
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), f32 *, 0x20) = farg1;
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), f32 *, 0x20) = farg1;
#endif
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), f32 *, 0x24) = farg2;
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), f32 *, 0x24) = farg2;
#endif
}
