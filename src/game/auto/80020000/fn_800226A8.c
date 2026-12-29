#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK inputIdleTimerUpdate();
M2C_UNK fn_80330018();

void inputIdleThreadEntry(void) {
loop_1:
    inputIdleTimerUpdate();
    fn_80330018();
    goto loop_1;
}
