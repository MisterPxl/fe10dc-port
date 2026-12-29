/* Gameplay verification commands for the bot (docs/port/GAMEPLAY_VERIFY.md).

   The bot (bot.cpp) passes every command it does not know to fe10_verify_cmd(). They call the
   game's own functions on the current game state and write what they return, so the same calls
   can be replayed on the original PowerPC code (tools/port/verify/ppcdiff.py runs main.dol in
   an emulator on the memory written next to the results) or checked against the disc data
   (tools/port/verify/tables.py).

     vtest PREFIX SEEDS     differential test input + port results:
                            PREFIX.fe10dump  the window (MEM1, widened statics, MEM2) and the
                                             scratch block with one battle-unit copy (0x4A0) per
                                             unit on the map, written before any test call
                            PREFIX.txt       one line per call, see below
                            calls, each from a fixed random state (a, b, c) = seed(s):
                              roll V B s     statGrowthRollCount(V, B): one level-up stat roll
                              lv U s         levelUpGainsRoll(bu, d): the 8 gains of a level-up
                              bexp U s       levelUpGainsApply(bu, d): BEXP level-up (three stats)
                              auto U s       unitAutoLevelRandomStats(bu): auto-level, the changed bytes
                            each line ends with the random state after the call.
     tabledump PATH         persons, classes, items and skills through the game's getters
                            (tables.py compares them with FE10Data.cms on the disc)

   Every call works on copies: the game state is the same afterwards (the random state is put
   back too). */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "fe10/endian.h"
#include "fe10/host.h"
#include "fe10/names.h"

extern "C" {
extern uint8_t* lbl_804CB810;      /* unit table, 0x3F0 per unit */
struct VRng { uint16_t a, b, c; };
extern VRng lbl_804CB5D0;          /* game RNG state (rD fn_80089AA8.cpp) */
int statGrowthRollCount(short v, int blossom);
void levelUpGainsRoll(void* bu, uint8_t* d);
void levelUpGainsApply(void* bu, uint8_t* d);
int unitAutoLevelRandomStats(void* unit);
void battleInitDuelFromTemplates(void* battle, void* a, void* d);
void battleSequenceRunCommand(void* battle, int action, int n);
struct VRec7 { uint8_t v[7]; };
void battleCommandSequencer(void* b, int a, int k);
void battleStatsPrepare(void* b, void* a, void* d, int quiet);
float unitBiorhythmValue(void* bu);
VRec7 unitBiorhythmBonus(void* bu, float bio);
void battleSequenceHookNop(void* bu);
void battleExchangeRun(void* b);
void battleScriptedPairFlagsSet(void* b);
void battleFacingFlagsCompute(void* b);
void battleSceneRecordFill(void* b);
void unitAffinityBonusFill(void* d, uint32_t x, uint32_t y);
void unitSupportBonusCollect(void* p, void* b, int force);
void weaponTriangleBonus(void* b, void* a, void* d);
void battleBowRangeModCompute(void* b, void* a, void* d);
void battleHeightAdvantageCompute(void* b, void* a, void* d);
void battleForecastCompute(void* a, void* d);
void unitSupportBonusApply(void* a);
void battleStatsAffinityBonusFill(void* a);
extern uint8_t lbl_803CAB38[];
void* itemSlotClearReturnSelf(void* it);
int itemSlotInit(void* it, void* rec);
void* itemSlotDtor(void* it, int del);
void equipFlagsCheckAndSet(void* b, void* it);
void battleInitFromTable(void* b, void* u, void* it);
void battleExpAwardForUnit(void* b);
void battleResultsWriteBack(void* b);
void battleFieldsResetAll(void* b); void battleInitFromTableWithUnit(void* b, void* u, int k); void battleActionPrepare(void* b); void battleHpChangeFirst(void* b, int a);
void battleGuardAllyReplay(void* b, int action);
void unitTurnStartHealQueue(void* u);
void pairListInit(void* list);
extern uint8_t lbl_803E7320[];
void battleTransformGaugeAdvanceBoth(void* b);
void* itemRecordById(int id);
void* itemRecordByName(const char* iid);
void unitDropCarriedPartner(void* u, int x, int y, int f);
void* convoyListForCurrentArmy(void);
int itemListAddItem(void* convoy, void* slot);
int itemListFirstEmptySlot(void* convoy);
void skillTableAddByNameIfAbsent(void* list, const char* sid, uint8_t uses, uint8_t flags);
int scriptDialog2Items(char* a, char* b);
int scriptDialog3Items(char* a, char* b, char* c);
int scriptDialog4Items(char* a, char* b, char* c, char* d);
int unitStatBonusByIndex(void* u, int i);
int unitStatRoomToCap(void* u, int i);
int unitMovementClamped(void* u);
int unitEffectiveMaxHp(void*); int unitEffectiveStrength(void*); int unitEffectiveMagic(void*); int unitEffectiveSkill(void*);
int unitEffectiveSpeed(void*); int unitEffectiveLuck(void*); int unitEffectiveDefense(void*); int unitEffectiveResistance(void*);
int unitWeightBase(void* u);
extern int lbl_804CB7A0;
extern uint8_t lbl_803C8E80[];     /* battle context: 3 x 0x4A0 combatants, log at 0xDE0 */
extern uint8_t lbl_803C8DA0[];     /* battle roll state */
}

/* data files the game loaded (IS containers, residentDataLink): their data stays big-endian in port
   memory, ppcdiff must not swap it. Newer files replace older ones they overlap (heap reuse). */
static std::vector<std::pair<uint32_t, uint32_t>> gFiles;
extern "C" void fe10_verify_note_file(const void* p, uint32_t n) {
    uint32_t lo = fe10_c32(p), hi = lo + n;
    for (size_t i = 0; i < gFiles.size();)
        if (gFiles[i].first < hi && lo < gFiles[i].second) gFiles.erase(gFiles.begin() + i); else i++;
    gFiles.push_back({lo, hi});
}


/* stat getters of rH fn_80122460.cpp (one Unit* argument), for gtest */
extern "C" {
int unitBaseMaxHp(void* u);
int unitBaseStrength(void* u);
int unitBaseMagic(void* u);
int unitBaseSkill(void* u);
int unitBaseSpeed(void* u);
int unitBaseLuck(void* u);
int unitBaseDefense(void* u);
int unitBaseResistance(void* u);
int unitBaseMovementClamped(void* u);
int unitLaguzMaxHp(void* u);
int unitLaguzStrength(void* u);
int unitLaguzMagic(void* u);
int unitLaguzSkill(void* u);
int unitLaguzSpeed(void* u);
int unitLaguzLuck(void* u);
int unitLaguzDefense(void* u);
int unitLaguzResistance(void* u);
int unitMovementClamped(void* u);
int unitCapRoomMaxHp(void* u);
int unitCapRoomStrength(void* u);
int unitCapRoomMagic(void* u);
int unitCapRoomSkill(void* u);
int unitCapRoomSpeed(void* u);
int unitCapRoomLuck(void* u);
int unitCapRoomDefense(void* u);
int unitCapRoomResistance(void* u);
int unitCapRoomWeight(void* u);
int unitCapRoomMovement(void* u);
int unitEffectiveMaxHp(void* u);
int unitEffectiveStrength(void* u);
int unitEffectiveMagic(void* u);
int unitEffectiveSkill(void* u);
int unitEffectiveSpeed(void* u);
int unitEffectiveLuck(void* u);
int unitEffectiveDefense(void* u);
int unitEffectiveResistance(void* u);
int unitWeightBase(void* u);
int unitEffectiveMovement(void* u);
int unitWeightEffective(void* u);
}
namespace {
typedef int (*GetFn)(void*);
struct Getter { const char* name; GetFn fn; int bits; };
/* skill-dependent unit functions outside fn_80122460.cpp: Celerity/Provoke/Shade (move, visibility
   weights), Paragon/Blossom EXP gate and EXP scaling */
extern "C" int unitItemModifierResistance(void*);
extern "C" int unitItemModifierWeight(void*);
extern "C" int unitItemModifierMovement(void*);
extern "C" int unitExpUntilLevelCapClamped(void*);
extern "C" int unitAdjustExpGain(void*, int);
const Getter kGetters[] = {
    {"fn_801264E8", (GetFn)unitItemModifierResistance, 8},
    {"fn_801267F8", (GetFn)unitItemModifierWeight, 8},
    {"fn_80126934", (GetFn)unitItemModifierMovement, 8},
    {"fn_801204E8", (GetFn)unitExpUntilLevelCapClamped, 8},
    {"fn_8012246C", (GetFn)unitBaseMaxHp, 16},
    {"fn_801224BC", (GetFn)unitBaseStrength, 16},
    {"fn_8012250C", (GetFn)unitBaseMagic, 16},
    {"fn_8012255C", (GetFn)unitBaseSkill, 16},
    {"fn_801225AC", (GetFn)unitBaseSpeed, 16},
    {"fn_801225FC", (GetFn)unitBaseLuck, 16},
    {"fn_8012264C", (GetFn)unitBaseDefense, 16},
    {"fn_8012269C", (GetFn)unitBaseResistance, 16},
    {"fn_801226EC", (GetFn)unitBaseMovementClamped, 8},
    {"fn_80122720", (GetFn)unitLaguzMaxHp, 16},
    {"fn_80122770", (GetFn)unitLaguzStrength, 16},
    {"fn_80122880", (GetFn)unitLaguzMagic, 16},
    {"fn_80122990", (GetFn)unitLaguzSkill, 16},
    {"fn_80122AA0", (GetFn)unitLaguzSpeed, 16},
    {"fn_80122BB0", (GetFn)unitLaguzLuck, 16},
    {"fn_80122C20", (GetFn)unitLaguzDefense, 16},
    {"fn_80122D30", (GetFn)unitLaguzResistance, 16},
    {"fn_80122E40", (GetFn)unitMovementClamped, 8},
    {"fn_80123288", (GetFn)unitCapRoomMaxHp, 16},
    {"fn_80123318", (GetFn)unitCapRoomStrength, 16},
    {"fn_801233A8", (GetFn)unitCapRoomMagic, 16},
    {"fn_80123438", (GetFn)unitCapRoomSkill, 16},
    {"fn_801234C8", (GetFn)unitCapRoomSpeed, 16},
    {"fn_80123558", (GetFn)unitCapRoomLuck, 16},
    {"fn_801235E8", (GetFn)unitCapRoomDefense, 16},
    {"fn_80123678", (GetFn)unitCapRoomResistance, 16},
    {"fn_80123708", (GetFn)unitCapRoomWeight, 8},
    {"fn_80123780", (GetFn)unitCapRoomMovement, 8},
    {"fn_801237EC", (GetFn)unitEffectiveMaxHp, 16},
    {"fn_8012386C", (GetFn)unitEffectiveStrength, 16},
    {"fn_80123998", (GetFn)unitEffectiveMagic, 16},
    {"fn_80123AC4", (GetFn)unitEffectiveSkill, 16},
    {"fn_80123BF0", (GetFn)unitEffectiveSpeed, 16},
    {"fn_80123D1C", (GetFn)unitEffectiveLuck, 16},
    {"fn_80123DC4", (GetFn)unitEffectiveDefense, 16},
    {"fn_80123EF0", (GetFn)unitEffectiveResistance, 16},
    {"fn_8012401C", (GetFn)unitWeightBase, 8},
    {"fn_8012408C", (GetFn)unitEffectiveMovement, 8},
    {"fn_80124144", (GetFn)unitWeightEffective, 8}
};
}

namespace {
std::string filesJson() {
    std::string s = ",\"be\":[";
    for (size_t i = 0; i < gFiles.size(); i++) {
        char e[48];
        snprintf(e, sizeof e, "%s[%u,%u]", i ? "," : "", gFiles[i].first, gFiles[i].second);
        s += e;
    }
    return s + "]";
}
const uint32_t kUnitSize = 0x3F0, kBuSize = 0x4A0, kUnits = 254;
uint32_t ld(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }   /* native word */

void put32(FILE* f, uint32_t v) {
    uint8_t b[4] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)};
    fwrite(b, 1, 4, f);
}
void region(FILE* f, uint32_t lo, uint32_t hi) {
    const uint32_t P = 0x1000;
    static const uint8_t zero[0x1000] = {0};
    uint32_t a = lo;
    while (a < hi) {
        while (a < hi && !memcmp(FE10_WII(a), zero, P)) a += P;
        if (a >= hi) break;
        uint32_t b = a;
        while (b < hi && memcmp(FE10_WII(b), zero, P)) b += P;
        put32(f, a);
        put32(f, b - a);
        fwrite(FE10_WII(a), 1, b - a, f);
        a = b;
    }
}
bool dump(const std::string& path, const std::string& meta, uint32_t slo, uint32_t shi) {
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    fwrite("FE10DUMP", 1, 8, f);
    put32(f, 1);
    put32(f, (uint32_t)meta.size());
    fwrite(meta.data(), 1, meta.size(), f);
    region(f, FE10_MEM1_LO, FE10_MEM1_HI);
    region(f, FE10_WIDE_LO, FE10_WIDE_HI);
    region(f, FE10_MEM2_LO, FE10_MEM2_HI);
    region(f, slo, shi);
    fclose(f);
    return true;
}
void seed(int s) {
    lbl_804CB5D0.a = (uint16_t)(s * 40503u + 0x1234u);
    lbl_804CB5D0.b = (uint16_t)(s * 9973u + 0x0777u);
    lbl_804CB5D0.c = (uint16_t)(s * 31337u + 0x0BADu);
}
void rngtail(FILE* f) {
    fprintf(f, " | %04x %04x %04x\n", lbl_804CB5D0.a, lbl_804CB5D0.b, lbl_804CB5D0.c);
}

void vtest(const std::string& prefix, int seeds) {
    uint8_t* table = lbl_804CB810;
    if (!table) { fprintf(stderr, "fe10-verify: no unit table\n"); return; }
    VRng saved = lbl_804CB5D0;
    uint8_t* scratch = (uint8_t*)fe10_alloc(kBuSize * kUnits + 0x1000, 0x1000);
    uint32_t slo = fe10_c32(scratch), shi = slo + ((kBuSize * kUnits + 0x1000 + 0xFFF) & ~0xFFFu);
    std::vector<int> ids;
    std::vector<uint8_t*> bus;
    std::string meta = "{\"source\":\"port\",\"endian\":\"little\",\"kind\":\"vtest\",\"units\":[";
    for (uint32_t i = 0; i < kUnits; i++) {
        uint8_t* u = table + i * kUnitSize;
        if (!ld(u + 0xEC) || !ld(u + 0xF0)) continue;   /* person, class */
        uint8_t* bu = scratch + bus.size() * kBuSize;
        memcpy(bu, u, kUnitSize);
        uint32_t real = fe10_c32(u);
        memcpy(bu + 0x3F0, &real, 4);
        char e[64];
        snprintf(e, sizeof e, "%s[%u,%u]", ids.empty() ? "" : ",", i + 1, fe10_c32(bu));
        meta += e;
        ids.push_back((int)i + 1);
        bus.push_back(bu);
    }
    char e[160];
    snprintf(e, sizeof e, "],\"scratch\":[%u,%u],\"seeds\":%d,\"rng\":%u", slo, shi, seeds,
             fe10_c32(&lbl_804CB5D0));
    meta += e + filesJson() + "}";
    if (!dump(prefix + ".fe10dump", meta, slo, shi)) {
        fprintf(stderr, "fe10-verify: cannot write %s.fe10dump\n", prefix.c_str());
        return;
    }
    FILE* f = fopen((prefix + ".txt").c_str(), "w");
    if (!f) return;
    for (int s = 0; s < seeds; s++)
        for (int b = 0; b < 2; b++)
            for (int v = -2; v <= 262; v += (s < 4 ? 1 : 13)) {
                seed(s);
                int r = statGrowthRollCount((short)v, b);
                fprintf(f, "roll %d %d %d -> %d", v, b, s, r);
                rngtail(f);
            }
    for (size_t k = 0; k < bus.size(); k++) {   /* stat getters on the unit copies (read only) */
        for (const Getter& g : kGetters) {
            int v = g.fn(bus[k]);
            v = g.bits == 8 ? (int8_t)v : (int16_t)v;
            fprintf(f, "get %s %d %d 0 -> %d | -\n", g.name, ids[k], g.bits, v);
        }
        for (int e : {1, 9, 10, 30, 50, 100})
            fprintf(f, "get fn_801207B4:%d %d 8 0 -> %d | -\n", e, ids[k], (int8_t)unitAdjustExpGain(bus[k], e));
        for (int i = 0; i < 8; i++)
            fprintf(f, "get fn_80122E8C:%d %d 16 0 -> %d | -\nget fn_80122F14:%d %d 16 0 -> %d | -\n", i, ids[k],
                    (int16_t)unitStatBonusByIndex(bus[k], i), i, ids[k], (int16_t)unitStatRoomToCap(bus[k], i));
    }
    std::vector<uint8_t> keep(kBuSize);
    for (size_t k = 0; k < bus.size(); k++) {
        uint8_t* bu = bus[k];
        memcpy(keep.data(), bu, kBuSize);
        for (int s = 0; s < seeds; s++) {
            for (int which = 0; which < 2; which++) {
                uint8_t d[8] = {0};
                seed(s);
                if (which == 0) levelUpGainsRoll(bu, d); else levelUpGainsApply(bu, d);
                fprintf(f, "%s %d %d ->", which == 0 ? "lv" : "bexp", ids[k], s);
                for (int i = 0; i < 8; i++) fprintf(f, " %d", (int8_t)d[i]);
                rngtail(f);
                memcpy(bu, keep.data(), kBuSize);
            }
            seed(s);
            int r = unitAutoLevelRandomStats(bu);
            fprintf(f, "auto %d %d -> %d", ids[k], s, r);
            for (uint32_t o = 0; o < kBuSize; o++)
                if (bu[o] != keep[o]) fprintf(f, " %x:%02x", o, bu[o]);
            rngtail(f);
            memcpy(bu, keep.data(), kBuSize);
        }
    }
    fclose(f);
    lbl_804CB5D0 = saved;
    fprintf(stderr, "fe10-verify: vtest %s: %zu units, %d seeds\n", prefix.c_str(), bus.size(), seeds);
}
/* whole-window snapshot (MEM1, widened statics, MEM2): battle tests write all over the map and
   unit state, so each call starts from the same memory */
struct Snap {
    std::vector<uint8_t> m1, wide, m2;
    void take() {
        m1.assign((uint8_t*)FE10_WII(FE10_MEM1_LO), (uint8_t*)FE10_WII(FE10_MEM1_HI));
        wide.assign((uint8_t*)FE10_WII(FE10_WIDE_LO), (uint8_t*)FE10_WII(FE10_WIDE_HI));
        m2.assign((uint8_t*)FE10_WII(FE10_MEM2_LO), (uint8_t*)FE10_WII(FE10_MEM2_HI));
    }
    void put() {
        memcpy(FE10_WII(FE10_MEM1_LO), m1.data(), m1.size());
        memcpy(FE10_WII(FE10_WIDE_LO), wide.data(), wide.size());
        memcpy(FE10_WII(FE10_MEM2_LO), m2.data(), m2.size());
    }
    const uint8_t* at(uint32_t a) const {
        if (a >= FE10_WIDE_LO && a < FE10_WIDE_HI) return &wide[a - FE10_WIDE_LO];
        if (a >= FE10_MEM2_LO) return &m2[a - FE10_MEM2_LO];
        return &m1[a - FE10_MEM1_LO];
    }
};
void diffs(FILE* f, const Snap& sn, const char* tag, const void* p, uint32_t n) {
    const uint8_t* now = (const uint8_t*)p;
    const uint8_t* was = sn.at(fe10_c32(p));
    for (uint32_t o = 0; o < n; o++)
        if (now[o] != was[o]) fprintf(f, " %s:%x:%02x", tag, o, now[o]);
}

/* btest PREFIX SEEDS [MAXPAIRS [UNIT]]: (UNIT: only pairs where unit UNIT attacks or defends) unit pairs (army 0 attacker vs another army); the attacker is put
   next to the defender (x-1, or x+1 at the left edge) */
void btest(const std::string& prefix, int seeds, int maxpairs, int only = 0) {
    uint8_t* table = lbl_804CB810;
    if (!table) { fprintf(stderr, "fe10-verify: no unit table\n"); return; }
    struct U { int id; uint8_t* u; int side; };
    std::vector<U> us;
    for (uint32_t i = 0; i < kUnits; i++) {
        uint8_t* u = table + i * kUnitSize;
        if (!ld(u + 0xEC) || !ld(u + 0xF0) || !ld(u + 0xF4)) continue;
        if ((int8_t)u[0x114] <= 0 || (ld(u + 0x10C) & 0x4) || (int8_t)u[0x102] < 0) continue;
        int side = ((uint8_t*)fe10_p32(ld(u + 0xF4)))[8];
        us.push_back({(int)i + 1, u, side});
    }
    std::vector<std::pair<U, U>> pairs;
    for (auto& a : us)
        for (auto& d : us)
            if (a.side == 0 && d.side != 0 && (int)pairs.size() < maxpairs && (!only || a.id == only || d.id == only)) pairs.push_back({a, d});
    for (auto& a : us)   /* enemy phase attacks too */
        for (auto& d : us)
            if (a.side != 0 && d.side == 0 && (int)pairs.size() < 2 * maxpairs && (!only || a.id == only || d.id == only)) pairs.push_back({a, d});
    VRng saved = lbl_804CB5D0;
    Snap sn;
    sn.take();
    std::string meta = "{\"source\":\"port\",\"endian\":\"little\",\"kind\":\"btest\",\"scratch\":[0,0]" + filesJson() + "}";
    if (!dump(prefix + ".fe10dump", meta, 0, 0)) return;
    FILE* f = fopen((prefix + ".txt").c_str(), "w");
    if (!f) return;
    for (auto& pr : pairs) {
        uint8_t* a = pr.first.u;
        uint8_t* d = pr.second.u;
        int ax = (int8_t)d[0x102] > 0 ? d[0x102] - 1 : d[0x102] + 1, ay = d[0x103];
        for (int s = -1; s < seeds; s++) {
            sn.put();
            a[0x102] = (uint8_t)ax;
            a[0x103] = (uint8_t)ay;
            battleInitDuelFromTemplates(lbl_803C8E80, a, d);
            if (s < 0) {
                fprintf(f, "setup %d %d %d %d 0 ->", pr.first.id, pr.second.id, ax, ay);
            } else if (s % 2 == 0) {
                seed(s);
                battleSequenceRunCommand(lbl_803C8E80, 15, 0);
                fprintf(f, "sim %d %d %d %d %d ->", pr.first.id, pr.second.id, ax, ay, s);
            } else {   /* the game's whole attack action (actionExecuteMain case 15): results, EXP, level-up */
                seed(s);
                battleSequenceRunCommand(lbl_803C8E80, 15, 0);
                battleGuardAllyReplay(lbl_803C8E80, 15);
                battleExpAwardForUnit(lbl_803C8E80);
                battleTransformGaugeAdvanceBoth(lbl_803C8E80);
                fprintf(f, "full %d %d %d %d %d ->", pr.first.id, pr.second.id, ax, ay, s);
            }
            diffs(f, sn, "B", lbl_803C8E80, 0x1648);
            diffs(f, sn, "R", lbl_803C8DA0, 0xD0);
            diffs(f, sn, "A", a, kUnitSize);
            diffs(f, sn, "D", d, kUnitSize);
            if (s < 0) fprintf(f, " | -\n"); else rngtail(f);
        }
    }
    fclose(f);
    sn.put();
    lbl_804CB5D0 = saved;
    fprintf(stderr, "fe10-verify: btest %s: %zu pairs, %d seeds\n", prefix.c_str(), pairs.size(), seeds);
}
/* itest PREFIX SEEDS MAXUSERS: every consumable (type 14) and staff (type 11) item, used by
   player units through the game's own path (battle setup with the item, simulation, apply:
   battleInitFromTable / battleInitDuelFromTemplates+equipFlagsCheckAndSet+battleSequenceRunCommand, then battleResultsWriteBack, staves also battleExpAwardForUnit + battleTransformGaugeAdvanceBoth). The user
   and the target (the next player unit) are set to 1 HP first, so heals show. */
void itest(const std::string& prefix, int seeds, int maxusers) {
    uint8_t* table = lbl_804CB810;
    if (!table) return;
    std::vector<int> users;
    for (uint32_t i = 0; i < kUnits; i++) {
        uint8_t* u = table + i * kUnitSize;
        if (!ld(u + 0xEC) || !ld(u + 0xF0) || !ld(u + 0xF4)) continue;
        if ((int8_t)u[0x114] <= 0 || (ld(u + 0x10C) & 0x4)) continue;
        if (((uint8_t*)fe10_p32(ld(u + 0xF4)))[8] != 0) continue;
        users.push_back((int)i + 1);
    }
    if (users.size() < 2) { fprintf(stderr, "fe10-verify: itest: fewer than 2 player units\n"); return; }
    if ((int)users.size() > maxusers) users.resize(maxusers);
    uint8_t* itb = (uint8_t*)fe10_alloc(0x1000, 0x1000);
    uint32_t slo = fe10_c32(itb);
    VRng saved = lbl_804CB5D0;
    Snap sn;
    sn.take();
    char e[200];
    snprintf(e, sizeof e, ",\"item_buf\":%u,\"items\":%u", slo, fe10_c32(itemRecordById(1)));
    std::string meta = std::string("{\"source\":\"port\",\"endian\":\"little\",\"kind\":\"itest\",\"scratch\":[") +
                       std::to_string(slo) + "," + std::to_string(slo + 0x1000) + "]" + e + filesJson() + "}";
    if (!dump(prefix + ".fe10dump", meta, slo, slo + 0x1000)) return;
    FILE* f = fopen((prefix + ".txt").c_str(), "w");
    if (!f) return;
    int n = 0;
    for (size_t k = 0; k < users.size(); k++) {
        int iu = users[k], it = users[(k + 1) % users.size()];
        uint8_t* u = table + (iu - 1) * kUnitSize;
        uint8_t* t = table + (it - 1) * kUnitSize;
        for (int id = 1; id <= lbl_804CB7A0; id++) {
            uint8_t* rec = (uint8_t*)itemRecordById(id);
            int type = (int8_t)rec[0x12];
            if (type != 11 && type != 14) continue;
            for (int s = 0; s < seeds; s++) {
                sn.put();
                memset(itb, 0, 0x28);
                u[0x114] = 1;
                t[0x114] = 1;
                itemSlotClearReturnSelf(itb);
                itemSlotInit(itb, rec);
                seed(s);
                if (type == 11) {
                    battleInitDuelFromTemplates(lbl_803C8E80, u, t);
                    equipFlagsCheckAndSet(lbl_803C8E80, itb);
                    battleSequenceRunCommand(lbl_803C8E80, 0xF, 0);
                } else {
                    battleInitFromTable(lbl_803C8E80, u, itb);
                }
                battleResultsWriteBack(lbl_803C8E80);   /* results back to the units */
                if (type == 11) {
                    battleExpAwardForUnit(lbl_803C8E80);   /* staff EXP, level-up */
                    battleTransformGaugeAdvanceBoth(lbl_803C8E80);
                }
                fprintf(f, "item %d %d %d %d %d ->", iu, it, id, type, s);
                diffs(f, sn, "B", lbl_803C8E80, 0x1648);
                diffs(f, sn, "A", u, kUnitSize);
                diffs(f, sn, "D", t, kUnitSize);
                rngtail(f);
                n++;
            }
        }
    }
    fclose(f);
    sn.put();
    lbl_804CB5D0 = saved;
    fprintf(stderr, "fe10-verify: itest %s: %d uses\n", prefix.c_str(), n);
}

/* ttest PREFIX: turn-start heal (unitTurnStartHealQueue: terrain, Renewal, Cure, Mantle, healing items) for every
   unit on the map at 1 HP; the result entry goes to the cell list lbl_803E7320 */
void ttest(const std::string& prefix) {
    uint8_t* table = lbl_804CB810;
    if (!table) return;
    VRng saved = lbl_804CB5D0;
    Snap sn;
    sn.take();
    std::string meta = "{\"source\":\"port\",\"endian\":\"little\",\"kind\":\"ttest\",\"scratch\":[0,0]" + filesJson() + "}";
    if (!dump(prefix + ".fe10dump", meta, 0, 0)) return;
    FILE* f = fopen((prefix + ".txt").c_str(), "w");
    if (!f) return;
    int n = 0;
    for (uint32_t i = 0; i < kUnits; i++) {
        uint8_t* u = table + i * kUnitSize;
        if (!ld(u + 0xEC) || !ld(u + 0xF0) || !ld(u + 0xF4)) continue;
        if ((int8_t)u[0x102] < 0 || (ld(u + 0x10C) & 0x4)) continue;
        sn.put();
        pairListInit(lbl_803E7320);
        u[0x114] = 1;
        unitTurnStartHealQueue(u);
        fprintf(f, "turn %u 0 ->", i + 1);
        diffs(f, sn, "C", lbl_803E7320, 0x1208);
        diffs(f, sn, "A", u, kUnitSize);
        fprintf(f, " | -\n");
        n++;
        /* the heal applied at the phase start (process script lbl_8037DD88: roundHPStep ->
           battleFieldsResetAll, battleInitFromTableWithUnit(-1), battleActionPrepare, battleHpChangeFirst(heal); roundHpStepWriteBack ->
           battleResultsWriteBack) on a damaged unit, heal = 10% and 20% of max HP */
        int mx = (int16_t)unitEffectiveMaxHp(u);
        for (int hp : {1, mx * 3 / 8, mx - 3}) {
            for (int pct : {10, 20}) {
                if (hp < 1) continue;
                sn.put();
                u[0x114] = (uint8_t)hp;
                int d = mx * pct / 100;
                battleFieldsResetAll(lbl_803C8E80);
                battleInitFromTableWithUnit(lbl_803C8E80, u, -1);
                battleActionPrepare(lbl_803C8E80);
                battleHpChangeFirst(lbl_803C8E80, d);
                battleResultsWriteBack(lbl_803C8E80);
                fprintf(f, "heal %u %d %d 0 ->", i + 1, hp, d);
                diffs(f, sn, "B", lbl_803C8E80, 0x1648);
                diffs(f, sn, "A", u, kUnitSize);
                fprintf(f, " | -\n");
            }
        }
    }
    fclose(f);
    sn.put();
    lbl_804CB5D0 = saved;
    fprintf(stderr, "fe10-verify: ttest %s: %d units\n", prefix.c_str(), n);
}

/* btrace A D: the steps of battleSequenceRunCommand one by one, hit/avoid of both combatants after each */
void btrace(int ia, int id) {
    uint8_t* a = lbl_804CB810 + (ia - 1) * kUnitSize;
    uint8_t* d = lbl_804CB810 + (id - 1) * kUnitSize;
    uint8_t* B = lbl_803C8E80;
    Snap sn;
    sn.take();
    a[0x102] = (int8_t)d[0x102] > 0 ? d[0x102] - 1 : d[0x102] + 1;
    a[0x103] = d[0x103];
    auto pr = [&](const char* w) {
        int16_t v[4];
        memcpy(&v[0], B + 0x44E, 2); memcpy(&v[1], B + 0x450, 2);
        memcpy(&v[2], B + 0x4A0 + 0x44E, 2); memcpy(&v[3], B + 0x4A0 + 0x450, 2);
        fprintf(stderr, "fe10-verify: btrace %-16s a hit %d avo %d | d hit %d avo %d\n", w, v[0], v[1], v[2], v[3]);
    };
    battleInitDuelFromTemplates(B, a, d); pr("setup");
    {
        uint8_t ba[10] = {0}, bd[10] = {0}, ca[10] = {0}, cd[10] = {0};
        int m = lbl_803CAB38[0x92];
        int afa = (int8_t)B[0x118] == -1 ? ((uint8_t*)fe10_p32(ld(B + 0xEC)))[0xE1] : B[0x118];
        int afd = (int8_t)B[0x4A0 + 0x118] == -1 ? ((uint8_t*)fe10_p32(ld(B + 0x4A0 + 0xEC)))[0xE1] : B[0x4A0 + 0x118];
        unitAffinityBonusFill(ba, afa, m); unitAffinityBonusFill(bd, afd, m);
        unitSupportBonusCollect(B, ca, 0); unitSupportBonusCollect(B + 0x4A0, cd, 0);
        fprintf(stderr, "fe10-verify: btrace m %d aff a %d d %d | aff bonus a", m, afa, afd);
        for (int i = 4; i < 10; i++) fprintf(stderr, " %d", (int8_t)ba[i]);
        fprintf(stderr, " d");
        for (int i = 4; i < 10; i++) fprintf(stderr, " %d", (int8_t)bd[i]);
        fprintf(stderr, " | support a");
        for (int i = 4; i < 10; i++) fprintf(stderr, " %d", (int8_t)ca[i]);
        fprintf(stderr, " d");
        for (int i = 4; i < 10; i++) fprintf(stderr, " %d", (int8_t)cd[i]);
        fprintf(stderr, "\n");
    }
    seed(0);
    battleCommandSequencer(B, 15, 0); pr("800275C4");
    {
        Snap s2; s2.take();
        weaponTriangleBonus(B, B, B + 0x4A0); pr(" 8002A8A4");
        battleBowRangeModCompute(B, B, B + 0x4A0); pr(" 8002AFBC");
        battleHeightAdvantageCompute(B, B, B + 0x4A0); pr(" 8002ABE0");
        battleForecastCompute(B, B + 0x4A0); pr(" 8002F220");
        battleForecastCompute(B + 0x4A0, B); pr(" 8002F220 d");
        unitSupportBonusApply(B); unitSupportBonusApply(B + 0x4A0); pr(" 8002FAB0");
        battleStatsAffinityBonusFill(B); battleStatsAffinityBonusFill(B + 0x4A0); pr(" 8002FB78");
        s2.put();
    }
    battleStatsPrepare(B, B, B + 0x4A0, 0); pr("800282A0");
    float ba = unitBiorhythmValue(B); unitBiorhythmBonus(B, ba);
    float bb = unitBiorhythmValue(B + 0x4A0); unitBiorhythmBonus(B + 0x4A0, bb);
    fprintf(stderr, "fe10-verify: btrace bio %f %f\n", ba, bb); pr("bio");
    battleSequenceHookNop(B); battleSequenceHookNop(B + 0x4A0); pr("80030988");
    battleExchangeRun(B); pr("8002B828");
    battleScriptedPairFlagsSet(B); pr("8002C86C");
    battleFacingFlagsCompute(B); battleSceneRecordFill(B); pr("end");
    sn.put();
}
}  // namespace

/* FE10_BHOOK=PREFIX: every real battle simulation (battleSequenceRunCommand entry/exit, rB fn_8002B2AC.cpp)
   writes PREFIX_N.fe10dump (memory at entry) and PREFIX_N.txt ("real A N RNG -> changes | RNG"),
   so ppcdiff.py replays exactly the game's own fights (enemy phase, AI weapon and tile). */
namespace {
struct BHook { Snap sn; VRng rng; std::string pre; void* b; int a, n; bool on; };
BHook* gBH;
int gBHn, gBHdepth;
}
extern "C" void fe10_verify_bhook_enter(void* b, int a, int n) {
    static const char* env = getenv("FE10_BHOOK");
    if (!env || gBHdepth++) return;
    if (!gBH) gBH = new BHook();
    BHook& h = *gBH;
    h.pre = std::string(env) + "_" + std::to_string(gBHn++);
    h.b = b; h.a = a; h.n = n; h.rng = lbl_804CB5D0;
    std::string meta = "{\"source\":\"port\",\"endian\":\"little\",\"kind\":\"real\",\"scratch\":[0,0]" + filesJson() + "}";
    h.on = dump(h.pre + ".fe10dump", meta, 0, 0);
    if (h.on) h.sn.take();
}
extern "C" void fe10_verify_bhook_leave(void) {
    if (!gBH || !gBHdepth || --gBHdepth) return;
    BHook& h = *gBH;
    if (!h.on) return;
    FILE* f = fopen((h.pre + ".txt").c_str(), "w");
    if (!f) return;
    fprintf(f, "real %d %d %04x %04x %04x 0 ->", h.a, h.n, h.rng.a, h.rng.b, h.rng.c);
    diffs(f, h.sn, "B", lbl_803C8E80, 0x1648);
    diffs(f, h.sn, "R", lbl_803C8DA0, 0xD0);
    rngtail(f);
    fclose(f);
    h.on = false;
    std::vector<uint8_t>().swap(h.sn.m1); std::vector<uint8_t>().swap(h.sn.wide); std::vector<uint8_t>().swap(h.sn.m2);
}

extern "C" int fe10_verify_tabledump(const char* path);   /* verify_tables.cpp */

/* 1: handled */
extern "C" int fe10_verify_cmd(const char* op, const char* text) {
    std::string t = text ? text : "";
    if (!strcmp(op, "vtest")) {
        std::string prefix = t;
        int seeds = 200;
        size_t sp = t.find(' ');
        if (sp != std::string::npos) {
            prefix = t.substr(0, sp);
            seeds = atoi(t.c_str() + sp + 1);
        }
        vtest(prefix, seeds);
        return 1;
    }
    if (!strcmp(op, "btest")) {
        char pre[512] = {0};
        int seeds = 20, maxp = 20, only = 0;
        sscanf(t.c_str(), "%511s %d %d %d", pre, &seeds, &maxp, &only);
        btest(pre, seeds, maxp, only);
        return 1;
    }
    if (!strcmp(op, "addskill")) {   /* addskill U SID: the game's own add (skillTableAddByNameIfAbsent) on the unit's list */
        int u = 0;
        char sid[64] = {0};
        sscanf(t.c_str(), "%d %63s", &u, sid);
        skillTableAddByNameIfAbsent(lbl_804CB810 + (u - 1) * kUnitSize + 0x12C, sid, 0, 0);
        return 1;
    }
    if (!strcmp(op, "dlg")) {   /* dlg A B [C [D]]: event commands Dialog2Items/Dialog3Items/Dialog4Items */
        /* arguments are IIDs; the commands get the items' MIID strings (FE10Data, Wii addresses:
           the commands check that the pointers are game memory) */
        char iid[4][64];
        char* k[4] = {0, 0, 0, 0};
        int n = sscanf(t.c_str(), "%63s %63s %63s %63s", iid[0], iid[1], iid[2], iid[3]);
        for (int i = 0; i < n; i++) {
            uint8_t* rec = (uint8_t*)itemRecordByName(iid[i]);
            k[i] = rec ? (char*)fe10_p32(ld(rec + 4)) : 0;
        }
        int r = n == 2 ? scriptDialog2Items(k[0], k[1]) : n == 3 ? scriptDialog3Items(k[0], k[1], k[2])
              : n == 4 ? scriptDialog4Items(k[0], k[1], k[2], k[3]) : -1;
        fprintf(stderr, "fe10-verify: dlg %d items -> %d\n", n, r);
        return 1;
    }
    if (!strcmp(op, "convoyadd")) {   /* convoyadd IID: the game's convoy store (itemListAddItem) of a fresh item */
        char iid[64] = {0};
        sscanf(t.c_str(), "%63s", iid);
        uint8_t* rec = (uint8_t*)itemRecordByName(iid);
        static uint8_t* slot = (uint8_t*)fe10_alloc(0x40, 16);
        if (!rec) { fprintf(stderr, "fe10-verify: convoyadd: no item %s\n", iid); return 1; }
        memset(slot, 0, 0x28);
        itemSlotClearReturnSelf(slot);
        itemSlotInit(slot, rec);
        int r = itemListAddItem(convoyListForCurrentArmy(), slot);
        fprintf(stderr, "fe10-verify: convoyadd %s -> %d, convoy count %d\n", iid, r, itemListFirstEmptySlot(convoyListForCurrentArmy()));
        return 1;
    }
    if (!strcmp(op, "place")) {   /* place U X Y: the game's unit move (unitDropCarriedPartner, as the dispos/event moves) */
        int u = 0, x = 0, y = 0;
        sscanf(t.c_str(), "%d %d %d", &u, &x, &y);
        unitDropCarriedPartner(lbl_804CB810 + (u - 1) * kUnitSize, x, y, 1);
        fprintf(stderr, "fe10-verify: place unit %d at %d,%d\n", u, x, y);
        return 1;
    }
    if (!strcmp(op, "give")) {   /* give U SLOT IID [USES]: inventory slot (0..6) of unit U holds item IID */
        int u = 0, slot = 0, uses = -1;
        char iid[64] = {0};
        sscanf(t.c_str(), "%d %d %63s %d", &u, &slot, iid, &uses);
        uint8_t* un = lbl_804CB810 + (u - 1) * kUnitSize;
        uint8_t* rec = (uint8_t*)itemRecordByName(iid);
        if (!rec) { fprintf(stderr, "fe10-verify: give: no item %s\n", iid); return 1; }
        uint8_t* sl = un + 0x1BC + slot * 0x28;
        memset(sl, 0, 0x28);
        uint32_t w = fe10_c32(rec);
        memcpy(sl, &w, 4);
        sl[4] = uses >= 0 ? (uint8_t)uses : rec[0x1B];
        fprintf(stderr, "fe10-verify: give unit %d slot %d %s uses %d\n", u, slot, iid, sl[4]);
        return 1;
    }
    if (!strcmp(op, "ustat")) {   /* ustat U [LABEL]: level, hp, stats (+0x119 gains), class, items */
        int u = 0;
        char lab[64] = {0};
        sscanf(t.c_str(), "%d %63s", &u, lab);
        uint8_t* un = lbl_804CB810 + (u - 1) * kUnitSize;
        fprintf(stderr, "fe10-verify: ustat %d %s lv %d exp %d hp %d gains", u, lab, (int8_t)un[0xFE], un[0xFF], (int8_t)un[0x114]);
        for (int i = 0; i < 8; i++) fprintf(stderr, " %d", (int8_t)un[0x119 + i]);
        fprintf(stderr, " | b115-118 %d %d %d %d | stat/cap", un[0x115], (int8_t)un[0x116], un[0x117], un[0x118]);
        for (int i = 0; i < 8; i++) fprintf(stderr, " %d/%d", (int16_t)unitStatBonusByIndex(un, i), (int16_t)unitStatRoomToCap(un, i));
        fprintf(stderr, " mov %d con %d", (int8_t)unitMovementClamped(un), (int8_t)unitWeightBase(un));
        fprintf(stderr, " | total %d %d %d %d %d %d %d %d", (int16_t)unitEffectiveMaxHp(un), (int16_t)unitEffectiveStrength(un),
                (int16_t)unitEffectiveMagic(un), (int16_t)unitEffectiveSkill(un), (int16_t)unitEffectiveSpeed(un), (int16_t)unitEffectiveLuck(un),
                (int16_t)unitEffectiveDefense(un), (int16_t)unitEffectiveResistance(un));
        uint8_t* job = (uint8_t*)fe10_p32(ld(un + 0xF0));
        fprintf(stderr, " class %s skills", job ? (const char*)fe10_p32(ld(job)) : "?");
        for (int k = 0; k < 18; k++) {   /* {SkillData record (file form), u8, u8} */
            uint8_t* sk = (uint8_t*)fe10_p32(ld(un + 0x12C + 8 * k));
            if (sk) fprintf(stderr, " %s", (const char*)fe10_p32(fe10_ld32(sk)));
        }
        fprintf(stderr, " items");
        for (int k = 0; k < 7; k++) {
            uint8_t* sl = un + 0x1BC + k * 0x28;
            uint8_t* rec = (uint8_t*)fe10_p32(ld(sl));
            if (rec) fprintf(stderr, " %s:%d", (const char*)fe10_p32(ld(rec)), sl[4]);
        }
        fprintf(stderr, "\n");
        return 1;
    }
    if (!strcmp(op, "itest")) {
        char pre[512] = {0};
        int seeds = 2, maxu = 6;
        sscanf(t.c_str(), "%511s %d %d", pre, &seeds, &maxu);
        itest(pre, seeds, maxu);
        return 1;
    }
    if (!strcmp(op, "ttest")) {
        ttest(t);
        return 1;
    }
    if (!strcmp(op, "btrace")) {
        int a = 1, d = 2;
        sscanf(t.c_str(), "%d %d", &a, &d);
        btrace(a, d);
        return 1;
    }
    if (!strcmp(op, "tabledump")) {
        fe10_verify_tabledump(t.c_str());
        return 1;
    }
    return 0;
}
