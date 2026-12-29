#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * fn_802910CC(char *, char *, unsigned int);
#else
M2C_UNK fn_802910CC();
#endif

void streamWriteStringPadded(s8 *arg0, s32 arg1, s32 arg2) {
#if TARGET_PC
    fn_802910CC((char *)(*(u8 **)((u8 *)arg0 + 8)), (char *)fe10_p32((u32)arg2), arg1);   /* MemStream.cur (host layout); arg2: 32-bit address */
    (*(u8 **)((u8 *)arg0 + 8)) += arg1;
#else
    fn_802910CC(M2C_FIELD(arg0, s32 *, 4), arg2, arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + arg1);
#endif
}
