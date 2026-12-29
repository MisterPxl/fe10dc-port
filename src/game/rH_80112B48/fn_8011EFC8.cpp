#include "game/names.h"
/* Sort comparator: true when b ranks below a by unitEffectiveSpeed. */
#include "game/rH_80112B48/types.h"
extern "C" {
extern s16 unitEffectiveSpeed(void*);
BOOL unitIsFasterThan(void* a, void* b) {
    int y = unitEffectiveSpeed(b);
    int x = unitEffectiveSpeed(a);
    return y < x;
}
}
