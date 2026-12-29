#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplRelease(void **);
#else
M2C_UNK tplRelease();
#endif
extern s32 lbl_804CB700;

#if TARGET_PC
void openingLogoFinish(s8 *arg0) /* host: a Proc pointer (proc onEnd callback) */
#else
void openingLogoFinish(s32 arg0)
#endif
{
    tplRelease(arg0 + 0x30);
    lbl_804CB700 |= 0x10000000;
}
