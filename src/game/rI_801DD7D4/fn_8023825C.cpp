#include "game/names.h"
/* Message-queue worker pool: file statics at lbl_80423120. */
#include "game/rI_801DD7D4/fn_thp.h"
#pragma auto_inline off

extern "C" {
#if TARGET_PC
/* the Wii statics lbl_80423120 / +0x20, also named by the m2c worker fileCopyThreadLoop */
#define sQ1 lbl_80423120
#define sQ2 lbl_80423140
extern u8 sQ1[0x20];
extern u8 sQ2[0x20];
#else
static u8 sQ1[0x20];
static u8 sQ2[0x20];
#endif
static u8 sThread[0x318];
static u8 sStack[0x2000];
extern u32 lbl_804CBF84;
extern void* lbl_804CBF80;
extern void* lbl_804CBF88;
extern void* lbl_804CBF8C;
struct Cmd { int a, b, c, d, e, f; };
void fileCopyThreadLoop(void*);

void fileCopyThreadInit(u32 n) {
    u32 i;
    lbl_804CBF84 = n;
    lbl_804CBF80 = heapAllocAligned(n * 0x18, 0x40);
    lbl_804CBF88 = heapAllocAligned(n * 4, 0x40);
    lbl_804CBF8C = heapAllocAligned(n * 4, 0x40);
    fn_8031D224(sQ1, lbl_804CBF88, n);
    fn_8031D224(sQ2, lbl_804CBF8C, n);
    for (i = 0; i < n; i++) {
        fn_8031D284(sQ2, (Cmd*)lbl_804CBF80 + i, 1);
    }
    fn_8031FC48(sThread, fileCopyThreadLoop, 0, sStack + 0x2000, 0x2000, 0x10, 1);
    fn_803202B0(sThread);
}
#pragma push
#pragma use_lmw_stmw on
int fileWorkerRequestSend(int a, int b, int c, int d, int e, int f) {
    Cmd* m;
    fn_8031D34C(sQ2, &m, 1);
    m->a = a;
    m->b = b;
    m->c = c;
    m->d = d;
    m->e = e;
    m->f = f;
    fn_8031D284(sQ1, m, 1);
    return 1;
}
#pragma pop
}
