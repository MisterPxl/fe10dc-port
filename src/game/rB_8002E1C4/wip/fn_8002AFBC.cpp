#include "game/names.h"
#include "game/rules.h"
/* NEAR MISS: battleBowRangeModCompute 6 of 188 words: the index wants `extsb y; slwi r3; extsb x into r0; add r0,r0,r3`; every spelling gives `extsb x; slwi; add r0,r3,r0`. battleSequenceRunCommand in this file is matched in fn_8002B2AC.cpp. */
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
    FE10_P32(s16) dist;   /* 0x15190: 32-bit slot */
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

static inline u8 rmax(Slot* w, BU* a) {
    if (w->data) return itemMaxRangeWithSkill(w->data, a);
    return 0;
}
static inline u8 rmin(Slot* w, BU* a) {
    if (w->data) return itemMinRangeBase(w->data, a);
    return 0;
}
static inline int idx(s8 x, s8 y) { return x + y * 64; }
static inline int idy(s8 x, s8 y) { return y * 64 + x; }
static inline int idz(int x, int y) { return x + y * 64; }
static inline int row(s8 y) { return y * 64; }
static inline int cell(s8 x, int r) { return x + r; }
static inline u8 wkind(Slot* w) {
    if (w->data) return ((ItemD*)w->data)->x12;
    return 0x13;
}
static inline void dist(BU* a, BU* d, void* buf1) {
    Slot* w = battleUnitSecondSlotPtr(a);
    if (w->data && wkind(w) == 3 && !(itemSlotAttrsPtr(w)->flags & 0x4000)) {
        scoreTablePtrSet(M, buf1);
        mapPlaneFill(M, 9, 0);
        {
        u8 mx = rmax(w, a);
        mapRangeFillFrom(M, a->u.x102, a->u.y103, rmin(w, a), mx);
        }
        {
        int i = d->u.x102 + d->u.y103 * 64;
        if (lbl_803EC898.xd18e[i]) {
#if TARGET_PC
            a->x478 += fe10_rule_bow_penalty(fn_8028DB44(lbl_803EC898.dist[i] - 2) * -0x1e);
#else
            a->x478 += fn_8028DB44(lbl_803EC898.dist[i] - 2) * -0x1e;
#endif
        }
        }
    }
}

#pragma use_lmw_stmw on
void battleBowRangeModCompute(Battle* b, BU* a, BU* d) {
    void* buf1;
    void* buf2;
    d->x478 = 0;
    a->x478 = 0;
    buf1 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 7), lbl_80361338, 0);
    buf2 = heapAllocFileCacheMode(-mapPlaneByteSize(M, 9), lbl_80361338, 0);
    mapPlaneCopyOut(M, 9, buf2);
    dist(a, d, buf1);
    dist(d, a, buf1);
    mapPlaneSelect(M, 7);
    mapPlaneCopyIn(M, 9, buf2);
    gameHeapFree(buf2);
    gameHeapFree(buf1);
}
#pragma use_lmw_stmw reset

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

void battleSequenceRunCommand(Battle* b, int a, int n) {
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
