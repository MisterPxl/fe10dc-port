#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s8 battleSideIndexOrNone(u8 *arg0) {
    u8 temp_r0;

    temp_r0 = *arg0;
    if ((s8) temp_r0 >= 0) {
        return (s8) temp_r0;
    }
    return -1;
}
