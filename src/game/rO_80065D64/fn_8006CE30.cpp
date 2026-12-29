#include "game/names.h"
/* battleClassChangeRecordSetup: exact (round m7), from wip/r16_fn_8006CE30.cpp. Only the declaration order changed:
 * log, g, i first, then the stat differences as d8, d7, d9, d6..d1, d10. Register rank here is not
 * "first declared gets r31": the six longest-lived differences (d1..d6) are coloured first in reverse
 * declaration order, then b and the call temporary, then the short-lived d8, d7, d9 in declaration order. */
/* Battle: experience, 8006C2D0..8006DE18. */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

#if TARGET_PC
struct BU {
    Unit u;              FE10_P32(Unit) real;          /* 3F0 */
    u8 pad3F4[0x47F - 0x3F4];
    u8 gain;             /* 47F */
    u8 pad480[0x484 - 0x480];
    u8 b484;             /* 484 */
    u8 pad485[0x492 - 0x485];
    u8 b492;             /* 492 */
    u8 b493[0x4A0 - 0x493]; /* 493 */
};
#else
struct BU {
    Unit u;              /* 0 */
    Unit* real;          /* 3F0 */
    u8 pad3F4[0x47F - 0x3F4];
    u8 gain;             /* 47F */
    u8 pad480[0x484 - 0x480];
    u8 b484;             /* 484 */
    u8 pad485[0x492 - 0x485];
    u8 b492;             /* 492 */
    u8 b493[0x4A0 - 0x493]; /* 493 */
};
#endif

struct Battle {
    BU a;                /* 0 */
    BU b;                /* 4A0 */
    u8 pad940[0xDE0 - 0x940];
    u8 log[0x15EC - 0xDE0]; /* DE0 */
    u32 flags;           /* 15EC */
};


extern "C" {
extern void eventPushValue(void*, int, int);
struct BattleLog {
    u8 x[0x20];    /* 0 */
    s16 a[0x20];   /* 20 */
    s16 b[0x20];   /* 60 */
    u8 a0;
    u8 a1;
    u8 a2;
    u8 a3;
    u8 a4;
    s8 a5;
    u8 a6;
    u8 padA7[0xC8 - 0xA7];
    u32 c8;
    u32 cc;
};
extern BattleLog lbl_803C8DA0;
extern Battle lbl_803C8E80;
extern void battleInitDuelFromTemplates(Battle*, void*, void*);
extern void unitApplyClassChange(BU*);
extern void weaponSlotSetByRange(BU*, int, int);
extern int unitLaguzMaxHp(BU*);
extern int unitLaguzStrength(BU*);
extern int unitLaguzMagic(BU*);
extern int unitLaguzSkill(BU*);
extern int unitLaguzSpeed(BU*);
extern int unitLaguzLuck(BU*);
extern int unitLaguzDefense(BU*);
extern int unitLaguzResistance(BU*);
extern int unitEffectiveMovement(BU*);
extern int unitWeightBase(BU*);
extern void battleSceneRecordFill(Battle*);

#pragma push
#pragma use_lmw_stmw on
void battleClassChangeRecordSetup(Battle* b, void* x) {
    u8* log;
    BattleLog* g;
    int i;
    s8 d8;
    s8 d7;
    s8 d9;
    s8 d6;
    s8 d5;
    s8 d4;
    s8 d3;
    s8 d2;
    s8 d1;
    s8 d10;
    battleInitDuelFromTemplates(b, x, x);
    if (lbl_803C8DA0.a1) {
        b->flags |= 0x4000;
        lbl_803C8DA0.a1 = 0;
    }
    unitApplyClassChange(&b->b);
    b->flags |= 0x2000;
    weaponSlotSetByRange(&b->a, 0, -1);
    weaponSlotSetByRange(&b->b, 0, -1);
    d1 = unitLaguzMaxHp(&b->b) - unitLaguzMaxHp(&b->a);
    d2 = unitLaguzStrength(&b->b) - unitLaguzStrength(&b->a);
    d3 = unitLaguzMagic(&b->b) - unitLaguzMagic(&b->a);
    d4 = unitLaguzSkill(&b->b) - unitLaguzSkill(&b->a);
    d5 = unitLaguzSpeed(&b->b) - unitLaguzSpeed(&b->a);
    d6 = unitLaguzLuck(&b->b) - unitLaguzLuck(&b->a);
    d7 = unitLaguzDefense(&b->b) - unitLaguzDefense(&b->a);
    d8 = unitLaguzResistance(&b->b) - unitLaguzResistance(&b->a);
    d9 = unitEffectiveMovement(&b->b) - unitEffectiveMovement(&b->a);
    d10 = unitWeightBase(&b->b) - unitWeightBase(&b->a);
    log = b->log;
    eventPushValue(log, 0x32, d1);
    eventPushValue(log, 0x33, d2);
    eventPushValue(log, 0x34, d3);
    eventPushValue(log, 0x35, d4);
    eventPushValue(log, 0x36, d5);
    eventPushValue(log, 0x37, d6);
    eventPushValue(log, 0x38, d7);
    eventPushValue(log, 0x39, d8);
    eventPushValue(log, 0x3A, d9);
    eventPushValue(log, 0x3B, d10);
    battleSceneRecordFill(b);
    g = &lbl_803C8DA0;
    g->a1 = 0;
    g->a2 = 0;
    g->a3 = 0;
    g->a4 = 0;
    g->a0 = 0;
    for (i = 0; i < 0x20; i++) {
        lbl_803C8DA0.x[i] = 0;
        lbl_803C8DA0.a[i] = 0;
        lbl_803C8DA0.b[i] = 12345;
    }
    lbl_803C8DA0.a5 = -1;
    lbl_803C8DA0.a6 = 0;
    lbl_803C8DA0.c8 = 0;
    lbl_803C8DA0.cc = 0;
}

#pragma pop
}
