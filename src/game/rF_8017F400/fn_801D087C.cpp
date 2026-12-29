#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
extern int OSDisableInterrupts(void);
extern int OSRestoreInterrupts(int);
extern u8 lbl_80380F00[];
extern u8* lbl_804CA900;
extern void* drawStateMatrixGet(void*);
extern void fn_80312344(void*, void*);
extern void drawStateMatrixSetDepth(void*, f32);
struct Lock {
    void* vt;
    int lvl;
    Lock() { vt = lbl_80380F00; lvl = OSDisableInterrupts(); }
    ~Lock() { vt = lbl_80380F00; OSRestoreInterrupts(lvl); }
};
void matrixStackPush(void) {
    Lock l;
    u8* p = lbl_804CA900 - 0x34;
    lbl_804CA900 = p;
    fn_80312344(drawStateMatrixGet(p + 0x30), p);
}
void matrixStackPop(void) {
    Lock l;
    u8* p = lbl_804CA900;
    lbl_804CA900 = p + 0x34;
    drawStateMatrixSetDepth(p, *(f32*)(p + 0x30));
}
}
