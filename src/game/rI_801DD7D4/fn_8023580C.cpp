#include "game/names.h"
/* movieDispatchLoop (0xAC): THPPlayer's VideoDecoderForOnMemory thread (DolphinSDK THPVideoDecode.c).
 * Decodes frame after frame straight from the in-memory movie; at the last frame it either wraps to the
 * start (loop flag) or suspends itself. Never returns. */
#include "game/rI_801DD7D4/fn_thp.h"
extern "C" {
#if TARGET_PC
struct THPReadBuffer { FE10_P32(u8) ptr; s32 frameNumber; int isValid; };
#else
struct THPReadBuffer { u8* ptr; s32 frameNumber; int isValid; };
#endif
extern u8 lbl_8041F090[];            /* VideoDecodeThread */
void movieDecodeFrameAudio(THPReadBuffer*);    /* VideoDecode */
void movieDispatchLoop(void* ptr) {
    THPReadBuffer readBuffer;
    s32 tmp;
    s32 size;
    s32 readFrame;
    u32 frame;
    size = lbl_80420420.bc;          /* initReadSize */
    readBuffer.ptr = (u8*)ptr;
    readFrame = 0;
    while (1) {
        readBuffer.frameNumber = readFrame;
        movieDecodeFrameAudio(&readBuffer);
        frame = (readFrame + lbl_80420420.c0) % lbl_80420420.a50;
        if (frame == lbl_80420420.a50 - 1) {
            if (lbl_80420420.a6 & 1) {
                size = *(s32*)readBuffer.ptr;
#if TARGET_PC   /* movieData: 32-bit address */
                readBuffer.ptr = (u8*)fe10_p32((u32)lbl_80420420.b4);   /* movieData */
#else
                readBuffer.ptr = (u8*)lbl_80420420.b4;   /* movieData */
#endif
            } else {
                fn_80320548(lbl_8041F090);               /* OSSuspendThread */
            }
        } else {
            tmp = *(s32*)readBuffer.ptr;
            readBuffer.ptr += size;
            size = tmp;
        }
        readFrame++;
    }
}
}
