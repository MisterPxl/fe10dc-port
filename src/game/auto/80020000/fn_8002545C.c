#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
#else
s8 * gameDataSettingsPtr();
#endif
M2C_UNK ctrlInfoStripStartHideNow();
s32 saveHeaderIsValid(s8 *);
#if TARGET_PC
FE10_PROTO void saveStartWriteSuspend(unsigned char, void *);
#else
M2C_UNK saveStartWriteSuspend();
#endif
s8 * saveGameBlockAddress();
#if TARGET_PC
FE10_PROTO void sysMessWinOpenConfirm(void *, int, const char *, unsigned char, void *, int);
#else
M2C_UNK sysMessWinOpenConfirm();
#endif
extern u8 lbl_80361260[0xa8];
extern u8 lbl_803CAB38[0x988];

#if TARGET_PC
void cardStatusSavingMessageOpen(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void cardStatusSavingMessageOpen(s32 arg0)
#endif
{
    s8 *temp_r31;

    temp_r31 = saveGameBlockAddress();
    if (saveHeaderIsValid(temp_r31) != 0) {
        saveStartWriteSuspend(M2C_FIELD(temp_r31, u8 *, 0x30), arg0);
    }
    ctrlInfoStripStartHideNow();
    if ((u8) M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11) == 2) {
        sysMessWinOpenConfirm(lbl_80361260, 0, 0, 0, arg0, 1);
        return;
    }
    sysMessWinOpenConfirm(lbl_80361260 + 0xF, 0, 0, 0, arg0, 1);
}
