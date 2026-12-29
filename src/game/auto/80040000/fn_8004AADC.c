#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * menuNodeCreate(void *, void *, int);
#else
M2C_UNK menuNodeCreate();
#endif
extern u8 lbl_803CAA5C[0xc];

#if TARGET_PC
void actionOpenItemListMenu(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void actionOpenItemListMenu(s32 arg0)
#endif
{
    menuNodeCreate(lbl_803CAA5C, arg0, 0);
}
