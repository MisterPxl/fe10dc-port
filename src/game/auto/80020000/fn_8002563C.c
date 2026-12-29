#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void sysMessWinOpenConfirm(void *, int, const char *, unsigned char, void *, int);
#else
M2C_UNK sysMessWinOpenConfirm();
#endif
extern u8 lbl_80361260[0xa8];

#if TARGET_PC
void memcardEccCritErrorOpen(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void memcardEccCritErrorOpen(s32 arg0)
#endif
{
    sysMessWinOpenConfirm(lbl_80361260 + 0x32, 0, 0, 1, arg0, 1);
}
