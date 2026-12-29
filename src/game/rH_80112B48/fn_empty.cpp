#include "game/names.h"
/* Empty functions across the region; no callers tell us their signatures.
 * Each probably belongs to a neighbouring translation unit. */
#include "game/rH_80112B48/types.h"

extern "C" {

extern f32 unitBiorhythmWaveNow(void*);
extern void eventCameraRestoreGameCamera(void*);

void fn_80118008(void) {
}

void unitHookNop(void) {
}

f32 unitBiorhythmValue(void* u) {
    return unitBiorhythmWaveNow(u);
}

void unitPostBiorhythmNop(void) {
}

void unitsLoadPostNop(void) {
}

void fn_8012E888(void) {
}

void procEventCameraDtor(void* p) {
    eventCameraRestoreGameCamera(p);
}

void eventCameraProcUpdateNop(void) {
}

}
