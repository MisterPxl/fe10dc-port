#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void movieDecodeFrameAudio(void *);
#else
M2C_UNK movieDecodeFrameAudio(s32);
#endif
s32 moviePopFilledReadBuffer();
#if TARGET_PC
FE10_PROTO void movieReadBufferToPictureDecoder(int);
#else
M2C_UNK movieReadBufferToPictureDecoder();
#endif

void movieAudioDecodeThreadLoop(void) {
    s32 temp_r31;

loop_1:
    temp_r31 = moviePopFilledReadBuffer();
#if TARGET_PC   /* the read buffer comes back as its 32-bit address */
    movieDecodeFrameAudio(fe10_p32((u32)temp_r31));
#else
    movieDecodeFrameAudio(temp_r31);
#endif
    movieReadBufferToPictureDecoder(temp_r31);
    goto loop_1;
}
