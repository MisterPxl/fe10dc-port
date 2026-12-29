#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void
#if TARGET_PC
*
#endif
sceneryRootReleaseOrSpawn(void* a, void* p) {
    if (sceneryRootGet()) {
        if (p == 0) {
            sceneryRootFree(procBMapVisualizeKill());
        } else {
#if TARGET_PC
            return procChildSpawnByPriority(lbl_8037F7B0, p);
#else
            procChildSpawnByPriority(lbl_8037F7B0, p);
#endif
        }
    }
#if TARGET_PC
    return 0;
#endif
}
