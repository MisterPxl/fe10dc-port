#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void prepConversationSpawnAfterSlideAlt(void* proc) {
    Spr* s = uiTaskWindowFindById(proc, -0x1000, 0);
    if (s) {
        uiTaskWindowRemove(proc, s, 0);
    }
    procBaseConversationSpawn(proc);
}
