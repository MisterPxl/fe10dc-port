#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * menuNodeCreate(void *, void *, int);
#else
M2C_UNK menuNodeCreate();
#endif
extern u8 lbl_803CAA44[0xc];

#if TARGET_PC
void actionOpenShootMenu(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void actionOpenShootMenu(s32 arg0)
#endif
{
    menuNodeCreate(lbl_803CAA44, arg0, 0);
}
