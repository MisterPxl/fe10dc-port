#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if TARGET_PC
typedef struct Obj58 {
    u8 pad0[0x30];
    FE10_P32(void) p30;
    u8 pad34[0x58 - 0x34];
    s8 x58;
    s8 y59;
} Obj58;
#else
typedef struct Obj58 {
    u8 pad0[0x30];
    void* p30;
    u8 pad34[0x58 - 0x34];
    s8 x58;
    s8 y59;
} Obj58;
#endif
extern "C" void moveBezierEndSetTile(Obj58* p) {
    unitSetTilePosition(p->p30, p->x58, p->y59);
    unitMapPositionRefresh(p->p30);
}
