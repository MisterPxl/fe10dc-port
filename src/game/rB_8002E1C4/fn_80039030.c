#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

extern const char lbl_80361390[0x200];
void nodeTableDestroyByName(const char* name);

/* load "E_NoticeFrame" */
int scriptDeleteNoticeFrame(void)
{
    nodeTableDestroyByName(lbl_80361390 + 0x1bc);
    return 0;
}
