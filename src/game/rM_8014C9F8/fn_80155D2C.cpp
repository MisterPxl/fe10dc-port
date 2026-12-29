#include "game/names.h"
/* AI: best tile for an attack, scored with the battle preview; aiPickActionTile, aiPickActionTileNear, aiPickActionTileFar. */
#include "game/rM_8014C9F8/ai.h"
#if TARGET_PC
struct BA { FE10_P32(Unit) u; s8 x; s8 y; u8 p; u8 e; int a; int b; };
/* battleInitFromBlocks reads the DOL templates lbl_80386EE0..F50 byte-wise (+4..+7, +0xC); gen_data emits them as
   their Wii bytes (tools/port/wii_data.txt), so a plain struct copy is right on the host too. */
#define BA_TPL(t) t
#else
struct BA { Unit* u; s8 x; s8 y; u8 p; u8 e; int a; int b; };
#define BA_TPL(t) t
#endif
struct Cf { u8 pad[0x14]; u8 a[1]; };
#if TARGET_PC
class TF {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int at(Unit* a0, s16 a1, s16 a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1, a2); }
};
#else
class TF {
public:
    virtual int check(Unit*);
    virtual int at(Unit*, s16, s16);
};
#endif
extern "C" {
extern u8 lbl_803C8E80[];
extern BA lbl_80386F40, lbl_80386F50;
extern void itemSlotClearReturnSelf(void*);
extern void itemSlotDtor(void*, int);
extern void itemSlotInit(void*, void*);
extern void* itemRecordById(int);
extern BA lbl_80386EE0, lbl_80386EF0, lbl_80386F00, lbl_80386F10;
extern u8 lbl_803CAB38[];
extern void* lbl_804CA66C;
extern void battleInitFromBlocks(u8*, const BA&, const BA&);
extern void battleSequenceRunWithVantageRoll(u8*, int);
extern u8 unitEquippedWeaponIndex(Unit*);
extern int aiTileClosedToArmy2Unit(Unit*, int, int);
extern u16 aiThreatValueAtTile(int, int);
extern int aiMoveLimitHpOrDefault(Unit*);
#if TARGET_PC
extern FE10_PROTO void aiSimulateDuelOutcome(u8*, u8*, int*, int*, p32arg);
#else
extern void aiSimulateDuelOutcome(u8*, u8*, int*, int*, int);
#endif
extern void aiMarkAttackRange(Unit*, Unit*, void*);
#if TARGET_PC
extern FE10_PROTO u8* residentSymbolFind(p32arg);
#else
extern u8* residentSymbolFind(u32);
#endif
extern int aiDuelOutcomeScore(u8*, AiBest*);
extern int aiNeighbourThreatScore(u8*, AiBest*);
extern int aiTargetTypeScore(u8*, AiBest*);
extern u32* gameDataSettingsPtr(void*);
extern s16 unitEffectiveMaxHp(u8*);
extern s8 unitAggroModifier(u8*);
extern int unitIsBoss(u8*);
extern int skillTableHasName(void*, void*);

static inline int Score(Unit* u, AiBest* c, int& ha) {
    
    int z3;
    int hp2;
    int z1;
    int hb;
    int k;
    int z2;
    int v;
    int s;
    int hp;
    int z4;
    int v2;
    u8* b;
    u8* w2;
    u8* p;

    p = residentSymbolFind(*(u32*)((u8*)u + 0x3A4));
    s = aiDuelOutcomeScore(p, c);
    w2 = lbl_803C8E80 + 0x4A0;
    hp = *(s8*)(lbl_803C8E80 + 0x114);
    {
        f32 mx = unitEffectiveMaxHp(lbl_803C8E80);
        z1 = (int)(10.0f * (unitEffectiveMaxHp(lbl_803C8E80) - hp) / mx);
        ha = 0.03125f*((f32)z1 * (f32)(s8)p[0xD]);
    }
    hp2 = *(s8*)(w2 + 0x114);
    {
        f32 mx = unitEffectiveMaxHp(w2);
        z2 = (int)(10.0f * (unitEffectiveMaxHp(w2) - hp2) / mx);
        hb = 0.03125f*((f32)z2 * (f32)(s8)p[6]);
    }
    s += hb - ha;
    s += aiNeighbourThreatScore(p, c);
    s += aiTargetTypeScore(p, c);
    k = 0;
    switch (*gameDataSettingsPtr(lbl_803CAB38) & 3) {
    case 2:
#if TARGET_PC
        switch ((lbl_803CAB38 + (((Unit*)fe10_p32(*(u32*)(lbl_803C8E80 + 0x890))))->team[8])[0x14])
#else
        switch ((lbl_803CAB38 + (*(Unit**)(lbl_803C8E80 + 0x890))->team[8])[0x14])
#endif
        {
        case 0:
        case 1:
            k = 10;
            break;
        }
        break;
    }
    s += k;
    z3 = aiThreatValueAtTile((s8)*(u8*)(lbl_803C8E80 + 0x102), (s8)*(u8*)(lbl_803C8E80 + 0x103)) >> 4;
    v = 0.03125f * ((f32)z3 * (f32)(s8)p[0xC]);
    s += v;
    b = lbl_803C8E80 + 0x4A0;
    z4 = unitAggroModifier(b);
    v2 = 0.03125f * ((f32)z4 * (f32)(s8)p[0xA]);
    if (unitIsBoss(lbl_803C8E80) == 0 && skillTableHasName(b + 0x12C, lbl_804CA66C)) {
        v2 -= 1000;
    }
    switch (*gameDataSettingsPtr(lbl_803CAB38) & 3) {
    case 2:
        if (*(u32*)(b + 0x10C) & 1) {
            v2 += 5;
        }
        break;
    }
    s += v2;
    return s;
}
int aiPickActionTile(Unit* u, AiBest* c, TF* f) {
    
    int cost;
    Map* m;
    Inv* inv;
    int y;
    int x;
    int s;
    int d;
    int best;
    u32 t;
    int r;

    inv = &u->inv[c->item];
    m = &lbl_803EC898;
    best = 0x80000000;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (m->costS[(s8)x + (s8)y * 0x40] < 0) continue;
            if (lbl_803EC898.b5S[(s8)x + (s8)y * 0x40]) continue;
            if (aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) continue;
            if (lbl_803EC898.g4[(s8)x + (s8)y * 0x40] == 0) continue;
            t = m->ter[0][(s8)x + (s8)y * 0x40];
            if (t && t != u->padFC[0]) continue;
            cost = aiThreatValueAtTile((s8)x, (s8)y);
            if (aiMoveLimitHpOrDefault(u) < cost) continue;
            if (f->at(c->t, x, y) == 0) continue;
            {
                BA b2 = BA_TPL(lbl_80386EF0);
                b2.u = c->t;
                b2.x = c->t->x;
                b2.y = c->t->y;
                b2.p = unitEquippedWeaponIndex(c->t);
                {
                    BA b1 = BA_TPL(lbl_80386EE0);
                    b1.u = u;
                    b1.x = x;
                    b1.y = y;
                    b1.p = c->item;
                    battleInitFromBlocks(lbl_803C8E80, b1, b2);
                }
            }
            battleSequenceRunWithVantageRoll(lbl_803C8E80, lbl_803CA870.action);
            {
                int ac, a8;
                aiSimulateDuelOutcome(lbl_803C8E80, lbl_803C8E80 + 0x4A0, &a8, &ac, 0);
                d = a8 - ac;
                d -= aiThreatValueAtTile((s8)x, (s8)y) >> 4;
                aiMarkAttackRange(u, c->t, inv);
                if (d > best) {
                    c->x = x;
                    best = d;
                    c->y = y;
                }
            }
        }
    }
    r = 0;
    if (best != 0x80000000) {
        {
            BA b2 = BA_TPL(lbl_80386F10);
            b2.u = c->t;
            b2.x = c->t->x;
            b2.y = c->t->y;
            b2.p = unitEquippedWeaponIndex(c->t);
            {
                BA b1 = BA_TPL(lbl_80386F00);
                b1.u = u;
                b1.x = c->x;
                b1.y = c->y;
                b1.p = c->item;
                battleInitFromBlocks(lbl_803C8E80, b1, b2);
            }
        }
        battleSequenceRunWithVantageRoll(lbl_803C8E80, lbl_803CA870.action);
        c->score = Score(u, c, d);
        r = 1;
        c->score += best;
    }
    return r;
}
int aiPickActionTileNear(Unit* u, AiBest* c, TF* f) {
    
    int cost;
    Map* m;
    Inv* inv;
    int y;
    int x;
    int s;
    int d;
    int best;
    u32 t;
    int r;

    inv = &u->inv[c->item];
    m = &lbl_803EC898;
    best = 0x80000000;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (m->costS[(s8)x + (s8)y * 0x40] < 0) continue;
            if (lbl_803EC898.b5S[(s8)x + (s8)y * 0x40]) continue;
            if (aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) continue;
            if (lbl_803EC898.g4[(s8)x + (s8)y * 0x40] == 0) continue;
            if ((s16)lbl_803EC898.cost2[(s8)x + (s8)y * 0x40] > 1) continue;
            t = m->ter[0][(s8)x + (s8)y * 0x40];
            if (t && t != u->padFC[0]) continue;
            cost = aiThreatValueAtTile((s8)x, (s8)y);
            if (aiMoveLimitHpOrDefault(u) < cost) continue;
            if (f->at(c->t, x, y) == 0) continue;
            {
                BA b2 = BA_TPL(lbl_80386EF0);
                b2.u = c->t;
                b2.x = c->t->x;
                b2.y = c->t->y;
                b2.p = unitEquippedWeaponIndex(c->t);
                {
                    BA b1 = BA_TPL(lbl_80386EE0);
                    b1.u = u;
                    b1.x = x;
                    b1.y = y;
                    b1.p = c->item;
                    battleInitFromBlocks(lbl_803C8E80, b1, b2);
                }
            }
            battleSequenceRunWithVantageRoll(lbl_803C8E80, lbl_803CA870.action);
            {
                int ac, a8;
                aiSimulateDuelOutcome(lbl_803C8E80, lbl_803C8E80 + 0x4A0, &a8, &ac, 0);
                d = a8 - ac;
                d -= aiThreatValueAtTile((s8)x, (s8)y) >> 4;
                aiMarkAttackRange(u, c->t, inv);
                if (d > best) {
                    c->x = x;
                    best = d;
                    c->y = y;
                }
            }
        }
    }
    r = 0;
    if (best != 0x80000000) {
        {
            BA b2 = BA_TPL(lbl_80386F10);
            b2.u = c->t;
            b2.x = c->t->x;
            b2.y = c->t->y;
            b2.p = unitEquippedWeaponIndex(c->t);
            {
                BA b1 = BA_TPL(lbl_80386F00);
                b1.u = u;
                b1.x = c->x;
                b1.y = c->y;
                b1.p = c->item;
                battleInitFromBlocks(lbl_803C8E80, b1, b2);
            }
        }
        battleSequenceRunWithVantageRoll(lbl_803C8E80, lbl_803CA870.action);
        c->score = Score(u, c, d);
        r = 1;
        c->score += best;
    }
    return r;
}
int aiPickActionTileFar(Unit* u, AiBest* c, TF* f) {
    
    int cost;
    Map* m;
    Inv* inv;
    int y;
    int x;
    int s;
    int d;
    int best;
    u32 t;
    int r;

    inv = &u->inv[c->item];
    m = &lbl_803EC898;
    best = 0x80000000;
    for (y = m->y0; y <= m->y1 - 1; y++) {
        for (x = m->x0; x <= m->x1 - 1; x++) {
            if (m->costS[(s8)x + (s8)y * 0x40] < 0) continue;
            if (lbl_803EC898.b5S[(s8)x + (s8)y * 0x40]) continue;
            if (aiTileClosedToArmy2Unit(u, (s8)x, (s8)y)) continue;
            if (lbl_803EC898.g4[(s8)x + (s8)y * 0x40] == 0) continue;
            if ((s16)lbl_803EC898.cost2[(s8)x + (s8)y * 0x40] <= 1) continue;
            t = m->ter[0][(s8)x + (s8)y * 0x40];
            if (t && t != u->padFC[0]) continue;
            cost = aiThreatValueAtTile((s8)x, (s8)y);
            if (aiMoveLimitHpOrDefault(u) < cost) continue;
            if (f->at(c->t, x, y) == 0) continue;
            {
                BA b2 = BA_TPL(lbl_80386EF0);
                b2.u = c->t;
                b2.x = c->t->x;
                b2.y = c->t->y;
                b2.p = unitEquippedWeaponIndex(c->t);
                {
                    BA b1 = BA_TPL(lbl_80386EE0);
                    b1.u = u;
                    b1.x = x;
                    b1.y = y;
                    b1.p = c->item;
                    battleInitFromBlocks(lbl_803C8E80, b1, b2);
                }
            }
            battleSequenceRunWithVantageRoll(lbl_803C8E80, lbl_803CA870.action);
            {
                int ac, a8;
                aiSimulateDuelOutcome(lbl_803C8E80, lbl_803C8E80 + 0x4A0, &a8, &ac, 0);
                d = a8 - ac;
                d -= aiThreatValueAtTile((s8)x, (s8)y) >> 4;
                aiMarkAttackRange(u, c->t, inv);
                if (d > best) {
                    c->x = x;
                    best = d;
                    c->y = y;
                }
            }
        }
    }
    r = 0;
    if (best != 0x80000000) {
        {
            BA b2 = BA_TPL(lbl_80386F10);
            b2.u = c->t;
            b2.x = c->t->x;
            b2.y = c->t->y;
            b2.p = unitEquippedWeaponIndex(c->t);
            {
                BA b1 = BA_TPL(lbl_80386F00);
                b1.u = u;
                b1.x = c->x;
                b1.y = c->y;
                b1.p = c->item;
                battleInitFromBlocks(lbl_803C8E80, b1, b2);
            }
        }
        battleSequenceRunWithVantageRoll(lbl_803C8E80, lbl_803CA870.action);
        c->score = Score(u, c, d);
        r = 1;
        c->score += best;
    }
    return r;
}
}
