#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void roundStatusCountdownStart(void* p) {
    statusRecoveryTargetsCollect(p, 1);
}

extern "C" void roundStatusCheckNoTick(void* p) {
    statusRecoveryTargetsCollect(p, 0);
}

#if TARGET_PC
typedef struct Proc30 {
    u8 pad0[0x30];
    FE10_P32(Unit2) u30;
    s16 h34;
    s16 h36;
    s16 h38;
    u8 b3a;
} Proc30;
#else
typedef struct Proc30 {
    u8 pad0[0x30];
    Unit2* u30;
    s16 h34;
    s16 h36;
    s16 h38;
    u8 b3a;
} Proc30;
#endif
extern "C" void sTONEStep(Proc30* p) {
    stoneTargetsScan(lbl_803CA870.pos13.x, lbl_803CA870.pos13.y);
    p->u30 = lbl_803C8E80.p3f0;
    p->h34 = lbl_803C8E80.h448;
    p->h36 = lbl_803C8E80.h44e;
    p->h38 = lbl_803C8E80.h454;
    p->b3a = 0;
    p->u30->h382++;
    stoneSceneProcSpawn(p);
}
