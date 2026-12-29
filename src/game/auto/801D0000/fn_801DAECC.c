#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void tplGetTextureObject(void *, void *, unsigned int);
#else
M2C_UNK tplGetTextureObject();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CBDFC;
#else
extern s32 lbl_804CBDFC;
#endif

void uiTexObjectSelect(s32 arg0) {
#if TARGET_PC
    tplGetTextureObject(lbl_804CBDFC, fe10_i2p(arg0), 0);
#else
    tplGetTextureObject(lbl_804CBDFC, arg0, 0);
#endif
}
