#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void effectSetUniformSize(s8 *arg0, f32 farg0) {
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), f32 *, 0x4C) = farg0;
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), f32 *, 0x4C) = farg0;
#endif
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), f32 *, 0x50) = farg0;
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), f32 *, 0x50) = farg0;
#endif
#if TARGET_PC
    M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), f32 *, 0x54) = farg0;
#else
    M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), f32 *, 0x54) = farg0;
#endif
}
