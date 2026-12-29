#include "game/names.h"
#include "game/rC2_8005259C/base.h"
struct Sub { u8 pad[8]; u8 b8; };
#if TARGET_PC
struct MU { u8 pad[0xf4]; FE10_P32(Sub) f4; u8 p[0x102 - 0xf8]; s8 x; s8 y; u8 p2[8]; u32 f10c; };
#else
struct MU { u8 pad[0xf4]; Sub* f4; u8 p[0x102 - 0xf8]; s8 x; s8 y; u8 p2[8]; u32 f10c; };
#endif
#if TARGET_PC
struct Ctx { FE10_P32(MU) p0; u8 pad4[8]; u8 bc; u8 p[8]; s8 b15; u8 p16[0x12]; u8 b28; };
#else
struct Ctx { MU* p0; u8 pad4[8]; u8 bc; u8 p[8]; s8 b15; u8 p16[0x12]; u8 b28; };
#endif
extern "C" {
extern Ctx lbl_803CA870;
extern u8 lbl_803CAB38[];
void moveSessionRestorePosition(Ctx*);
void scriptMapStep(void);
#if TARGET_PC
FE10_PROTO void procMapSightChangedSpawn(p32arg);
#else
void procMapSightChangedSpawn(int);
#endif
void procScriptGotoState(void*, int);
void activeUnitMoveRangeShow(MU*);
void actionExecuteMain(Ctx*, void*);
void actionStateSet(Ctx*, int);
int moveSessionCantoAvailable(Ctx*);
void actionStateLockAndClearActed(Ctx*);
void mapCursorSetTile(void*, MU*);
void cursorPathBegin(int, int, int);
}

extern "C" void commandMenuClosedDispatch(void* p) {
    MU* u = lbl_803CA870.p0;
    if (u->f10c & 1) {
        switch (lbl_803CA870.bc) {
        case 0:
            moveSessionRestorePosition(&lbl_803CA870);
            scriptMapStep();
            procMapSightChangedSpawn(0);
            procScriptGotoState(p, 0);
            return;
        }
    } else {
        switch (lbl_803CA870.bc) {
        case 0x24:
            procScriptGotoState(p, 8);
            return;
        case 0:
            if (lbl_803CA870.b28 == 0) {
                moveSessionRestorePosition(&lbl_803CA870);
                scriptMapStep();
                procMapSightChangedSpawn(0);
                activeUnitMoveRangeShow(u);
                procScriptGotoState(p, 3);
                return;
            }
            break;
        case 7:
            lbl_803CA870.b28 |= 1;
            break;
        case 0x4e:
            lbl_803CA870.b28 |= 0x10;
            break;
        case 6:
        case 0x29:
            lbl_803CA870.b28 |= 2;
            break;
        case 0x1c:
        case 0x1d:
            lbl_803CA870.b28 |= 4;
            break;
        case 0x3d:
        case 0x3e:
        case 0x3f:
            lbl_803CA870.b28 |= 8;
            break;
        }
    }
    actionExecuteMain(&lbl_803CA870, p);
}
