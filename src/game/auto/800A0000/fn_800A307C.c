#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void talkOpenById(char *, void *, ...);
#else
M2C_UNK talkOpenById();
#endif
extern u8 lbl_80364C1C[0x424];
extern s32 lbl_804CB700;

#if TARGET_PC
void tutorialProcOpenIntroTalk(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void tutorialProcOpenIntroTalk(s32 arg0)
#endif
{
    lbl_804CB700 |= 0x800;
    talkOpenById(lbl_80364C1C + 0xE5, arg0, lbl_80364C1C);
}
