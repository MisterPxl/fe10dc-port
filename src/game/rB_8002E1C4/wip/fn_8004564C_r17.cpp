#include "game/names.h"
/* actionExecuteMain (round 17): case locals hoisted to a /*P*/ block and one sw.py pass: 313 of 1050 by position (was 325).
 * The rotation is unchanged: the case-34 loop counter (and Rec's v) outrank o; declaration order, loop forms, a
 * member-function body, a wrapper and a loop inline did not move it. */
/* actionExecuteMain: near miss. Structure matches (1050 of 1050 instructions); registers rotated: o and p should be r31/r29 but take r30/r28 because the first case-local in each case outranks them; plus one load order in Fire87/88. Compiles on its own. */
/* Command action start: per-kind setup dispatch (names guessed). */
#include "game/rT_80026898/types.h"
struct W3 { u32 a, b, c; };
struct SpecA { Unit* u; u8 x, y, r, k; void* it; u8 m, m1, m2, m3; };
struct SpecB { Unit* u; u8 x, y, r, k; Item* it; u8 m, m1, m2, m3; };
struct TB { u32 w0, w4, w8, wC; };
struct Cel { u8 b0, b1, b2, b3; void* w4; };
struct Mark { Unit* u; u8 b4; u8 b5; u8 b6; u8 b7; };
struct Map2 { u8 pad[0xD]; u8 occ[0x3000]; u8 flags[0x10000]; };
extern "C" {
extern Map2 lbl_803EC898;
extern u8 lbl_803CAB38[];
extern u8 lbl_803CB770[];
extern const TB lbl_8037B188, lbl_8037B1F0;
extern const SpecA lbl_8037B198, lbl_8037B200;
extern u8 lbl_8037AE48[], lbl_8037AE70[], lbl_8037AE90[], lbl_8037AED0[], lbl_8037AF08[], lbl_8037AF80[], lbl_8037B058[], lbl_8037B118[], lbl_8037B140[], lbl_8037B168[];
void* effectSpawnByName(const char*, void*);
void soundSfxStart(const char*, f32);
void effectSetPosition(void*, f32, f32, f32);
u8* mapObjFindAt(void*, int, int, int);
void procBuildPitFallSpawn(int, int, void*);
void unitStatusSetSlotA(void*, Unit*, int);
void actionShoveSetup(CmdState*, void*, int);
int unitWeightSpeedRate(Unit*, Unit*);
int battleRandomRollOrForced(u8);
int unitIsBoss(Unit*);
void muRescueSpawn(Unit*, Unit*, void*);
W3 unitModelCentrePosition(Unit*);
void missIconSpawnActive(W3, void*);
void muRescueSpawnAlt(Unit*, Unit*, void*);
void* spriteCreateActive(void*, void*);
void unitDropCarriedPartner(Unit*, int, int, int);
void muDropSpawn(Unit*, Unit*, int, int, void*);
void battleInitDuelFromTemplates(void*, Unit*, Unit*);
void battleSequenceRunCommand(void*, int, int);
void battleGuardAllyReplay(void*, int);
void battleExpAwardForUnit(void*);
void battleTransformGaugeAdvanceBoth(void*);
void eventListEnd(void*);
void battleInitFromBlocksSingle(void*, Unit*, void*);
void battleInit(void*);
void ballistaFireAndBattleStart(CmdState*, void*);
void itemUseEffectApplyScript(Unit*, void*, void*);
void muSendSpawn(Unit*, Unit*, Unit*, void*);
void unitTurnByDirection(Unit*, u8, int, int, void*);
void kind8NodePairSpawn(void*);
void* disposResidentFind(int);
void disposLoadByName(void*, int, void*);
void* itemRecordByName(const char*);
void reachScanForAfflicted(Unit*, void*);
void reachScanForWounded(Unit*, void*);
void battleInitFromTableWithUnit(void*, Unit*, int);
void battleActionPrepare(void*);
void boonEffect(void*, void*);
void blessingEffect(void*, void*);
void useSceneBattleSpawnProc(void*, void*);
void boonCureEffectStart(int a);
void blessingHealEffectStart(int a);
void targetStatusSetAndFlagActor();
Cel* recordListAt(void*, int);
s16 unitEffectiveMagic(Unit*);
void eventPushHitOrMiss(void*, int);
void chantTargetStep(CmdState*, void*);
void blissSongPrepare(CmdState*, void*);
void sorrowSongPrepare(CmdState*, void*);
void valiantSongPrepare(CmdState*, void*);
void fullRecoverSongPrepare(CmdState*, void*);
void itemSlotClearReturnSelf(Item*);
void itemSlotInitByName(Item*, const char*);
void equipFlagsCheckAndSet(void*, Item*);
void itemSlotDtor(Item*, int);
void kind5NodeSpawn(void*, int, int, int);
int gameDataMoneyGet(void*);
void gameDataMoneySet(void*, int);
int kind5NodeExists(int, int, int);
void* mapObjRecordAddressFromBytes(void* t);
void mapRouteCharToDirection(void*, void*);
void unitLineTargetsCollect(int, int, void*);
void procBuildRockSpawn(int, int, void*, int, void*);
Mark* gameDataArmyOrders(void*, int);
u8* mapObjAdjacentWithFreeTileFind(void*, int, int, int);
void unitSetTilePosition(Unit*, int, int);
void muClimbSpawn(Unit*, u8, int, int);
void actionApplyWholeAttackItem(CmdState*, void*);
void actionApplyBossSingleTargetItem(CmdState*, void*);
void actionApplyWholeCondAttackItem(CmdState*, void*);
int aiSummonGroupPickSafest(Unit*);
int aiSummonGroupByIndex(Unit*);
s8 unitEquippedWeaponIndex(Unit*);
void battleInitFromBlocks(void*, void*, void*);
void battleHpChangeSecond(void*, int);
void useSceneLive(void*, int);
void useSceneRelive(void*, int);
int unitEffectiveMaxHp(Unit*);

static inline void Enc(void* p) {
    void* e = effectSpawnByName(lbl_803619D0, p);
    if (e) {
        Unit* u = lbl_803CA870.unit;
        soundSfxStart(lbl_803619D0 + 0xC, 0.0f);
        f32 z = *(f32*)((u8*)u + 0xC);
        f32 y = *(f32*)((u8*)u + 8);
        f32 x = *(f32*)((u8*)u + 4);
        effectSetPosition(e, x, y, z);
    }
}
static inline void SetAct(u8 k) {
    CmdState* c = &lbl_803CA870;
    c->action = k;
    if ((s8)c->f16 == 0) c->fd = k;
}
static inline u8 Dir(s8 x1, s8 y1, s8 x2, s8 y2) {
    if (x1 < x2) return 2;
    if (x1 > x2) return 1;
    if (y1 < y2) return 4;
    if (y1 > y2) return 8;
    return 0x40;
}
static inline u8 Opp(u8 d) {
    switch (d) {
    case 1: return 2;
    case 2: return 1;
    case 4: return 8;
    case 8: return 4;
    }
    return 0x40;
}
static inline void Occupy(void* r, int k, void* p) {
    CmdState* c = &lbl_803CA870;
    Map2* m = &lbl_803EC898;
    m->occ[(s8)c->cx + (s8)c->cy * 0x40] = c->unit->fc;
    disposLoadByName(r, k, p);
}
static inline void Hop(CmdState* o, void* p, int k) {
    Unit* u = lbl_803CA870.unit;
    int x = u->x102;
    int y = u->y103;
    u8* q = mapObjAdjacentWithFreeTileFind(lbl_803CB770, x, y, k);
    int tx = x + ((s8)q[0] - x) * 2;
    int ty = y + ((s8)q[1] - y) * 2;
    u8 d = Dir(x, y, (s8)tx, (s8)ty);
    unitSetTilePosition(u, (s8)tx, (s8)ty);
    muClimbSpawn(u, d, p != 0, 0);
    o->cx = tx;
    o->cy = ty;
}
static inline void Rec(CmdState* o, int k) {
    u8 y = o->y;
    u8 x = o->x;
    u8 v = (u8)o->f18;
    Unit* u = o->unit;
    Mark* r = gameDataArmyOrders(lbl_803CAB38, k);
    r->u = u;
    r->b4 = v;
    if ((s8)x >= 0) r->b6 = x;
    if ((s8)y >= 0) r->b7 = y;
}
static inline W3 Get(Unit* u) { W3 v = unitModelCentrePosition(u); return v; }
#define B lbl_803C8E80
#define COUNT (*(int*)lbl_803E7320)
static inline void Fire87(void* p, Item* it) {
    CmdState* c = &lbl_803CA870;
    Unit* u1 = c->unit;
    Unit* u2 = c->unit2;
    itemSlotClearReturnSelf(it);
    itemSlotInitByName(it, lbl_803619D0 + 0x50);
    SpecB b;
    SpecA a = lbl_8037B198;
    a.u = u2;
    a.x = u2->x102;
    a.y = u2->y103;
    a.r = unitEquippedWeaponIndex(u2);
    *(u32*)&b.x = lbl_8037B188.w4;
    *(u32*)&b.m = lbl_8037B188.wC;
    b.u = u1;
    b.x = c->cx;
    b.y = c->cy;
    b.it = it;
    battleInitFromBlocks(B, &b, &a);
    battleActionPrepare(B);
    battleHpChangeSecond(B, unitEffectiveMagic(lbl_803CA870.unit) / 2);
    eventPushHitOrMiss(B, 1);
    useSceneLive(p, 0);
    itemSlotDtor(it, -1);
}
static inline void Fire88(void* p, Item* it) {
    CmdState* c = &lbl_803CA870;
    Unit* u1 = c->unit;
    Unit* u2 = c->unit2;
    itemSlotClearReturnSelf(it);
    itemSlotInitByName(it, lbl_803619D0 + 0x5E);
    SpecB b;
    SpecA a = lbl_8037B200;
    a.u = u2;
    a.x = u2->x102;
    a.y = u2->y103;
    a.r = unitEquippedWeaponIndex(u2);
    *(u32*)&b.x = lbl_8037B1F0.w4;
    *(u32*)&b.m = lbl_8037B1F0.wC;
    b.u = u1;
    b.x = c->cx;
    b.y = c->cy;
    b.it = it;
    battleInitFromBlocks(B, &b, &a);
    battleActionPrepare(B);
    int h = c->unit2->s114;
    battleHpChangeSecond(B, (s16)(unitEffectiveMaxHp(c->unit2) - h));
    eventPushHitOrMiss(B, 1);
    useSceneRelive(p, 0);
    itemSlotDtor(it, -1);
}

int actionExecuteMain(CmdState* o, void* p) {
    u8 buf[0x108];
    Item it30;
    Item it87;
    Item it88;
/*P*/
    int i34;
    Unit* f27;
    Unit* f28;
    Unit* f29;
    u8 d7;
    void* s17;
    u8 k33;
    void* r33;
    Unit* u35;
    Unit* u34;
    int ny47;
    Cel* c34;
    void* a34;
    CmdState* c27;
    s16 v34;
    u8 y47;
    u8* t47;
    int dx47;
    int dy47;
    int nx47;
    u8 b34;
    Unit* u10;
    u8 x47;
    void* r86;
    void* r90;
/*E*/
    switch (o->action) {
    case 37:
        Enc(p);
        break;
    case 46:
        mapObjFindAt(lbl_803CB770, (s8)o->cx, (s8)o->cy, 9);
        procBuildPitFallSpawn((s8)o->cx, (s8)o->cy, p);
        unitStatusSetSlotA((u8*)lbl_803CA870.unit + 0x110, lbl_803CA870.unit, 1);
        break;
    case 19:
        actionShoveSetup(o, p, 1);
        break;
    case 20:
        actionShoveSetup(o, p, 2);
        break;
    case 25:
        if (battleRandomRollOrForced((u8)unitWeightSpeedRate(o->unit, o->unit2)) && !unitIsBoss(o->unit2)) {
            muRescueSpawn(o->unit, o->unit2, p);
            *(int*)o->pad1c = 1;
        } else {
            missIconSpawnActive(Get(o->unit2), p);
            *(int*)o->pad1c = 0;
        }
        break;
    case 26:
        muRescueSpawnAlt(o->unit, o->unit2, p);
        break;
    case 27: {
        c27 = &lbl_803CA870;
        switch (lbl_803EC898.flags[(s8)c27->x + (s8)c27->y * 0x40]) {
        case 1:
            o->action = 0x25;
            if ((s8)o->f16 == 0) o->fd = 0x25;
            Enc(p);
            break;
        case 2:
            spriteCreateActive(lbl_8037AE48, p);
            break;
        default: {
            f27 = o->unit->f8;
            unitDropCarriedPartner(o->unit, (s8)o->x, (s8)o->y, 1);
            muDropSpawn(o->unit, f27, (s8)o->x, (s8)o->y, p);
            break;
        }
        }
        break;
    }
    case 15:
    case 21:
    case 22:
    case 65:
        battleInitDuelFromTemplates(B, o->unit, o->unit2);
        battleSequenceRunCommand(B, o->action, 0);
        battleGuardAllyReplay(B, o->action);
        battleExpAwardForUnit(B);
        battleTransformGaugeAdvanceBoth(B);
        eventListEnd(B + 0xDE0);
        spriteCreateActive(lbl_8037AF80, p);
        break;
    case 40:
        battleInitFromBlocksSingle(B, o->unit, mapObjFindAt(lbl_803CB770, (s8)o->x, (s8)o->y, 4));
        battleInit(B);
        eventListEnd(B + 0xDE0);
        spriteCreateActive(lbl_8037B058, p);
        break;
    case 43:
    case 50:
        ballistaFireAndBattleStart(o, p);
        break;
    case 16:
        spriteCreateActive(lbl_8037AE90, p);
        break;
    case 53:
        spriteCreateActive(lbl_8037AE70, p);
        SetAct(4);
        break;
    case 4:
        itemUseEffectApplyScript(o->unit, o->unit->items[(s8)o->item].data, p);
        break;
    case 28: {
        f28 = o->unit->f8;
        unitDropCarriedPartner(o->unit, (s8)o->cx, (s8)o->cy, 1);
        muSendSpawn(o->unit, o->unit2, f28, p);
        *(Unit**)o->pad8 = f28;
        break;
    }
    case 29: {
        f29 = o->unit2->f8;
        unitDropCarriedPartner(o->unit2, (s8)o->x, (s8)o->y, 1);
        muSendSpawn(o->unit2, o->unit, f29, p);
        *(Unit**)o->pad8 = f29;
        break;
    }
    case 7: {
        d7 = Dir(o->unit->x102, o->unit->y103, o->unit2->x102, o->unit2->y103);
        unitTurnByDirection(o->unit, d7, 8, 0, p);
        unitTurnByDirection(o->unit2, Opp(d7), 8, 0, p);
        lbl_803EC898.flags[o->unit->x102 + o->unit->y103 * 0x40] |= 2;
        kind8NodePairSpawn(p);
        break;
    }
    case 78:
        spriteCreateActive(lbl_8037AED0, p);
        break;
    case 17: {
        s17 = &lbl_803CA870.unit2->items[(s8)lbl_803CA870.item];
        *(void**)((u8*)spriteCreateActive(lbl_8037AF08, p) + 0x54) = s17;
        break;
    }
    case 33: {
        k33 = lbl_803CAB38[0x90];
        lbl_803CAB38[0x90] = k33 + 1;
        r33 = disposResidentFind(k33);
        if (!r33) r33 = disposResidentFind(k33 - 1);
        if (r33) Occupy(r33, 0, p);
        break;
    }
    case 35: {
        u35 = o->unit;
        reachScanForAfflicted(u35, itemRecordByName(lbl_803619D0 + 0x22));
        if (COUNT) {
            battleInitFromTableWithUnit(B, lbl_803CA870.unit, -1);
            battleActionPrepare(B);
            boonEffect(p, (void*)boonCureEffectStart);
        }
        break;
    }
    case 34: {
        u34 = o->unit;
        reachScanForWounded(u34, itemRecordByName(lbl_803619D0 + 0x2B));
        if (COUNT) {
            for (i34 = 0; i34 < COUNT; i34++) {
                c34 = recordListAt(lbl_803E7320, i34);
                a34 = c34->w4;
                b34 = c34->b2;
                v34 = unitEffectiveMagic(o->unit);
                c34->b0 = 3;
                c34->b1 = v34;
                c34->b2 = b34;
                c34->w4 = a34;
            }
            battleInitFromTableWithUnit(B, lbl_803CA870.unit, -1);
            battleActionPrepare(B);
            blessingEffect(p, (void*)blessingHealEffectStart);
        }
        break;
    }
    case 31:
        battleInitDuelFromTemplates(B, o->unit, o->unit2);
        battleActionPrepare(B);
        eventPushHitOrMiss(B, 1);
        useSceneBattleSpawnProc(p, (void*)targetStatusSetAndFlagActor);
        break;
    case 18:
    case 44:
    case 64:
        chantTargetStep(o, p);
        break;
    case 66:
    case 67:
    case 68:
        blissSongPrepare(o, p);
        break;
    case 69:
    case 70:
    case 71:
        sorrowSongPrepare(o, p);
        break;
    case 72:
    case 73:
    case 74:
        valiantSongPrepare(o, p);
        break;
    case 75:
    case 76:
    case 77:
        fullRecoverSongPrepare(o, p);
        break;
    case 30:
        o->unit->f10c |= 0x2000;
        itemSlotClearReturnSelf(&it30);
        itemSlotInitByName(&it30, lbl_803619D0 + 0x34);
        battleInitDuelFromTemplates(B, o->unit, o->unit2);
        equipFlagsCheckAndSet(B, &it30);
        battleSequenceRunCommand(B, 0xF, 0);
        battleExpAwardForUnit(B);
        battleTransformGaugeAdvanceBoth(B);
        eventListEnd(B + 0xDE0);
        spriteCreateActive(lbl_8037AF80, p);
        itemSlotDtor(&it30, -1);
        break;
    case 9:
    case 13:
    case 14:
    case 38:
    case 42:
    case 45:
        kind5NodeSpawn(p, o->action, (s8)o->cx, (s8)o->cy);
        break;
    case 55:
    case 59:
        kind5NodeSpawn(p, o->action, (s8)o->x, (s8)o->y);
        break;
    case 10:
    case 11:
    case 12:
        if (lbl_803CA870.pad17 & 0x10) {
            u8* g = lbl_803CAB38;
            if (g[0x11] == 0) {
                gameDataMoneySet(g, gameDataMoneyGet(g) - 0x32);
            }
        }
        if (kind5NodeExists(0xB, (s8)o->x, (s8)o->y)) {
            SetAct(0xB);
        } else if (kind5NodeExists(0xC, (s8)o->x, (s8)o->y)) {
            SetAct(0xC);
        }
        if ((s8)lbl_803CA870.item < 0) {
            u10 = o->unit;
            itemUseEffectApplyScript(u10, itemRecordByName(lbl_803619D0 + 0x40), p);
        } else {
            itemUseEffectApplyScript(o->unit, o->unit->items[(s8)o->item].data, p);
        }
        break;
    case 47: {
        y47 = lbl_803CA870.cy;
        x47 = lbl_803CA870.cx;
        t47 = mapObjFindAt(lbl_803CB770, (s8)x47, (s8)y47, 10);
        switch (t47[3]) {
        case 1: dx47 = -1; break;
        case 2: dx47 = 1; break;
        default: dx47 = 0; break;
        }
        nx47 = (s8)(x47 + dx47);
        switch (t47[3]) {
        case 4: dy47 = 1; break;
        case 8: dy47 = -1; break;
        default: dy47 = 0; break;
        }
        ny47 = (s8)(y47 + dy47);
        mapRouteCharToDirection(mapObjRecordAddressFromBytes(t), buf);
        unitLineTargetsCollect(nx47, ny47, buf);
        procBuildRockSpawn(nx47, ny47, buf, 0, p);
        break;
    }
    case 51:
    case 52:
        if (o->action == 0x33) {
            Rec(o, 0);
        } else {
            Rec(o, 3);
        }
        break;
    case 56:
        Hop(o, p, 1);
        break;
    case 57:
        Hop(o, p, 0);
        break;
    case 58:
        battleInitFromBlocksSingle(B, o->unit, mapObjFindAt(lbl_803CB770, (s8)o->x, (s8)o->y, 4));
        battleInit(B);
        eventListEnd(B + 0xDE0);
        spriteCreateActive(lbl_8037B058, p);
        break;
    case 60:
        spriteCreateActive(lbl_8037B118, p);
        break;
    case 32:
        spriteCreateActive(lbl_8037B140, p);
        break;
    case 61:
        lbl_803CA870.f18 = 0;
        spriteCreateActive(lbl_8037B168, p);
        break;
    case 62:
        lbl_803CA870.f18 = 1;
        spriteCreateActive(lbl_8037B168, p);
        break;
    case 63:
        lbl_803CA870.f18 = 2;
        spriteCreateActive(lbl_8037B168, p);
        break;
    case 80:
    case 81:
    case 82:
    case 94:
    case 95:
        actionApplyWholeAttackItem(o, p);
        break;
    case 83:
    case 84:
    case 85:
    case 96:
        actionApplyBossSingleTargetItem(o, p);
        break;
    case 86: {
        r86 = (void*)aiSummonGroupPickSafest(o->unit);
        if (r86) Occupy(r86, 3, p);
        break;
    }
    case 87:
        Fire87(p, &it87);
        break;
    case 88:
        Fire88(p, &it88);
        break;
    case 90: {
        r90 = (void*)aiSummonGroupByIndex(o->unit);
        if (r90) Occupy(r90, 3, p);
        break;
    }
    case 91:
    case 92:
    case 93:
        actionApplyWholeCondAttackItem(o, p);
        break;
    case 79:
    case 89:
        break;
    default:
        return 1;
    }
    return 0;
}
}
