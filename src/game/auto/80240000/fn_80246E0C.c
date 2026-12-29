#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK saveJobVerifyBanner();
extern s32 lbl_804CBFCC;

s32 saveJobVerifyBannerEntry(void) {
    saveJobVerifyBanner();
    switch ((s32) lbl_804CBFCC) {                   /* irregular */
    case 0:
        return 0;
    case -12:
    case -256:
        return 0;
    default:
        return 0;
    }
}
