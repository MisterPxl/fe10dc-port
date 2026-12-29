#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 soundRequestsAllDone();

s32 nodeOpWaitSoundRequests(s8 *arg0) {
    if (soundRequestsAllDone() == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}
