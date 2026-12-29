#include "game/names.h"
/* THP audio decode thread: file statics at lbl_8041F090. */
#include "game/rI_801DD7D4/fn_thp.h"
#pragma auto_inline off

extern "C" {
#if TARGET_PC   /* the Wii file statics of this unit (shared with the m2c files): views into the Wii objects */
extern u8 lbl_8041F090[];
#define sThread lbl_8041F090
#define sStack (lbl_8041F090 + 0x318)
#define sQ1 lbl_804203A8
#define sQ2 lbl_804203C8
#define mQ1 ((u32*)(lbl_804203C8 + 0x20))
#define mQ2 ((u32*)(lbl_804203C8 + 0x38))
#else
static u8 sThread[0x318];
static u8 sStack[0x1000];
static u8 sQ1[0x20];
static u8 sQ2[0x20];
static u32 mQ1[6];
static u32 mQ2[6];
#endif
void movieAudioDecodeThreadLoop(void*);
void movieDispatchLoop(void*);
extern int lbl_804CBF48;
#if TARGET_PC
struct RB { FE10_P32(int) ptr; int frame; };
#else
struct RB { int* ptr; int frame; };
#endif
void movieDecodeFrameAudio(RB*);
extern u8 lbl_804203A8[];
extern u8 lbl_804203C8[];
int fn_8032D644(void*, void*, int);
#if TARGET_PC
struct AB { FE10_P32(void) a0; FE10_P32(void) a4; int a8; };
#else
struct AB { void* a0; void* a4; int a8; };
#endif
int movieAudioDecodeThreadStart(int prio, void* mem) {
    if (mem != NULL) {
        if (fn_8031FC48(sThread, movieDispatchLoop, mem, sStack + 0x1000, 0x1000, prio, 1) == 0) {
            return 0;
        }
    } else {
        if (fn_8031FC48(sThread, movieAudioDecodeThreadLoop, 0, sStack + 0x1000, 0x1000, prio, 1) == 0) {
            return 0;
        }
    }
    fn_8031D224(sQ1, mQ1, 6);
    fn_8031D224(sQ2, mQ2, 6);
    lbl_804CBF48 = 1;
    return 1;
}
}
