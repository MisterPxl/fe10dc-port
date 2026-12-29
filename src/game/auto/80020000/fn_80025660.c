#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void saveSystemDataInit(void *);
FE10_PROTO void saveHeaderClearFields(void *);
FE10_PROTO int * saveSystemBlockAddress(void);
FE10_PROTO int * saveGameBlockAddress(void);
FE10_PROTO void sysMessWinOpenConfirm(void *, int, const char *, unsigned char, void *, int);
#else
M2C_UNK saveSystemDataInit(M2C_UNK);
M2C_UNK saveHeaderClearFields(M2C_UNK);
M2C_UNK saveSystemBlockAddress();
M2C_UNK saveGameBlockAddress();
M2C_UNK sysMessWinOpenConfirm();
#endif
extern u8 lbl_80361260[0xa8];
extern s32 lbl_804CB700;

#if TARGET_PC
void cardStatusCorruptDataOpen(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void cardStatusCorruptDataOpen(s32 arg0)
#endif
{
    sysMessWinOpenConfirm(lbl_80361260 + 0x47, 0, 0, 1, arg0, 1);
    lbl_804CB700 = lbl_804CB700 | 0x200000 | 0x100;
    saveSystemDataInit(saveSystemBlockAddress());
    saveHeaderClearFields(saveGameBlockAddress());
}
