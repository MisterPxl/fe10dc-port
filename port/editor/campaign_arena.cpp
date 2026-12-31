#include "fe10/names.h"
// The arenas of a campaign (docs/formats/campaign.md, "Arenas"). Radiant Dawn has none, so the host adds commands for the event
// of the tile. The builder calls them in this order: CampaignArenaEnter, which chooses an opponent and gives the stake,
// CampaignArenaPay, then CampaignArenaFight and CampaignArenaState once for each exchange of blows, and CampaignArenaLeave.
// The fights are those of the map: the game computes them, shows them and writes them back as after the command Attack.
// How an opponent is chosen and made as strong as the visitor comes from the arena of The Blazing Blade.
#include "build.hpp"
#include "campaign_host.hpp"

#include "fe10/endian.h"
#include "fe10/svc_fe.h"
#include "fe10/svc.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

extern "C" {
extern char lbl_803CAB38[];                   // the state of the game
extern uint8_t lbl_803C8E80[];                // the fight: the attacker, the defender 0x4a0 after it
extern uint8_t* lbl_804CB810;                 // the units
void* gameDataCurrentChapterRecord(void* state);
int gameDataMoneyGet(void* state);
void gameDataMoneySet(void* state, int gold);
void* itemRecordByName(char* id);
int unitWeaponRankFor(void* unit, int type);  // the points of its rank with a type of weapon, 0 without
int16_t unitEffectiveMaxHp(void* unit);
int16_t unitEffectiveStrength(void* unit);
int16_t unitEffectiveMagic(void* unit);
int16_t unitEffectiveSkill(void* unit);
int16_t unitEffectiveSpeed(void* unit);
int16_t unitEffectiveLuck(void* unit);
int16_t unitEffectiveDefense(void* unit);
int16_t unitEffectiveResistance(void* unit);
void unitAddStatBonuses(void* unit, int8_t* by); // HP, strength, magic, skill, speed, luck, defense, resistance; within the caps
void unitSetHp(void* unit, int hp);
int randomRangeBelow(int from, int to);       // `to` never comes
void battleInitDuelFromTemplates(void* fight, void* attacker, void* defender);
void equipFlagsCheckAndSet(void* fight, void* slot);     // the attacker uses this item, wherever it comes from
void weaponSlotsSetAndCopy(void* side, void* slot);      // the same for one side
void* itemSlotClearReturnSelf(void* slot);
int itemSlotInit(void* slot, void* item);
void itemSlotDtor(void* slot, int);
void battleSequenceRunCommand(void* fight, int command, int);
void battleExpAwardForUnit(void* fight);
void battleTransformGaugeAdvanceBoth(void* fight);
void eventListEnd(void* log);
void procBattleSeqSpawn(void* parent);        // shows the fight, then writes it back to the units
void* eventParentGet(void);                   // the process that runs events
void* scriptVmGetCurrent(void);               // the script that runs
}

namespace fe10::fe { void set_still_map(bool on); } // fe_units.cpp

namespace fe10::campaign::host {
namespace {
namespace rd = editor::rd;
using std::string;

std::vector<rd::Arena> arenas;
struct Bout { uint8_t *visitor = nullptr, *opponent = nullptr; uint32_t person = 0; int number = 0, stake = 0, range = 1; string lent, held; } bout;

const uint8_t* follow(const void* at) { return static_cast<const uint8_t*>(fe10_p32(*static_cast<const uint32_t*>(at))); } // or null
const char* name_of(const void* unit, int record) {
    const auto* at = follow(static_cast<const uint8_t*>(unit) + record);
    return at ? reinterpret_cast<const char*>(follow(at)) : "";
}
uint8_t* item(const string& id) { return static_cast<uint8_t*>(itemRecordByName(const_cast<char*>(id.c_str()))); }

const rd::Arena* arena_at(const uint8_t* unit) {
    const auto* chapter = static_cast<const char*>(fe10_p32(fe10_ld32(gameDataCurrentChapterRecord(lbl_803CAB38))));
    for (auto& a : arenas) if (a.x == int8_t(unit[0x102]) && a.y == int8_t(unit[0x103]) && a.script == chapter) return &a;
    return nullptr;
}

// The weapon of the arena that a unit fights with: of the type that it knows best.
string lent_to(const rd::Arena& arena, void* unit) {
    string best;
    int points = 0;
    for (auto& id : arena.weapons) {
        const auto* record = item(id);
        uint16_t needed = 0;
        if (!record) continue;
        std::memcpy(&needed, record + 0x18, 2);
        const int rank = unitWeaponRankFor(unit, record[0x12]);
        if (rank > points && rank >= needed) best = id, points = rank;
    }
    return best;
}

// The distance at which both weapons strike, or 0. The nearest one.
int distance(const string& a, const string& b) {
    const auto *one = item(a), *two = item(b);
    const int near = std::max(one[0x20], two[0x20]), far = std::min(one[0x21], two[0x21]);
    return near <= far ? std::max(near, 1) : 0;
}

bool magic(const string& weapon) { const int type = item(weapon)[0x12]; return type >= 6 && type <= 10; } // fire to dark
int power(void* unit, const string& weapon) { return magic(weapon) ? unitEffectiveMagic(unit) : unitEffectiveStrength(unit); }
int guard(void* unit, const string& against) { return magic(against) ? unitEffectiveResistance(unit) : unitEffectiveDefense(unit); }
// How strong a unit is against such a weapon, as in the ROM (0x0802f0e4), without the build.
int strength(void* unit, const string& weapon, const string& against) {
    return 2*(unitEffectiveMaxHp(unit) + power(unit, weapon) + unitEffectiveSkill(unit) + unitEffectiveSpeed(unit) + guard(unit, against)) + unitEffectiveLuck(unit);
}

void change(int hp, int power, int skill, int speed, int luck, int defense, int resistance) {
    int8_t by[]{int8_t(hp), int8_t(magic(bout.held) ? 0 : power), int8_t(magic(bout.held) ? power : 0), int8_t(skill), int8_t(speed), int8_t(luck), int8_t(defense), int8_t(resistance)};
    unitAddStatBonuses(bout.opponent, by);
}

void match() { // 0x0802f428, then 0x0802f2e0
    auto *own = bout.visitor, *other = bout.opponent;
    for (int i = 0; i < 10; ++i) {
        const int a = strength(own, bout.lent, bout.held), b = strength(other, bout.held, bout.lent);
        if (std::abs(a - b)*100/std::max({a, b, 1}) <= 20) break;
        a < b ? change(-1, -1, -1, -1, -1, -1, -1) : change(2, 1, 1, 1, 1, 1, 1);
    }
    for (int i = 0; i < 5; ++i) { // each blow has to take a sixth of the HP
        bool again = false;
        if (power(own, bout.lent) + item(bout.lent)[0x1c] - guard(other, bout.lent) < unitEffectiveMaxHp(other)/6) {
            change(0, 0, 1, 1, 0, magic(bout.lent) ? 0 : -4, magic(bout.lent) ? -4 : 0);
            again = true;
        }
        if (power(other, bout.held) + item(bout.held)[0x1c] - guard(own, bout.held) < unitEffectiveMaxHp(own)/6) {
            change(0, 3, 2, 2, 0, 0, 0);
            again = true;
        }
        if (!again) break;
    }
    unitSetHp(other, unitEffectiveMaxHp(other));
}

const Fe10UnitsService* units() { return reinterpret_cast<const Fe10UnitsService*>(fe10_service_find(FE10_UNITS_SERVICE, 1, 5)); }

// The free tile next to a unit, or the nearest one.
int stand_near(const uint8_t* unit, const string& person, int level) {
    const auto* service = units();
    if (!service) return 0;
    const int x = int8_t(unit[0x102]), y = int8_t(unit[0x103]);
    int number = 0;
    fe::set_still_map(true); // the game waits in the event of the visit
    for (int far = 1; far < 12 && !number; ++far)
        for (int dx = -far; dx <= far && !number; ++dx)
            for (int dy : {far - std::abs(dx), std::abs(dx) - far}) {
                int why = 0;
                if (!number && service->spawn(person.c_str(), nullptr, 1, x + dx, y + dy, level, &number, &why) != FE10_OK) number = 0;
            }
    fe::set_still_map(false);
    return number;
}

int enter(const int* args) {
    bout = {};
    if (!lbl_804CB810 || args[0] < 1 || args[0] > 254) return 0;
    auto* visitor = lbl_804CB810 + (args[0] - 1)*0x3f0;
    const auto* arena = arena_at(visitor);
    if (!arena) return 0;
    bout.visitor = visitor;
    bout.lent = lent_to(*arena, visitor);
    if (bout.lent.empty()) return 0;
    const bool higher = std::find(arena->higher.begin(), arena->higher.end(), name_of(visitor, 0xf0)) != arena->higher.end();
    std::vector<const rd::Arena::Opponent*> left;
    for (auto& o : arena->opponents) if (o.higher == higher) left.push_back(&o);
    if (left.empty()) for (auto& o : arena->opponents) left.push_back(&o);
    while (!left.empty()) {
        const auto at = left.begin() + randomRangeBelow(0, int(left.size()));
        const auto& chosen = **at;
        left.erase(at);
        const int level = std::clamp(visitor[0xfe] + randomRangeBelow(0, 9) - 4, 1, 20);
        bout.number = stand_near(visitor, chosen.person, level);
        if (!bout.number) break;
        bout.opponent = lbl_804CB810 + (bout.number - 1)*0x3f0;
        std::memcpy(&bout.person, bout.opponent + 0xec, 4);
        bout.held = lent_to(*arena, bout.opponent);
        bout.range = bout.held.empty() ? 0 : distance(bout.lent, bout.held);
        if (bout.range) {
            int8_t by[8];
            for (int i = 0; i < 8; ++i) by[i] = int8_t(chosen.growths[size_t(i)]*(level - chosen.level)/100);
            unitAddStatBonuses(bout.opponent, by);
            match();
            bout.stake = std::max(1, 800 + 10*((strength(bout.opponent, bout.held, bout.lent) - strength(visitor, bout.lent, bout.held))/2)); // 0x0802f578
            std::fprintf(stderr, "fe10: campaign: arena: %s level %d with %s against %s level %d with %s, at %d, stake %d G of %d\n", name_of(visitor, 0xec), visitor[0xfe], bout.lent.c_str(),
                         chosen.person.c_str(), level, bout.held.c_str(), bout.range, bout.stake, gameDataMoneyGet(lbl_803CAB38));
            return bout.stake;
        }
        fe::set_still_map(true);
        units()->remove(bout.number);
        fe::set_still_map(false);
        bout.opponent = nullptr;
    }
    std::fprintf(stderr, "fe10: campaign: arena: nobody can fight %s\n", name_of(visitor, 0xec));
    return 0;
}

int stake(const int*) { return bout.stake; }
int prize(const int*) { return 2*bout.stake; }

int pay(const int*) {
    const int gold = gameDataMoneyGet(lbl_803CAB38);
    if (!bout.opponent || gold < bout.stake) return 0;
    gameDataMoneySet(lbl_803CAB38, gold - bout.stake);
    return 1;
}

int fight(const int*) {
    if (!bout.opponent) return 0;
    auto* sides = lbl_803C8E80;
    alignas(8) uint8_t lent[0x28]{}, held[0x28]{};
    battleInitDuelFromTemplates(sides, bout.visitor, bout.opponent);
    std::memcpy(sides + 0x15e8, &bout.range, 4); // whatever is between them
    itemSlotClearReturnSelf(held);
    itemSlotInit(held, item(bout.held));
    weaponSlotsSetAndCopy(sides + 0x4a0, held);
    itemSlotClearReturnSelf(lent);
    itemSlotInit(lent, item(bout.lent));
    equipFlagsCheckAndSet(sides, lent);
    battleSequenceRunCommand(sides, 0xf, 0);
    if (int8_t(sides[0x4a0 + 0x114]) <= 0) battleExpAwardForUnit(sides); // once, as for one long fight
    battleTransformGaugeAdvanceBoth(sides);
    eventListEnd(sides + 0xde0);
    itemSlotDtor(lent, -1);
    itemSlotDtor(held, -1);
    procBattleSeqSpawn(eventParentGet());
    static_cast<uint8_t*>(scriptVmGetCurrent())[0x1c] = 1; // the script waits for it, as after NetuzoBattle
    return 1;
}

bool there() {
    uint32_t person = 0;
    if (bout.opponent) std::memcpy(&person, bout.opponent + 0xec, 4);
    return bout.opponent && person == bout.person && int8_t(bout.opponent[0x114]) > 0;
}

int state(const int*) { // 0: both stand, 1: won, 2: lost
    const int now = !bout.visitor || int8_t(bout.visitor[0x114]) <= 0 ? 2 : there() ? 0 : 1;
    std::fprintf(stderr, "fe10: campaign: arena: %d HP against %d%s\n", bout.visitor ? int8_t(bout.visitor[0x114]) : 0, there() ? int8_t(bout.opponent[0x114]) : 0,
                 now == 1 ? ", won" : now ? ", lost" : "");
    return now;
}

int leave(const int*) {
    if (there()) {
        fe::set_still_map(true);
        units()->remove(bout.number);
        fe::set_still_map(false);
    }
    std::fprintf(stderr, "fe10: campaign: arena left, %d G\n", gameDataMoneyGet(lbl_803CAB38));
    bout = {};
    return 1;
}
} // namespace

const std::vector<Command>& arena_commands() {
    static const std::vector<Command> all{{"CampaignArenaEnter", 1, enter}, {"CampaignArenaPay", 0, pay}, {"CampaignArenaFight", 0, fight},
                                          {"CampaignArenaState", 0, state}, {"CampaignArenaStake", 0, stake}, {"CampaignArenaPrize", 0, prize}, {"CampaignArenaLeave", 0, leave}};
    return all;
}

void share_arenas(const std::vector<rd::Arena>& list) { arenas = list; }

// Whether a unit can fight in the arena it stands on: 1 or 0, and -1 where there is none.
int arena_takes(void* unit) {
    const auto* arena = arena_at(static_cast<const uint8_t*>(unit));
    return arena ? !lent_to(*arena, unit).empty() : -1;
}

} // namespace fe10::campaign::host
