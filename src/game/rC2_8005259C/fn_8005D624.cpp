#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void procLockIncCallback(void* p) {
    procLockInc(p);
}

extern "C" void prepXinfoSpawnWithLock(void* a) {
    procXinfoSpawn(lbl_803CA870.unit, a, 0, procLockIncCallback, a);
}

typedef struct Proc50 {
    u8 pad0[0x50];
    u8 b50;
} Proc50;
extern "C" void prepXinfoEndUnlock(Proc50* p) {
    procLockDec(p);
    procScriptGotoState(p, p->b50);
}
