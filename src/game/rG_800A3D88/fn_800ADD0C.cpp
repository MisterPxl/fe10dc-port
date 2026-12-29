#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle controller state stubs: one-line wrappers over the real handlers.

extern "C" {

void battleSceneFightersIdlePoseStart(void*);
void battleSceneSequenceBegin(void*);
void battleSceneStateDispatch(void*);
void battleSceneStateAdvance(void*);
void battleSceneAttackAnimSelect(void*);
void battleSceneOpeningMotionStart(void*);
void battleSceneAppealMotionStart(void*);
void battleSceneRunMotionStart(void*);
void attackDamageSequenceUpdate(void*);
void battleSceneDeathAnimPlaying(void*);

void battleSeqIdlePoseThunk(void* p) { battleSceneFightersIdlePoseStart(p); }
void battleSeqSequenceBeginThunk(void* p) { battleSceneSequenceBegin(p); }
void battleSeqStateDispatchThunk(void* p) { battleSceneStateDispatch(p); }
void battleSeqStateAdvanceThunk(void* p) { battleSceneStateAdvance(p); }
void battleSeqAttackAnimSelectThunk(void* p) { battleSceneAttackAnimSelect(p); }
void battleSeqOpeningMotionThunk(void* p) { battleSceneOpeningMotionStart(p); }
void battleSeqSingleMotionThunk(void* p) { battleSceneAppealMotionStart(p); }
void battleSeqStandbyMotionThunk(void* p) { battleSceneRunMotionStart(p); }
void battleSeqDamageUpdateThunk(void* p) { attackDamageSequenceUpdate(p); }
void battleSeqDeathAnimPlayingThunk(void* p) { battleSceneDeathAnimPlaying(p); }

} // extern "C"
