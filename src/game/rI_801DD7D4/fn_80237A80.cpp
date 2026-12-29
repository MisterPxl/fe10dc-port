#include "game/names.h"
/* THP read thread: file statics at lbl_804209C0 (queues, messages, thread, stack). */
#include "game/rI_801DD7D4/fn_thp.h"
#pragma auto_inline off

extern "C" {
#if TARGET_PC   /* the Wii file statics of this unit (shared with the m2c files): views into the Wii objects */
extern u8 lbl_804209C0[];
extern u8 lbl_804209E0[];
extern u8 lbl_80420A00[];
extern u8 lbl_80420A98[];
#define sFree lbl_804209C0
#define sRead lbl_804209E0
#define sRead2 lbl_80420A00
#define mFree ((u32*)(lbl_80420A00 + 0x20))
#define mRead ((u32*)(lbl_80420A00 + 0x48))
#define mRead2 ((u32*)(lbl_80420A00 + 0x70))
#define sThread lbl_80420A98
#define sStack (lbl_80420A98 + 0x318)
#else
static u8 sFree[0x20];
static u8 sRead[0x20];
static u8 sRead2[0x20];
static u32 mFree[10];
static u32 mRead[10];
static u32 mRead2[10];
static u8 sThread[0x318];
static u8 sStack[0x1000];
#endif
void movieIoThreadMain(void*);
extern int lbl_804CBF70;
int fn_802F6C90(void*, void*, int, int, int);
#if TARGET_PC
FE10_PROTO void movieStartResultSend(p32arg);
#else
void movieStartResultSend(int);
#endif
#if TARGET_PC
struct RB { FE10_P32(int) ptr; int frame; };
#else
struct RB { int* ptr; int frame; };
#endif

/* CreateReadThread */
int movieIoThreadStart(int prio) {
    if (fn_8031FC48(sThread, movieIoThreadMain, 0, sStack + 0x1000, 0x1000, prio, 1) == 0) {
        return 0;
    }
    fn_8031D224(sFree, mFree, 10);
    fn_8031D224(sRead, mRead, 10);
    fn_8031D224(sRead2, mRead2, 10);
    lbl_804CBF70 = 1;
    return 1;
}
/* ReadThreadStart */
void movieIoThreadResume(void) {
    if (lbl_804CBF70 != 0) {
        fn_803202B0(sThread);
    }
}
}
