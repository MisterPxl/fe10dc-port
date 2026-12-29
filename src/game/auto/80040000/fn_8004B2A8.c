#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void centeredCaptionStackDraw(int, int, char *, char *, char *);
FE10_PROTO void dialogCaptionFrameDraw(void *, void *);
#else
M2C_UNK centeredCaptionStackDraw();
M2C_UNK dialogCaptionFrameDraw(s32, s32);
#endif
extern u8 lbl_804CA0D0[0x7];
extern u8 lbl_804CA0D8[0x7];
extern u8 lbl_804CA0E0[0x7];

void dropSkillMenuSlot10CaptionDraw(s32 arg0, s32 arg1) {
#if TARGET_PC
    dialogCaptionFrameDraw(fe10_i2p(arg0), fe10_i2p(arg1));
#else
    dialogCaptionFrameDraw(arg0, arg1);
#endif
    centeredCaptionStackDraw(0x138, 0xA0, lbl_804CA0E0, lbl_804CA0D8, lbl_804CA0D0);
}
