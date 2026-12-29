#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void hudPresetPlain(GameData* g) {
#if TARGET_PC
    sceneryEntriesApplyOnLoad(sceneryRootGet());
#else
    sceneryRootGet();
    sceneryEntriesApplyOnLoad();
#endif
    cameraSnapFocusAndEye();
}
