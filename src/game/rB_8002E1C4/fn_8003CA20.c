#include "game/names.h"
#include "game/rB_8002E1C4/statefn_bss.h"

/* Map-action range setup: highlight the range, then push a menu/state
 * object (a lazily initialised static {x0, desc}) with cursorProcSpawn. */

/* Types, STATE_FN and the state objects of actionEnterHealStaff/fn_8003CE54 come from
 * statefn.h / statefn_bss.h (see there). */
void smiteShoveTargetsScan(MapUnit* u, int n);
void rescueTargetsScan(MapUnit* u);
void takeTargetsScan(MapUnit* u);
void giveTargetsScan(MapUnit* u);
void dropOffTilesScan(MapUnit* u);
void catchTargetsScan(MapUnit* u);
void adjacentScanTradePartners(MapUnit* u, s8 n);

STATE_FN(actionEnterShoveTargets, INIT_CG, lbl_804CB198, lbl_804CB1A0, lbl_80379DA0, smiteShoveTargetsScan(lbl_803CA870.unit, 1))
STATE_FN(actionEnterSmiteTargets, INIT_CG, lbl_804CB1A8, lbl_804CB1B0, lbl_80379DA0, smiteShoveTargetsScan(lbl_803CA870.unit, 2))
STATE_FN(actionEnterRescueTargets, INIT_CG, lbl_804CB1B8, lbl_804CB1C0, lbl_80379D6C, rescueTargetsScan(lbl_803CA870.unit))
STATE_FN(actionEnterTakeTargets, INIT_CG, lbl_804CB1C8, lbl_804CB1D0, lbl_80379D38, takeTargetsScan(lbl_803CA870.unit))
STATE_FN(actionEnterGiveTargets, INIT_CG, lbl_804CB1D8, lbl_804CB1E0, lbl_80379D04, giveTargetsScan(lbl_803CA870.unit))
STATE_FN(actionEnterDropTargets, INIT_CG, lbl_804CB1E8, lbl_804CB1F0, lbl_80379CD0, dropOffTilesScan(lbl_803CA870.unit))
STATE_FN(actionEnterCatchTargets, INIT_CG, lbl_804CB1F8, lbl_804CB200, lbl_80379C9C, catchTargetsScan(lbl_803CA870.unit))
STATE_FN(actionEnterTradeTargets, INIT_CG, lbl_804CB208, lbl_804CB210, lbl_80379C68, adjacentScanTradePartners(lbl_803CA870.unit, lbl_803CA870.xe))

#if TARGET_PC   /* see CTOR in statefn.h */
static inline void bigCtor(BigStateObj* o, void* d) { o->desc = d; }
#else
static inline void bigCtor(BigStateObj* o, void* d) { o->desc = lbl_StateBaseVt; o->desc = d; }
#endif

int itemHealAmount(void* p);
s16 unitEffectiveMagic(MapUnit* u);

#if TARGET_PC   /* the item slot's data pointer is a 32-bit word */
#define FE10_SLOTDATA(p) fe10_p32(*(u32*)(p))
#else
#define FE10_SLOTDATA(p) *p
#endif
#define BIG_FN_CA(name, guard, obj, dsc, call) \
    extern s8 guard; \
    extern u8 dsc[]; \
    void name(void* a) \
    { \
        call(lbl_803CA870.unit, FE10_SLOTDATA(selectedItemSlotAddress(&lbl_803CA870))); \
        if (!guard) { \
            bigCtor(&obj, dsc); \
            guard = 1; \
        } \
        obj.x8 = itemHealAmount(FE10_SLOTDATA(selectedItemSlotAddress(&lbl_803CA870))); \
        obj.x8 += unitEffectiveMagic(lbl_803CA870.unit); \
        obj.xc = effectNodeCreateByNameOnScreen(lbl_803615A8, cursorProcSpawn(&obj, a)); \
        obj.xc->x30->flags |= 4; \
        effectSetUniformSize(obj.xc, 0.03f); \
        obj.xc->x30->x8 = 0x14; \
    }

void reachScanForWounded(MapUnit* u, void* t);
void staffRangeTargetsScan(MapUnit* u, void* t);

BIG_FN_CA(actionEnterHealStaff, lbl_804CB218, sState_8003CD54, lbl_80379C34, reachScanForWounded)
BIG_FN_CA(actionEnterMatronaTargets, lbl_804CB219, sState_8003CE54, lbl_80379C00, staffRangeTargetsScan)
