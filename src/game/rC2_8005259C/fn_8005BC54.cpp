#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void prepItemShopSpawnAfterSlide(void* proc) {
    char buf[32];
    Spr* s = uiTaskWindowFindById(proc, -0x1000, 0);
    if (s) {
        uiTaskWindowRemove(proc, s, 0);
    }
#if TARGET_PC
    fn_80290D04(buf, 0x20, lbl_80361F9C + 0x119, (const char*)(gameDataCurrentChapterRecord(&lbl_803CAB38)->name));
#else
    fn_80290D04(buf, 0x20, lbl_80361F9C + 0x119, gameDataCurrentChapterRecord(&lbl_803CAB38)->name);
#endif
    procBaseItemShopSpawn(proc, buf);
}
