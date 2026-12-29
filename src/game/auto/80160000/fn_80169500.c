#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void moveSessionCommit(void *, int);
#else
M2C_UNK moveSessionCommit();
#endif
extern u8 lbl_803CA870[0x130];

void aiMoveSessionCommitKeep(void) {
    moveSessionCommit(lbl_803CA870, 1);
}
