#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
int unitExpUntilLevelCap(void*);
f32 unitBonusExpCost(void*, int);
f32 gameDataBonusExpGet(void*);
extern u8 lbl_803CAB38[];
#if TARGET_PC
struct S4C2 { u8 p[0x40]; FE10_P32(void) a40; u8 p44[4]; int a48; };
#else
struct S4C2 { u8 p[0x40]; void* a40; u8 p44[4]; int a48; };
#endif
static inline f32 cost(void* u, int k) {
    f32 r;
    if (k == 0) {
        r = 0.0f;
    } else {
        f32 v = unitBonusExpCost(u, k);
        if (v < 1.0f) v = 1.0f;
        r = v;
    }
    return r;
}
bool eduExpPanelCostEnough(const S4C2* o) {
    int n = o->a48;
    bool r = unitExpUntilLevelCap(o->a40) - n > 0;
    if (r) {
        r = gameDataBonusExpGet(lbl_803CAB38) >= cost(o->a40, o->a48 + 1);
    }
    return r;
}
}
