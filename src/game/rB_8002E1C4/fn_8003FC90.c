#include "game/names.h"
#include "game/rB_8002E1C4/statefn.h"

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct HealStateObj {
    u32 x0;
    FE10_P32(void) desc;
    int x8;
    FE10_P32(Effect) xc;
    FE10_P32(Effect) x10;
    u8 pad[4];
} HealStateObj;
#else
typedef struct HealStateObj {
    u32 x0;
    void* desc;
    int x8;
    Effect* xc;
    Effect* x10;
    u8 pad[4];
} HealStateObj;
#endif

typedef struct HpUnit { u8 pad[0x114]; s8 hp; } HpUnit;

void healingHandTargetsScan(MapUnit* u);
extern s8 lbl_804CB2C0;
extern HealStateObj lbl_803CA858;
extern u8 lbl_803797E0[];

void actionEnterHealingHandTargets(void* a)
{
    void* p;
    healingHandTargetsScan(lbl_803CA870.unit);
    if (!lbl_804CB2C0) INIT_CG(lbl_804CB2C0, lbl_803CA858, lbl_803797E0);
    lbl_803CA858.x8 = ((HpUnit*)lbl_803CA870.unit)->hp - 1;
    p = cursorProcSpawn(&lbl_803CA858, a);
    lbl_803CA858.xc = effectNodeCreateByNameOnScreen(lbl_803615A8, p);
    lbl_803CA858.xc->x30->flags |= 4;
    effectSetUniformSize(lbl_803CA858.xc, 0.03f);
    lbl_803CA858.xc->x30->x8 = 0x14;
    lbl_803CA858.x10 = effectNodeCreateByNameOnScreen(lbl_803615A8, p);
    lbl_803CA858.x10->x30->flags |= 4;
    effectSetUniformSize(lbl_803CA858.x10, 0.03f);
    lbl_803CA858.x10->x30->x8 = 0x14;
}

void evilEyeTargetsScan(MapUnit* u);

STATE_FN(actionEnterEvilEyeTargets, INIT_GC, lbl_804CB2C1, lbl_804CB2C8, lbl_803797AC, evilEyeTargetsScan(lbl_803CA870.unit))
