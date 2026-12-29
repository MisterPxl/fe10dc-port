#include "game/names.h"
#include "game/rB_8002E1C4/battle.h"

struct Rec7 { u8 a, b, c, d, e; s8 f; u8 g; };
struct MapS {
    int w;
    int h;
    u8 pad8[5];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
    u8 padx[0x15190 - 0xd18e - 0x2000];
#if TARGET_PC
    FE10_P32(s16) dist;   /* 32-bit slot (Map::cur) */
#else
    s16* dist;
#endif
};
#if TARGET_PC
struct Roll {
    u8 x0[0x20];
    s16 x20[0x20];
    s16 x60[0x20];
    u8 xa0, xa1, xa2, xa3, xa4;
    s8 xa5;
    u8 xa6;
    u8 padA7[0xc8 - 0xa7];
    FE10_P32(void) xc8;
    FE10_P32(void) xcc;
};
#else
struct Roll {
    u8 x0[0x20];
    s16 x20[0x20];
    s16 x60[0x20];
    u8 xa0, xa1, xa2, xa3, xa4;
    s8 xa5;
    u8 xa6;
    u8 padA7[0xc8 - 0xa7];
    void* xc8;
    void* xcc;
};
#endif
struct Stack { u8 data[0x28]; };
extern MapS lbl_803EC898;
#define M ((MapS*)&lbl_803EC898)
extern Roll lbl_803C8DA0;
extern const char lbl_80361338[];
extern void* lbl_804CA698;
extern "C" {
int mapPlaneByteSize(MapS* m, int n);
void* heapAllocFileCacheMode(int n, const char* s, int k);
void gameHeapFree(void* p);
void mapPlaneCopyOut(MapS* m, int n, void* p);
void mapPlaneCopyIn(MapS* m, int n, void* p);
void scoreTablePtrSet(MapS* m, void* p);
void mapPlaneFill(MapS* m, int a, int b);
void mapPlaneSelect(MapS* m, int n);
Slot* battleUnitSecondSlotPtr(BU* p);
Slot* battleUnitUsableWeaponSlotOrDefault(BU* p);
ItemD* itemSlotAttrsPtr(Slot* it);
int itemMaxRangeWithSkill(void* d, BU* u);
int itemMinRangeBase(void* d, BU* u);
void mapRangeFillFrom(MapS* m, s8 x, s8 y, u8 a, u8 b);
int fn_8028DB44(int a);
int randPercentCheck(int n);
int skillTableHasName(void* list, void* key);
void skillTableRemoveByName(void* list, void* key);
void skillTableCompact(void* list);
f32 unitBiorhythmValue(BU* p);
Rec7 unitBiorhythmBonus(BU* p, f32 bio);
s16 unitEffectiveSkill(BU* p);
void eventPushValue(void* log, int code, int v);
void eventReplaceType(void* log, int code, int k, int v);
void battleCommandSequencer(Battle* b, int a, int k);
void battleStatsPrepare(Battle* b, BU* a, BU* d, int k);
void battleSequenceHookNop(BU* p);
void battleExchangeRun(Battle* b);
void battleScriptedPairFlagsSet(Battle* b);
void battleFacingFlagsCompute(Battle* b);
void battleSceneRecordFill(Battle* b);
void itemSlotClearReturnSelf(Stack* s);
void itemSlotDtor(Stack* s, int k);
void itemSlotInit(Stack* s, void* d);
void weaponSlotsSetAndCopy(BU* p, Stack* it);
#define BT ((Battle*)lbl_803C8E80)

static inline int rollP(int n) {
    if (BT->f15ec & 0x4000) {
        if (lbl_803C8DA0.xa3) return 1;
        return 0;
    }
    return randPercentCheck(n);
}
static inline void rollInit(void) {
    lbl_803C8DA0.xa1 = 0;
    lbl_803C8DA0.xa2 = 0;
    lbl_803C8DA0.xa3 = 0;
    lbl_803C8DA0.xa4 = 0;
    lbl_803C8DA0.xa0 = 0;
    for (int i = 0; i < 0x20; i++) {
        lbl_803C8DA0.x0[i] = 0;
        lbl_803C8DA0.x20[i] = 0;
        lbl_803C8DA0.x60[i] = 0x3039;
    }
    lbl_803C8DA0.xa5 = -1;
    lbl_803C8DA0.xa6 = 0;
    lbl_803C8DA0.xc8 = 0;
    lbl_803C8DA0.xcc = 0;
}

#if TARGET_PC
extern "C" void fe10_verify_bhook_enter(void* b, int a, int n);   /* FE10_BHOOK (rvl-extra/verify.cpp) */
extern "C" void fe10_verify_bhook_leave(void);
struct BHookScope { BHookScope(void* b, int a, int n) { fe10_verify_bhook_enter(b, a, n); } ~BHookScope() { fe10_verify_bhook_leave(); } };
#endif
void battleSequenceRunCommand(Battle* b, int a, int n) {
#if TARGET_PC
    BHookScope fe10_bh(b, a, n);
#endif
    Roll* r = &lbl_803C8DA0;
    b->f15ec |= 2;
    if (r->xa1) {
        Stack it;
        itemSlotClearReturnSelf(&it);
        if (r->xc8) {
            itemSlotInit(&it, r->xc8);
            weaponSlotsSetAndCopy(&b->a, &it);
        }
        if (lbl_803C8DA0.xcc) {
            itemSlotInit(&it, lbl_803C8DA0.xcc);
            weaponSlotsSetAndCopy(&b->b, &it);
        }
        b->f15ec |= 0x4000;
        lbl_803C8DA0.xa1 = 0;
        itemSlotDtor(&it, -1);
    }
    (*(u16*)((u8*)b->a.u.u3f0 + 0x382))++;
    (*(u16*)((u8*)b->b.u.u3f0 + 0x382))++;
    battleCommandSequencer(b, a, 0);
    b->f15e4 = 0;
    battleStatsPrepare(b, &b->a, &b->b, 0);
    f32 bioA = unitBiorhythmValue(&b->a);
    unitBiorhythmBonus(&b->a, bioA);
    f32 bioB = unitBiorhythmValue(&b->b);
    {
    Rec7 s = unitBiorhythmBonus(&b->b, bioB);
    s8 f = s.f;
    if (skillTableHasName(b->b.u.x12c, lbl_804CA698)) {
        if (battleUnitUsableWeaponSlotOrDefault(&b->b)->data) {
            if (rollP(f + unitEffectiveSkill(&b->b))) {
                eventReplaceType(b->log, 0x3e, 0x3f, 0);
            } else {
                eventReplaceType(b->log, 0x3e, 0x9b, 0);
                skillTableRemoveByName(b->b.u.x12c, lbl_804CA698);
                skillTableCompact(b->b.u.x12c);
            }
        }
    }
    }
    eventPushValue(b->log, 0x72, 0);
    battleSequenceHookNop(&b->a);
    battleSequenceHookNop(&b->b);
    {
    int c = n * 4 + 1;
    int i;
    for (i = 0; i < c; i++) battleExchangeRun(b);
    }
    battleScriptedPairFlagsSet(b);
    battleFacingFlagsCompute(b);
    battleSceneRecordFill(b);
    rollInit();
}
}
