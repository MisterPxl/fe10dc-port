#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK fn_8031D284();
extern u8 lbl_80420A00[0x98];

void movieReadBufferToPictureDecoder(s32 arg0) {
#if TARGET_PC   /* the message is a buffer pointer: send it as a window pointer */
    fn_8031D284(lbl_80420A00, fe10_p32((u32)arg0), 1);
#else
    fn_8031D284(lbl_80420A00, arg0, 1);
#endif
}
