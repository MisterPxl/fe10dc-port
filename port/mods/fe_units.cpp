// fe10.units: the unit array (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"
#include "fe_units_logic.hpp"
#include "fe10/names.h"
#include "fe10/rewind.h"


// Game code and data used by the 1.4 functions (lot B1, docs/port/SCRIPTING.md "fe10.units").
// Declared here rather than in fe_common.hpp: other lots declare some of the same symbols.
extern "C" {
extern uint32_t lbl_804CB7A8; // skill count (rP gameDatabaseLoad)
extern uint8_t* lbl_804CB7AC; // skills, 0x2C bytes each, file form (big-endian pointers)
extern uint8_t* lbl_804CB808; // RelianceParam: +0..+2 the C/B/A point thresholds (unitSupportRankAt)
extern uint8_t lbl_803D9A58[]; // process pool: 0x100 x 0xB0, script address at +0, cursor at +4
extern uint32_t lbl_804CB700;  // map flags; 0x400 = a move range is shown
extern uint8_t lbl_804181AC[]; // talk state; +0 its process (0 = no conversation)
extern uint8_t* lbl_804CB618;  // state of a tutorial demonstration map (non-null while one runs)
void* itemSlotClearReturnSelf(void* inv);             // Inv constructor (clears)
int itemSlotInitByName(void* inv, const char* iid); // Inv = item by IID with its maximum uses
void* itemSlotDtor(void* inv, int del);    // Inv destructor (clears; frees when del > 0)
int unitAddItemAndEquip(void* unit, void* inv);   // add a copy to the first free slot, auto-equip
void unitRemoveItemSlot(void* unit, int8_t slot); // clear a slot, compact the inventory
void unitEquipItem(void* unit, int slot);   // equip a weapon (unitEquipWeapon) or an accessory (unitEquipStaff)
int unitCanUseItem(void* unit, void* item);  // the unit can use the item (ranks, skills, classes)
int8_t unitEquippedWeaponIndex(void* unit);          // slot index of the equipped weapon, -1 = none
uint32_t unitSkillCapacityMax(void* unit);         // skill capacity
int skillTableCapacityUsed(void* list);              // capacity used by a skill list
uint8_t skillTableCountRestricted(void* list);          // skills with +0x1F set
void skillTableAddRecord(void* list, void* skill, uint8_t kind, uint8_t flags); // add (no free-slot check)
void skillTableRemoveKey(void* list, void* skill); // remove
void skillTableCompact(void* list);              // sort the list
int unitSupportRankAt(void* unit, int index);    // support level from points
}

// Game code used by the 1.5 functions (lot B2: move, spawn, remove; docs/port/SERVICES.md
// "Move, spawn and remove").
extern "C" {
extern uint8_t* lbl_804CB814;  // side lists: 11 x 0xC {head, tail (Wii addresses), index}; 4 = free pool
void* sceneryRootGet(void);                       // the map model, NULL without a map
void unitSetTilePosition(void* u, int8_t x, int8_t y); // set x, y (and the rescued partner's); no map layer
void mapUnitsAndFogRefresh(void* map);                   // rebuild the unit, fog and danger layers from all units
void unitsRefreshMapPositionsActiveArmies(void);                        // place the map objects of sides 0..3 (unitMapPositionRefresh each)
int fogBufferRebuild(void);                         // redraw the fog texture from layer 2 (no-op without fog)
int unitIsScriptMovable(void* u);                      // the unit is on a map side (0..3) and not hidden/dead
void* unitFindAtTile(int x, int y);               // unit on a tile, sides 0..3, hidden units included
void mapMoveCostGridBuildForUnit(void* map, void* u);          // cost table Map +0x15294 for the unit's job
void mapMoveCostGridBuildForClass(void* map, const void* job);  // the same for a job record (its own skills)
void* unitFindByPersonName(const char* pid);            // the unit of a person (name registry), any side
void* residentSymbolFind(const char* name);           // the game's name registry
void disposRecordClear(void* rec);                   // clear a dispos record (0x68 bytes)
void unitMoveToStateList(void* u, uint32_t side);      // move a unit to the end of a side list
void unitInitFromSpawnRecord(void* u, void* rec);          // unit constructor from a dispos record
void unitMapPositionRefresh(void* u);                     // place the unit's map object at its tile
void unitModelSetAlpha(void* u, int alpha);          // map object alpha
void unitSetAiFromSpawnRecord(void* u, void* rec);          // AI sequences of a dispos record
void unitModelStart(void* u, int k);              // create the unit's map object (model)
int unitTurnByDirection(void* u, int dir, void* a, void* b, void* c); // map object facing and idle animation
int unitLeaveField(void* u);                      // take a unit off the map (UnitEscape)
}

namespace fe10::fe {
namespace {
struct UNum {
    const char* name;
    int off;
    Kind kind;
};
const UNum unitNums[] = {
    {"level", 0xFE, U8},     {"exp", 0xFF, U8},        {"x", 0x102, S8},        {"y", 0x103, S8},
    {"flags_hi", 0x108, U32}, {"flags_lo", 0x10C, U32}, {"hp", 0x114, S8},       {"gain_hp", 0x119, S8},
    {"gain_str", 0x11A, S8}, {"gain_mag", 0x11B, S8},  {"gain_skl", 0x11C, S8}, {"gain_spd", 0x11D, S8},
    {"gain_lck", 0x11E, S8}, {"gain_def", 0x11F, S8},  {"gain_res", 0x120, S8},
};
const char* const unitNumNames[] = {"side", "level", "exp", "x", "y", "flags_hi", "flags_lo", "hp", "gain_hp",
                                    "gain_str", "gain_mag", "gain_skl", "gain_spd", "gain_lck", "gain_def",
                                    "gain_res", nullptr};
const char* const unitStrNames[] = {"pid", "jid", nullptr};

int units_count(void) { return unitCount; }
const char* const* units_fields(void) { return unitNumNames; }
const char* const* units_string_fields(void) { return unitStrNames; }

Fe10Result units_number(int n, const char* field, double* out) {
    if (!field || !out) return FE10_INVALID_ARGUMENT;
    if (!strcmp(field, "side")) {
        const uint8_t* u = unit_rec(n);
        if (!u) return FE10_NOT_FOUND;
        const uint32_t team = u32at(u + 0xF4);
        *out = room_at(team) >= 9 ? static_cast<int8_t>(*(reinterpret_cast<const uint8_t*>(fe10_win + team) + 8)) : -1;
        return FE10_OK;
    }
    for (const UNum& f : unitNums) {
        if (strcmp(f.name, field)) continue;
        const uint8_t* u = unit_rec(n);
        if (!u) return FE10_NOT_FOUND;
        const uint8_t* p = u + f.off;
        if (f.kind == U8) *out = p[0];
        else if (f.kind == S8) *out = static_cast<int8_t>(p[0]);
        else *out = u32at(p);
        return FE10_OK;
    }
    return FE10_INVALID_ARGUMENT;
}

Fe10Result units_string(int n, const char* field, const char** out) {
    if (!field || !out) return FE10_INVALID_ARGUMENT;
    const bool pid = !strcmp(field, "pid");
    if (!pid && strcmp(field, "jid")) return FE10_INVALID_ARGUMENT;
    const uint8_t* u = unit_rec(n);
    if (!u) return FE10_NOT_FOUND;
    const char* text = pid ? id_of(FE10_DATA_PERSON, u32at(u + 0xEC)) : id_of(FE10_DATA_JOB, u32at(u + 0xF0));
    if (!text) return FE10_NOT_FOUND;
    *out = text;
    return FE10_OK;
}

Fe10Result units_item(int n, int slot, Fe10UnitItem* out) {
    if (!out || slot < 1 || slot > invSlots) return FE10_INVALID_ARGUMENT;
    const uint8_t* u = unit_rec(n);
    if (!u) return FE10_NOT_FOUND;
    const uint8_t* s = u + invOff + (slot - 1) * invSize;
    const char* iid = id_of(FE10_DATA_ITEM, u32at(s));
    if (!iid) return FE10_NOT_FOUND; // empty slot, or not an item of the table
    out->iid = iid;
    out->uses = s[4];
    out->flags = s[5];
    return FE10_OK;
}

int gain_offset(const char* stat) { // gain_hp .. gain_res are s8 at +0x119..
    static const char* const names[8] = {"hp", "str", "mag", "skl", "spd", "lck", "def", "res"};
    for (int i = 0; i < 8; i++)
        if (!strcmp(stat, names[i])) return 0x119 + i;
    return -1;
}

// The two writes host code does for test setups (bot.cpp sethp / setexp): one byte, nothing else.
Fe10Result units_set(int n, const char* field, double value) {
    if (!field) return FE10_INVALID_ARGUMENT;
    int off, min = 0, max;
    if (!strcmp(field, "hp")) off = 0x114, max = 127;
    else if (!strcmp(field, "exp")) off = 0xFF, max = 99;
    else if (!strncmp(field, "gain_", 5) && (off = gain_offset(field + 5)) >= 0) min = -128, max = 127;
    else return FE10_INVALID_ARGUMENT;
    if (!(value >= min && value <= max) || value != static_cast<int>(value)) return FE10_INVALID_ARGUMENT;
    const uint8_t* u = unit_rec(n);
    if (!u) return FE10_INVALID_ARGUMENT;
    const_cast<uint8_t*>(u)[off] = static_cast<uint8_t>(static_cast<int>(value));
    return FE10_OK;
}

Fe10Result units_set_item_uses(int n, int slot, double uses) {
    if (slot < 1 || slot > invSlots || !(uses >= 0 && uses <= 255) || uses != static_cast<int>(uses))
        return FE10_INVALID_ARGUMENT;
    const uint8_t* u = unit_rec(n);
    if (!u) return FE10_INVALID_ARGUMENT;
    uint8_t* s = const_cast<uint8_t*>(u) + invOff + (slot - 1) * invSize;
    if (!id_of(FE10_DATA_ITEM, u32at(s))) return FE10_INVALID_ARGUMENT; // empty slot
    s[4] = static_cast<uint8_t>(static_cast<int>(uses));
    return FE10_OK;
}

// The game's own stat getters. They dereference the person, job and inventory records, so
// both must be records of the tables before any is called.
Fe10Result units_stats(int n, int out[FE10_UNIT_STAT_COUNT]) {
    if (!out) return FE10_INVALID_ARGUMENT;
    const uint8_t* u = unit_rec(n);
    if (!u || !id_of(FE10_DATA_PERSON, u32at(u + 0xEC)) || !id_of(FE10_DATA_JOB, u32at(u + 0xF0)))
        return FE10_NOT_FOUND;
    void* unit = const_cast<uint8_t*>(u);
    out[FE10_UNIT_STAT_HP_MAX] = unitEffectiveMaxHp(unit);
    out[FE10_UNIT_STAT_STR] = unitEffectiveStrength(unit);
    out[FE10_UNIT_STAT_MAG] = unitEffectiveMagic(unit);
    out[FE10_UNIT_STAT_SKL] = unitEffectiveSkill(unit);
    out[FE10_UNIT_STAT_SPD] = unitEffectiveSpeed(unit);
    out[FE10_UNIT_STAT_LCK] = unitEffectiveLuck(unit);
    out[FE10_UNIT_STAT_DEF] = unitEffectiveDefense(unit);
    out[FE10_UNIT_STAT_RES] = unitEffectiveResistance(unit);
    out[FE10_UNIT_STAT_MOV] = unitEffectiveMovement(unit);
    out[FE10_UNIT_STAT_CON] = unitWeightBase(unit);
    return FE10_OK;
}

/* ---------------------------------------------------------------- 1.4: items, skills, supports */
namespace ul = units_logic;
constexpr int skillOff = 0x12C, skillSize = 0x2C, supOff = 0x300;
constexpr uint8_t equippedBit = 0x80; // Inv +5, `equipped` of rH unit.h (top bit on the Wii)

inline uint32_t be32at(const uint8_t* p) {
    return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}

// A unit the game's functions may be given: an occupied slot whose person and job are records
// of the tables (they dereference both).
uint8_t* game_unit(int n) {
    const uint8_t* u = unit_rec(n);
    if (!u || !id_of(FE10_DATA_PERSON, u32at(u + 0xEC)) || !id_of(FE10_DATA_JOB, u32at(u + 0xF0))) return nullptr;
    return const_cast<uint8_t*>(u);
}

// The rule of rewind.cpp (blockReason): the player phase waits on its free map cursor
// (E_BMapPlph after the yield of label 1), with no move range, conversation, tutorial
// demonstration, battle, map menu, move-limit view, command plate or second main sequence.
const uint8_t* proc_find(uint32_t script) {
    for (int i = 0; i < 0x100; i++) {
        const uint8_t* p = lbl_803D9A58 + i * 0xB0;
        if (u32at(p) == script) return p;
    }
    return nullptr;
}
bool still = false; // see set_still_map
bool free_cursor() {
    if (still) return true;
    if (fe10_rewind_viewing()) return false; // the map shows another moment (rewind window)
    if (lbl_803CAB38[0x11] != 0) return false;
    const uint8_t* p = proc_find(0x8037DB60); // E_BMapPlph
    if (!p || u32at(p + 4) - u32at(p) != 0x2C) return false;
    if ((lbl_804CB700 & 0x400) || u32at(lbl_804181AC) || lbl_804CB618) return false;
    static const uint32_t busy[] = {0x8037AF80, 0x8037A1E8, 0x803863E8, 0x80379448, 0x8038224C};
    for (uint32_t b : busy)
        if (proc_find(b)) return false;
    return true;
}

// The item record of an IID, or null (compares the ID field, as fe10.data find does).
const uint8_t* item_rec(const char* iid) {
    const int i = gData.find(FE10_DATA_ITEM, iid);
    Table* t = build(FE10_DATA_ITEM);
    return i > 0 && t ? record(live(FE10_DATA_ITEM), *t, i) : nullptr;
}

// The skill record a slot word or a pointer points at (record boundary of the skill array), or null.
const uint8_t* skill_at(uint32_t wii) {
    if (!lbl_804CB7AC || !lbl_804CB7A8 || lbl_804CB7A8 > 0x1000 || !wii) return nullptr;
    const uintptr_t a = fe10_win + wii, b = reinterpret_cast<uintptr_t>(lbl_804CB7AC);
    if (a < b || a >= b + size_t(lbl_804CB7A8) * skillSize || (a - b) % skillSize) return nullptr;
    return reinterpret_cast<const uint8_t*>(a);
}
const char* skill_id(const uint8_t* s) { return text_at(be32at(s)); }
const uint8_t* skill_rec(const char* sid) {
    if (!sid || !lbl_804CB7AC || lbl_804CB7A8 > 0x1000) return nullptr;
    const size_t length = strlen(sid);
    if (length < 1 || length > 64) return nullptr;
    for (uint32_t i = 0; i < lbl_804CB7A8; i++) {
        const uint8_t* s = lbl_804CB7AC + size_t(i) * skillSize;
        const char* id = skill_id(s);
        if (id && !strcmp(id, sid)) return s;
    }
    return nullptr;
}
// Every non-empty slot of the unit's list points at a skill record (the game's list functions
// dereference them all).
bool skills_valid(const uint8_t* u) {
    for (int k = 0; k < ul::skillSlots; k++) {
        const uint32_t w = u32at(u + skillOff + 8 * k);
        if (w && !skill_at(w)) return false;
    }
    return true;
}
bool has_skill(const uint8_t* u, const uint8_t* s) {
    for (int k = 0; k < ul::skillSlots; k++)
        if (skill_at(u32at(u + skillOff + 8 * k)) == s) return true;
    return false;
}

Fe10Result units_give_item(int n, const char* iid, int uses, int* slot) {
    if (!iid || !ul::give_uses_ok(uses)) return FE10_INVALID_ARGUMENT;
    uint8_t* u = game_unit(n);
    const uint8_t* rec = item_rec(iid);
    if (!u || !rec) return FE10_INVALID_ARGUMENT;
    int empty = -1;
    for (int k = 0; k < ul::invSlots && empty < 0; k++)
        if (!u32at(u + invOff + k * invSize)) empty = k;
    if (empty < 0) return FE10_ERROR;
    if (!free_cursor()) return FE10_UNAVAILABLE;
    // The record's own ID text: the game resolves it through its name registry (itemRecordByName).
    const char* id = text_at(u32at(rec));
    alignas(8) uint8_t t[invSize];
    itemSlotClearReturnSelf(t);
    if (!id || !itemSlotInitByName(t, id) || fe10_win + u32at(t) != reinterpret_cast<uintptr_t>(rec)) {
        itemSlotDtor(t, -1);
        return FE10_INVALID_ARGUMENT;
    }
    if (uses >= 0) t[4] = static_cast<uint8_t>(uses);
    const int added = unitAddItemAndEquip(u, t);
    itemSlotDtor(t, -1);
    if (!added) return FE10_ERROR;
    if (slot) *slot = empty + 1;
    return FE10_OK;
}

Fe10Result units_take_item(int n, int slot) {
    if (slot < 1 || slot > ul::invSlots) return FE10_INVALID_ARGUMENT;
    uint8_t* u = game_unit(n);
    if (!u || !id_of(FE10_DATA_ITEM, u32at(u + invOff + (slot - 1) * invSize))) return FE10_INVALID_ARGUMENT;
    if (!free_cursor()) return FE10_UNAVAILABLE;
    unitRemoveItemSlot(u, static_cast<int8_t>(slot - 1));
    return FE10_OK;
}

Fe10Result units_equip(int n, int slot, int* now) {
    if (slot < 1 || slot > ul::invSlots) return FE10_INVALID_ARGUMENT;
    uint8_t* u = game_unit(n);
    if (!u) return FE10_INVALID_ARGUMENT;
    uint8_t* s = u + invOff + (slot - 1) * invSize;
    if (!id_of(FE10_DATA_ITEM, u32at(s))) return FE10_INVALID_ARGUMENT;
    uint8_t* item = reinterpret_cast<uint8_t*>(fe10_win + u32at(s));
    const ul::EquipKind kind = ul::equip_kind(u32at(item + 0x3C));
    if (kind == ul::NotEquippable) return FE10_INVALID_ARGUMENT;
    if (!free_cursor()) return FE10_UNAVAILABLE;
    // unitEquipWeapon with an index unequips every weapon before its own check: check first.
    if (!unitCanUseItem(u, item)) return FE10_ERROR;
    unitEquipItem(u, slot - 1);
    // A weapon is moved to the first slot (unitMoveItemToFront); an accessory stays where it was.
    const int at = kind == ul::Weapon ? unitEquippedWeaponIndex(u) + 1 : slot;
    if (at < 1 || at > ul::invSlots) return FE10_ERROR;
    const uint8_t* e = u + invOff + (at - 1) * invSize;
    if (fe10_win + u32at(e) != reinterpret_cast<uintptr_t>(item) || !(e[5] & equippedBit)) return FE10_ERROR;
    if (now) *now = at;
    return FE10_OK;
}

Fe10Result units_skill(int n, int slot, Fe10UnitSkill* out) {
    if (!out || slot < 1 || slot > ul::skillSlots) return FE10_INVALID_ARGUMENT;
    const uint8_t* u = unit_rec(n);
    if (!u) return FE10_NOT_FOUND;
    const uint8_t* e = u + skillOff + 8 * (slot - 1);
    const uint8_t* s = skill_at(u32at(e));
    const char* sid = s ? skill_id(s) : nullptr;
    if (!sid) return FE10_NOT_FOUND;
    out->sid = sid;
    out->kind = e[4];
    out->flags = e[5];
    out->capacity = s[0x1E];
    out->visible = s[0x1F];
    return FE10_OK;
}

Fe10Result units_skill_capacity(int n, int* capacity, int* used) {
    if (!capacity || !used) return FE10_INVALID_ARGUMENT;
    uint8_t* u = game_unit(n);
    if (!u || !skills_valid(u)) return FE10_NOT_FOUND;
    *capacity = static_cast<int>(unitSkillCapacityMax(u));
    *used = skillTableCapacityUsed(u + skillOff);
    return FE10_OK;
}

Fe10Result units_add_skill(int n, const char* sid, int* reason) {
    int why = ul::Added;
    if (reason) *reason = why;
    uint8_t* u = game_unit(n);
    const uint8_t* s = skill_rec(sid);
    if (!u || !s || !skills_valid(u)) return FE10_INVALID_ARGUMENT;
    bool freeSlot = false;
    for (int k = 0; k < ul::skillSlots && !freeSlot; k++) freeSlot = !u32at(u + skillOff + 8 * k);
    why = ul::add_skill_check(has_skill(u, s), freeSlot, skillTableCountRestricted(u + skillOff), s[0x1F] != 0,
                              skillTableCapacityUsed(u + skillOff), static_cast<int>(unitSkillCapacityMax(u)), s[0x1E]);
    if (why != ul::Added) {
        if (reason) *reason = why;
        return FE10_ERROR;
    }
    if (!free_cursor()) return FE10_UNAVAILABLE;
    skillTableAddRecord(u + skillOff, const_cast<uint8_t*>(s), 2, 0);
    skillTableCompact(u + skillOff);
    return has_skill(u, s) ? FE10_OK : FE10_ERROR;
}

Fe10Result units_remove_skill(int n, const char* sid) {
    uint8_t* u = game_unit(n);
    const uint8_t* s = skill_rec(sid);
    if (!u || !s || !skills_valid(u)) return FE10_INVALID_ARGUMENT;
    if (!has_skill(u, s)) return FE10_NOT_FOUND;
    if (!free_cursor()) return FE10_UNAVAILABLE;
    skillTableRemoveKey(u + skillOff, const_cast<uint8_t*>(s));
    skillTableCompact(u + skillOff);
    return has_skill(u, s) ? FE10_ERROR : FE10_OK;
}

// The person's RelianceData record (person +0xDC, file form: big-endian), if it is readable.
const uint8_t* reliance(const uint8_t* u, int* count) {
    const uint32_t person = u32at(u + 0xEC);
    if (!id_of(FE10_DATA_PERSON, person)) return nullptr;
    const uint32_t d = u32at(reinterpret_cast<const uint8_t*>(fe10_win + person) + 0xDC);
    if (!d || room_at(d) < 8) {
        if (count) *count = 0;
        return nullptr;
    }
    const uint8_t* r = reinterpret_cast<const uint8_t*>(fe10_win + d);
    const int c = ul::support_count(be32at(r + 4));
    if (room_at(d) < 8u + 8u * c) return nullptr;
    if (count) *count = c;
    return r;
}

int units_support_count(int n) {
    const uint8_t* u = unit_rec(n);
    if (!u || !id_of(FE10_DATA_PERSON, u32at(u + 0xEC))) return -1;
    int c = 0;
    reliance(u, &c);
    return c;
}

Fe10Result units_support(int n, int index, Fe10UnitSupport* out) {
    if (!out || index < 1 || index > ul::supportMax) return FE10_INVALID_ARGUMENT;
    uint8_t* u = game_unit(n);
    if (!u) return FE10_NOT_FOUND;
    int c = 0;
    const uint8_t* r = reliance(u, &c);
    if (!r || index > c) return FE10_NOT_FOUND;
    out->pid = id_of(FE10_DATA_PERSON, be32at(r + 8 + 8 * (index - 1)));
    out->points = u[supOff + index - 1];
    out->level = lbl_804CB808 ? unitSupportRankAt(u, index - 1) : -1;
    return FE10_OK;
}

Fe10Result units_set_support_points(int n, int index, double points) {
    if (index < 1 || index > ul::supportMax || !ul::whole_in(points, 0, 255)) return FE10_INVALID_ARGUMENT;
    uint8_t* u = game_unit(n);
    int c = 0;
    if (!u || !reliance(u, &c) || index > c) return FE10_INVALID_ARGUMENT;
    u[supOff + index - 1] = static_cast<uint8_t>(static_cast<int>(points));
    return FE10_OK;
}

/* ---------------------------------------------------------------- 1.5: move, spawn, remove */
constexpr int recSize = 0x68; // dispos record in memory (spawnRecordRead, disposRecordClear clears it)

bool map_loaded() {
    int w, h;
    map_size(&w, &h);
    return w > 0 && sceneryRootGet();
}
int unit_number(const void* u) { // 1..254, or 0 for a pointer outside the unit array
    const uintptr_t a = reinterpret_cast<uintptr_t>(u), b = reinterpret_cast<uintptr_t>(lbl_804CB810);
    if (!u || !lbl_804CB810 || a < b || a >= b + size_t(unitCount) * unitSize || (a - b) % unitSize) return 0;
    return static_cast<int>((a - b) / unitSize) + 1;
}
int side_of(const uint8_t* u) {
    const uint32_t team = u32at(u + 0xF4);
    return room_at(team) >= 9 ? static_cast<int8_t>(*(reinterpret_cast<const uint8_t*>(fe10_win + team) + 8)) : -1;
}

// The tile is in the playable rectangle the game computed from the map model (Map +8..+0xB).
bool inside(int x, int y) {
    const int8_t* b = reinterpret_cast<const int8_t*>(lbl_803EC898 + 8);
    return ul::in_area(x, y, b[0], b[1], b[2], b[3]);
}

// The movement cost of tile x, y for unit u, or for a job record when u is null (as
// UnitGetMoveCost scriptUnitGetMoveCost: mapMoveCostGridBuildForUnit / mapMoveCostGridBuildForClass fill the cost table Map +0x15294 per
// terrain id). The table and the two skill bytes they also write (+0x2623D, +0x2623E) are put
// back afterwards.
int tile_cost(void* u, const void* job, int x, int y) {
    const int t = map_terrain(x, y);
    if (t < 0 || t >= 0xC7) return 0x7FFF;
    uint8_t* map = lbl_803EC898;
    uint8_t saved[0xC7 * 2], b3d = map[0x2623D], b3e = map[0x2623E];
    memcpy(saved, map + 0x15294, sizeof saved);
    if (u) mapMoveCostGridBuildForUnit(map, u);
    else mapMoveCostGridBuildForClass(map, job);
    uint16_t c;
    memcpy(&c, map + 0x15294 + 2 * t, 2);
    memcpy(map + 0x15294, saved, sizeof saved);
    map[0x2623D] = b3d;
    map[0x2623E] = b3e;
    return c;
}

// The refresh the game does after it places units (instant dispos disposLoadByName, UnitSetPos and the
// option process end muEventInstLateUpdate).
void refresh_map() {
    mapUnitsAndFogRefresh(lbl_803EC898);
    unitsRefreshMapPositionsActiveArmies();
    fogBufferRebuild();
}

Fe10Result units_move(int n, int x, int y, int* reason) {
    if (reason) *reason = ul::Moved;
    uint8_t* u = game_unit(n);
    if (!u || !map_loaded() || map_cell(0, x, y) < 0) return FE10_INVALID_ARGUMENT;
    if (!unitIsScriptMovable(u) || !ul::map_side(side_of(u))) return FE10_INVALID_ARGUMENT;
    if (u32at(u + 0xF8)) return FE10_INVALID_ARGUMENT; // rescuing or rescued: not handled
    if (!free_cursor()) return FE10_UNAVAILABLE;
    const bool same = static_cast<int8_t>(u[0x102]) == x && static_cast<int8_t>(u[0x103]) == y;
    const int why = ul::move_check(n, inside(x, y), same, unit_number(unitFindAtTile(x, y)), tile_cost(u, nullptr, x, y));
    if (why != ul::Moved) {
        if (reason) *reason = why;
        return FE10_ERROR;
    }
    unitSetTilePosition(u, static_cast<int8_t>(x), static_cast<int8_t>(y));
    refresh_map();
    return static_cast<int8_t>(u[0x102]) == x && static_cast<int8_t>(u[0x103]) == y ? FE10_OK : FE10_ERROR;
}

// AI sequence names (dispos record +0x44..+0x54: attack, move, heal, move type, retreat), copied
// once into game memory: the record holds 32-bit window addresses and unitSetAiFromSpawnRecord resolves them
// through the name registry. Enemy and other sides: those of the prologue's bandits
// (bmap0101_teki, dispos.py); player and allies: those of the prologue's player units.
const char* const aiFoe[5] = {"SEQ_ALLUNITATTACK100", "SEQ_NEARESTUNITMOVE", "SEQ_NORMALHEAL", "MTYPE_NORMAL",
                              "SEQ_NOMOVE"};
const char* const aiOwn[5] = {"SEQ_NOATTACK", "SEQ_NOMOVE", "SEQ_NOHEAL", "MTYPE_NORMAL", "SEQ_NOMOVE"};
uint32_t ai_names[2][5];   // window offsets (fe10_alloc memory: host-only range, not MEM1/MEM2)
const char* ai_text[2][5]; // the same strings as host pointers
bool ai_ready() {
    if (ai_names[0][0]) return true;
    char* pool = static_cast<char*>(fe10_alloc(256, 8));
    if (!pool) return false;
    size_t at = 0;
    for (int k = 0; k < 2; k++)
        for (int i = 0; i < 5; i++) {
            const char* s = (k ? aiOwn : aiFoe)[i];
            const size_t len = strlen(s) + 1;
            memcpy(pool + at, s, len);
            ai_names[k][i] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pool + at) - fe10_win);
            ai_text[k][i] = pool + at;
            at += len;
        }
    return true;
}

Fe10Result units_spawn(const char* pid, const char* jid, int side, int x, int y, int level, int* unit, int* reason) {
    if (unit) *unit = 0;
    if (reason) *reason = ul::Moved;
    if (!pid || !ul::map_side(side) || !ul::spawn_level_ok(level)) return FE10_INVALID_ARGUMENT;
    if (!map_loaded() || map_cell(0, x, y) < 0) return FE10_INVALID_ARGUMENT;
    // The records' own ID texts (game memory): the constructor resolves them with the registry.
    const int pi = gData.find(FE10_DATA_PERSON, pid);
    Table* pt = build(FE10_DATA_PERSON);
    const uint8_t* prec = pi > 0 && pt ? record(live(FE10_DATA_PERSON), *pt, pi) : nullptr;
    const uint8_t* jrec = nullptr;
    if (jid && *jid) {
        const int ji = gData.find(FE10_DATA_JOB, jid);
        Table* jt = build(FE10_DATA_JOB);
        jrec = ji > 0 && jt ? record(live(FE10_DATA_JOB), *jt, ji) : nullptr;
        if (!jrec) return FE10_INVALID_ARGUMENT;
    }
    if (!prec || !text_at(u32at(prec)) || (jrec && !text_at(u32at(jrec)))) return FE10_INVALID_ARGUMENT;
    const uint32_t pidText = u32at(prec), jidText = jrec ? u32at(jrec) : 0;
    if (residentSymbolFind(text_at(pidText)) != prec || (jrec && residentSymbolFind(text_at(jidText)) != jrec))
        return FE10_INVALID_ARGUMENT; // the registry must give the record fe10.data found
    // The job the constructor will use: JID, else the person's own (person +0x14, unitInitFromSpawnRecord).
    const uint8_t* job = jrec;
    if (!job) {
        const char* own = text_at(u32at(prec + 0x14));
        const void* j = own ? residentSymbolFind(own) : nullptr;
        const uintptr_t jw = reinterpret_cast<uintptr_t>(j) - fe10_win;
        if (!j || !id_of(FE10_DATA_JOB, static_cast<uint32_t>(jw))) return FE10_INVALID_ARGUMENT;
        job = static_cast<const uint8_t*>(j);
    }
    if (!free_cursor()) return FE10_UNAVAILABLE;
    if (side == 0 && unitFindByPersonName(text_at(pidText))) return FE10_ERROR; // the loader would move it
    if (!lbl_804CB814 || !ai_ready()) return FE10_ERROR;
    const int k = side == 1 || side == 3 ? 0 : 1;
    for (int i = 0; i < 5; i++)
        if (!residentSymbolFind(ai_text[k][i])) return FE10_ERROR; // AI file not loaded
    const uint32_t head = u32at(lbl_804CB814 + 4 * 0xC);
    uint8_t* pool = head ? reinterpret_cast<uint8_t*>(fe10_win + head) : nullptr;
    const int n = unit_number(pool);
    if (!n || u32at(pool + 0xEC)) return FE10_ERROR; // no free unit left
    // The tile: free (unitFindAtTile, as the loader disposReadAndFind tests) and enterable by the job.
    const int why = ul::move_check(0, inside(x, y), false, unit_number(unitFindAtTile(x, y)), tile_cost(nullptr, job, x, y));
    if (why != ul::Moved) {
        if (reason) *reason = why;
        return FE10_ERROR;
    }
    alignas(8) uint8_t r[recSize];
    disposRecordClear(r);
    auto put32 = [&](int off, uint32_t v) { memcpy(r + off, &v, 4); };
    put32(0x04, pidText);
    put32(0x08, jidText);
    r[0x0C] = static_cast<uint8_t>(side);
    r[0x0D] = static_cast<uint8_t>(level);
    r[0x0E] = r[0x10] = static_cast<uint8_t>(x);
    r[0x0F] = r[0x11] = static_cast<uint8_t>(y);
    for (int i = 0; i < 5; i++) put32(0x44 + 4 * i, ai_names[k][i]);
    r[0x64] = 0xFF; // affinity: the person's (affinityIndexFromName gives -1 for "invalid")
    // Spawn (disposSpawnFromObject, the loader's inline): free-pool unit, side list, constructor.
    unitMoveToStateList(pool, static_cast<uint32_t>(side));
    unitInitFromSpawnRecord(pool, r);
    unitMapPositionRefresh(pool);
    unitModelSetAlpha(pool, 0);
    unitSetAiFromSpawnRecord(pool, r);
    // formationEntryPlace mode 1 (exact tile), then the instant loader's model and facing (path end 0x40).
    unitSetTilePosition(pool, static_cast<int8_t>(x), static_cast<int8_t>(y));
    unitModelStart(pool, 0);
    unitTurnByDirection(pool, 0x40, nullptr, nullptr, nullptr);
    refresh_map();
    if (unit) *unit = n;
    return u32at(pool + 0xEC) && side_of(pool) == side ? FE10_OK : FE10_ERROR;
}

Fe10Result units_remove(int n) {
    uint8_t* u = game_unit(n);
    if (!u || !map_loaded() || !unitIsScriptMovable(u) || !ul::map_side(side_of(u))) return FE10_INVALID_ARGUMENT;
    if (!free_cursor()) return FE10_UNAVAILABLE;
    unitLeaveField(u);
    refresh_map();
    return FE10_OK;
}
} // namespace

// The map editor's edit mode holds the game in an event: no turn, menu or battle that the free
// cursor rule protects. It lifts the rule around its own calls, and so do the arenas of a campaign, in the event of a visit.
void set_still_map(bool on) { still = on; }

Fe10UnitsService gUnits = {FE10_SERVICE_HEADER(Fe10UnitsService, 1, 5), units_count, units_fields,
                           units_string_fields, units_number, units_string, units_item, map_unit, units_set,
                           units_set_item_uses, units_stats, units_give_item, units_take_item, units_equip,
                           units_skill, units_skill_capacity, units_add_skill, units_remove_skill,
                           units_support_count, units_support, units_set_support_points, units_move, units_spawn,
                           units_remove};
} // namespace fe10::fe
