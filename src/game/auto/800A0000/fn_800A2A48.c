#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * nodeTableFindByName(char *, ...);
FE10_PROTO void talkOpenById(char *, void *);
FE10_PROTO void talkTextSetById(void *);
#else
s32 nodeTableFindByName();
M2C_UNK talkOpenById();
M2C_UNK talkTextSetById();
#endif
extern u8 lbl_80364C1C[0x424];

s32 scriptTt(s32 arg0) {
    if (nodeTableFindByName(lbl_80364C1C + 0x14, lbl_80364C1C) != 0) {
#if TARGET_PC
        talkTextSetById(fe10_i2p(arg0));
#else
        talkTextSetById(arg0);
#endif
        return 1;
    }
#if TARGET_PC
    talkOpenById(fe10_i2p(arg0), 0);
#else
    talkOpenById(arg0, 0);
#endif
    return 1;
}
