#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if TARGET_PC
typedef struct ObjU30 {
    u8 pad0[0x30];
    FE10_P32(Unit) u30;
} ObjU30;
#else
typedef struct ObjU30 {
    u8 pad0[0x30];
    Unit* u30;
} ObjU30;
#endif
extern "C" void cursorMoveToOwnerUnit(ObjU30* p) {
    Unit* u = p->u30;
    mapCursorSetTilePos(&lbl_803CAB38, u->x102, u->y103);
}

#if TARGET_PC
typedef struct Obj30 {
    u8 pad0[0x30];
    FE10_P32(void) p30;
    u8 pad34[0x3a - 0x34];
    u8 b3a;
} Obj30;
#else
typedef struct Obj30 {
    u8 pad0[0x30];
    void* p30;
    u8 pad34[0x3a - 0x34];
    u8 b3a;
} Obj30;
#endif
extern "C" void sTONEStep3(Obj30* p) {
    unitExperienceAwardWithGrowth(&lbl_803C8E80, p->p30, p->b3a, p, 1);
}

extern "C" void sTONEStep4(void) {
    lbl_803C8E80.f15ec |= 1;
    battleResultsWriteBack(&lbl_803C8E80);
}

extern "C" void stoneProcSpawn(void* parent) {
    spriteCreateActive(lbl_8037DE64, parent);
}
