#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
FE10_PROTO char * messageTextResolve(char *);
#else
s8 * gameDataSettingsPtr();
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_8037D2E0[0xa];
extern u8 lbl_803CAB38[0x988];
extern u8 lbl_804CA178[0x8];

void intrConfirmSlot08CaptionBuild(void) {
    if ((u8) M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11) == 2) {
        messageTextResolve(lbl_804CA178);
        return;
    }
    messageTextResolve(lbl_8037D2E0);
}
