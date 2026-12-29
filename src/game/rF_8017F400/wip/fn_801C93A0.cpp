#include "game/names.h"
/* near miss: itemUseRescue, 25 lines: saved registers rotated (the parameter wants r31 above the hoisted global addresses, o wants r27). Spellings of every global access, named pointers and a wrapper changed nothing. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
typedef struct Act { FE10_P32(u8) unit; FE10_P32(void) x4; u8 pad[6]; s8 xE; } Act;
#else
typedef struct Act { u8* unit; void* x4; u8 pad[6]; s8 xE; } Act;
#endif
extern Act lbl_803CA870;
extern u8 lbl_803EC898[];
extern u8 lbl_803C8E80[];
extern void unitFindWarpDestination(void*, s8*, s8*);
extern void unitSetTilePosition(void*, int, int);
extern void mapUnitsAndFogRefresh(void*);
extern void battleInitDuelFromTemplates(void*, u8*, void*);
extern void weaponSlotSetAndDispatch(void*, int);
extern void battleStaffExpAward(void*);
extern void warpEffectProcSpawnAlt(int, int, void*);
#pragma use_lmw_stmw on
int itemUseRescue(void* p0) {
/*P*/
    void* p;
    Act* a;
    void* o;
/*E*/
    s8 x;
    s8 y;
    p = p0;
    a = &lbl_803CA870;
    o = a->x4;
    x = lbl_803CA870.unit[0x102];
    y = lbl_803CA870.unit[0x103];
    lbl_803EC898[x + y * 0x40 + 0xD] = 0xFF;
    unitFindWarpDestination(o, &x, &y);
    unitSetTilePosition(o, x, (s8)*(u8*)&y);
    mapUnitsAndFogRefresh(lbl_803EC898);
    battleInitDuelFromTemplates(lbl_803C8E80, lbl_803CA870.unit, a->x4);
    weaponSlotSetAndDispatch(lbl_803C8E80, (s8)*(u8*)&a->xE);
    battleStaffExpAward(lbl_803C8E80);
    warpEffectProcSpawnAlt(x, y, p);
    return 1;
}
#pragma use_lmw_stmw off
}
