#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" int menuPaneSlot64Return51(void) {
    return 0x51;
}

extern "C" int menuPaneBCenterXFromWidth(Obj4* o) {
    return (0x260 - o->v50()) >> 1;
}

extern "C" int menuPaneSlot50ReturnB0(void) {
    return 0xb0;
}

extern "C" int menuPaneSlot4CReturnZero(void) {
    return 0x0;
}

#if TARGET_PC   /* the Wii slot tail-calls v90 with the caller's other arguments still in r4/r5
                   (menuNodeDrawRows: def->v10(proc) -> menuNodeSlot90DrawSetup(def, proc)): pass them on */
extern "C" void menuPaneSlot30CallSlot90Sub4(Obj4* o, void* a, void* b) {
    fe10_vcall<void>(o, 4, 0x90, a, b);
}
#else
extern "C" void menuPaneSlot30CallSlot90Sub4(Obj4* o) {
    o->v90();
}
#endif

#if TARGET_PC   /* the Wii slot tail-calls v90 with the caller's other arguments still in r4/r5
                   (menuNodeDrawRows: def->v10(proc) -> menuNodeSlot90DrawSetup(def, proc)): pass them on */
extern "C" void menuPaneSlot10CallSlot90Sub4(Obj4* o, void* a, void* b) {
    fe10_vcall<void>(o, 4, 0x90, a, b);
}
#else
extern "C" void menuPaneSlot10CallSlot90Sub4(Obj4* o) {
    o->v90();
}
#endif

typedef struct PosBox {
    u8 pad0[0x32];
    s16 y32;
    u8 pad34[2];
    s16 h36;
} PosBox;
extern "C" void menuPlaceCenteredVertically(void* a, PosBox* p) {
    p->y32 = (0x1c0 - p->h36) >> 1;
}

extern "C" int menuPaneSlot5CReturn21(void) {
    return 0x21;
}

extern "C" void menuPaneBSlot18Nop(void) {
}

extern "C" void menuPaneSlot14Nop(void) {
}
