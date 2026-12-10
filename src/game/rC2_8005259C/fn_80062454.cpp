#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_80062454(GameData* g) {
#if TARGET_PC
    fn_80138FF8(fn_8013B9A8());
#else
    fn_8013B9A8();
    fn_80138FF8();
#endif
    fn_8012FF30();
}
