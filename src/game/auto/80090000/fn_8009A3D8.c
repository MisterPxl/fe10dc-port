#include "game/names.h"
#include "game/auto/m2c_prelude.h"
extern f32 lbl_804CD1FC;

s32 scriptFRAME2MSEC(s32 arg0) {
    return (s32) ((f32) arg0 * lbl_804CD1FC);
}
