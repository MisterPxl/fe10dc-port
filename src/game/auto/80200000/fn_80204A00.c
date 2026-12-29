#include "game/names.h"
#include "game/auto/m2c_prelude.h"
void shopListWindowSetFocus(s8 *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x4C) = arg1;
}
