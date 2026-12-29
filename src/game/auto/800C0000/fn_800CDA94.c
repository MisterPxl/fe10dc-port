#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentFileLoadLinkedFlags(void *, int, ...);
#else
M2C_UNK residentFileLoadLinkedFlags();
#endif
M2C_UNK conversationFlagsRegisterAll();
#if TARGET_PC
FE10_PROTO void saveStartLoadSystemFile(void *);
#else
M2C_UNK saveStartLoadSystemFile();
#endif
extern u8 lbl_80366184[0xb4];

#if TARGET_PC
void gameCtrlLoadConversationSysFile(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void gameCtrlLoadConversationSysFile(s32 arg0)
#endif
{
    residentFileLoadLinkedFlags(lbl_80366184 + 9, 0xA0, lbl_80366184);
    conversationFlagsRegisterAll();
    saveStartLoadSystemFile(arg0);
}
