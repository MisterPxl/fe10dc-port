#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO void talkOpenById(char *, void *);
#else
s8 * gameDataSettingsPtr();
M2C_UNK nodeUnblock();
M2C_UNK talkOpenById();
#endif
s8 * saveGameBlockAddress();
extern u8 lbl_8038C120[0xf];
extern u8 lbl_803CAB38[0x988];

void basesFirstVisitMessage(s8 *arg0) {
    s8 *temp_r29;
    s8 *temp_r30;

#if TARGET_PC
    temp_r29 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x4C)));
#else
    temp_r29 = M2C_FIELD(arg0, s8 **, 0x4C);
#endif
    if ((s32) M2C_FIELD(temp_r29, u8 *, 0xA5) == 0) {
        temp_r30 = saveGameBlockAddress();
        if ((((u8) M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11) == 3) || ((s32) M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11) == 0)) && !(M2C_FIELD(temp_r30, s32 *, 0x40) & 2)) {
            talkOpenById(lbl_8038C120, temp_r29);
        }
        M2C_FIELD(temp_r30, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x40) | 2);
        nodeUnblock(arg0);
    }
}
