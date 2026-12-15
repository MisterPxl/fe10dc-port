// fe10.data and fe10.game: read-only views of the game's runtime tables and state
// (fe10/svc_fe.h). Offsets, widths and signedness are those of tools/fe10data_dump.cpp, which
// is checked field by field against tools/formats/fe10data.py (docs/port/M1_NOTES.md).
//
// The tables are built by game code after boot; until then the globals are zero. Every
// access here checks that, the record range, and non-zero pointer slots. Runs without
// exceptions (services are built that way, see luau_runtime.cpp).
#include "fe10/svc_fe.h"

#include "fe10/host.h"
#include "fe10/nand_observer.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

extern "C" {
extern int lbl_804CB790;      // person count
extern uint8_t* lbl_804CB794; // persons, 0xFC bytes each
extern int lbl_804CB798;      // job count
extern uint8_t* lbl_804CB79C; // jobs, 0x11C bytes each
extern int lbl_804CB7A0;      // item count
extern uint8_t* lbl_804CB7A4; // items, 0x50 bytes each
extern uint16_t lbl_804CB5D0[3]; // game RNG state
extern uint8_t lbl_803C8E80[]; // Battle: three BU of 0x4A0
extern uint8_t* lbl_804CB810; // units, 254 x 0x3F0
// current stats of a unit (rH fn_80122460.cpp): reads only
int16_t fn_801237EC(void*); // max HP
int16_t fn_8012386C(void*); // str
int16_t fn_80123998(void*); // mag
int16_t fn_80123AC4(void*); // skl
int16_t fn_80123BF0(void*); // spd
int16_t fn_80123D1C(void*); // lck
int16_t fn_80123DC4(void*); // def
int16_t fn_80123EF0(void*); // res
int8_t fn_8012408C(void*);  // mov
int8_t fn_8012401C(void*);  // con
extern uint8_t lbl_803EC898[]; // battle map: w, h (s32), layers of 0x1000 from +0x0D
extern uint8_t lbl_803CAB38[]; // GameData: +0x10 chapter, +0x11 phase side, +0x12 turn (s16)
extern uint8_t* lbl_804CBFD0; // the save buffer that a real load reads a slot into (fn_802488B8)
}

namespace {
enum Kind { U8, S8, U16, U32 };
// A string slot: Plain = 32-bit Wii address of the text; JobRef = address of another job
// record, whose ID is the text; Skill = address of a skill record whose first word is a
// big-endian address of its ID (skill files keep their file form).
enum SKind { Plain, JobRef, Skill };

struct Num {
    std::string name;
    int off;
    Kind kind;
};
struct Str {
    std::string name;
    int off;
    SKind kind;
};
struct Table {
    int stride;
    std::vector<Num> nums;
    std::vector<Str> strs;
    std::vector<const char*> numNames, strNames; // NULL-terminated, for fields()
    std::map<std::string, size_t> numIndex, strIndex;
};

const char* const stats8[8] = {"hp", "str", "mag", "skl", "spd", "lck", "def", "res"};
const char* const stats10[10] = {"hp", "str", "mag", "skl", "spd", "lck", "def", "res", "mov", "con"};

void num(Table& t, const std::string& name, int off, Kind kind) { t.nums.push_back({name, off, kind}); }
void stats(Table& t, const char* prefix, int off, Kind kind, int n = 8) {
    for (int i = 0; i < n; i++) num(t, std::string(prefix) + "_" + stats10[i], off + i, kind);
}
void list16(Table& t, const char* prefix, int off, int n) {
    for (int i = 0; i < n; i++) num(t, std::string(prefix) + "_" + std::to_string(i + 1), off + 2 * i, U16);
}
void str(Table& t, const std::string& name, int off, SKind kind = Plain) { t.strs.push_back({name, off, kind}); }
void skills(Table& t, int off) {
    for (int i = 0; i < 18; i++) str(t, "skill_" + std::to_string(i + 1), off + 8 * i, Skill);
}

void finish(Table& t) {
    for (size_t i = 0; i < t.nums.size(); i++) {
        t.numIndex[t.nums[i].name] = i;
        t.numNames.push_back(t.nums[i].name.c_str());
    }
    for (size_t i = 0; i < t.strs.size(); i++) {
        t.strIndex[t.strs[i].name] = i;
        t.strNames.push_back(t.strs[i].name.c_str());
    }
    t.numNames.push_back(nullptr);
    t.strNames.push_back(nullptr);
}

Table* build(int which) {
    static Table tables[FE10_DATA_TABLES];
    static bool done;
    if (!done) {
        done = true;
        Table& p = tables[FE10_DATA_PERSON];
        p.stride = 0xFC;
        num(p, "record_index", 0x1C, U16);
        num(p, "affinity_rt", 0xE1, S8);
        list16(p, "weapon_ranks_rt", 0x32, 12);
        num(p, "level", 0x1E, U8);
        num(p, "biorhythm", 0xE4, U8);
        num(p, "unk_b1", 0xE5, U8);
        num(p, "unk_b2", 0xE3, U8);
        num(p, "unk_b3", 0xE0, U8);
        num(p, "authority", 0x21, U8);
        num(p, "laguz_turn_gain", 0xE8, S8);
        num(p, "laguz_battle_gain", 0xE9, S8);
        num(p, "laguz_turn_loss", 0xEA, S8);
        num(p, "laguz_battle_loss", 0xEB, S8);
        stats(p, "base", 0x22, S8);
        num(p, "con", 0x1F, S8);
        num(p, "unk_b18", 0x20, S8);
        stats(p, "growth", 0x2A, U8);
        str(p, "pid", 0);
        str(p, "name_msg", 4);
        str(p, "help_msg", 8);
        str(p, "face", 0x10);
        str(p, "job", 0x14);
        for (int i = 0; i < 4; i++) str(p, "anim_" + std::to_string(i + 1), 0xEC + 4 * i);
        skills(p, 0x4C);
        finish(p);

        Table& j = tables[FE10_DATA_JOB];
        j.stride = 0x11C;
        num(j, "record_index", 0xEC, U16);
        list16(j, "base_ranks_rt", 0xB8, 12);
        list16(j, "max_ranks_rt", 0xD0, 12);
        num(j, "con", 0xF0, U8);
        num(j, "unk_b1", 0xF1, U8);
        num(j, "unk_b2", 0xF2, S8);
        num(j, "unk_b3", 0xF3, U8);
        num(j, "unk_b4", 0xF4, S8);
        num(j, "unk_b7", 0xFA, U8);
        num(j, "unk_b8", 0xF9, U8);
        num(j, "move", 0xF5, U8);
        num(j, "skill_capacity", 0xF7, U8);
        num(j, "unk_b11", 0xF8, U8);
        num(j, "unk_b12", 0xF6, U8);
        num(j, "class_types_rt", 0xEE, U16);
        num(j, "max_level_rt", 0xFB, U8);
        stats(j, "cap", 0x104, U8);
        stats(j, "base", 0xFC, S8);
        stats(j, "growth", 0x10C, U8);
        stats(j, "promo_gain", 0x114, S8);
        str(j, "jid", 0);
        str(j, "name_msg", 4);
        str(j, "name_jp", 8);
        str(j, "help_msg", 0xC);
        str(j, "prev_job", 0x10, JobRef);
        str(j, "next_job", 0x14, JobRef);
        str(j, "alt_job", 0x18, JobRef);
        str(j, "natural_weapon", 0x1C);
        str(j, "anim", 0x20);
        str(j, "base_ranks_str", 0xE8);
        str(j, "extra_skill", 0xB4);
        skills(j, 0x24);
        finish(j);

        Table& it = tables[FE10_DATA_ITEM];
        it.stride = 0x50;
        num(it, "record_index", 0xE, U16);
        num(it, "type_rt", 0x12, U8);
        num(it, "type2_rt", 0x13, U8);
        num(it, "rank_rt", 0x18, U16);
        num(it, "icon", 0x16, U16);
        num(it, "price_per_use", 0x10, U16);
        num(it, "might", 0x1C, U8);
        num(it, "hit", 0x1D, U8);
        num(it, "crit", 0x1F, U8);
        num(it, "weight", 0x1E, U8);
        num(it, "uses", 0x1B, U8);
        num(it, "wexp", 0x1A, U8);
        num(it, "range_min", 0x20, U8);
        num(it, "range_max", 0x21, U8);
        num(it, "unk_b12", 0x15, U8);
        num(it, "unk_x0", 0x2C, U8);
        num(it, "flags_hi", 0x38, U32); // the 64-bit attribute flags keep the Wii word order
        num(it, "flags_lo", 0x3C, U32);
        num(it, "effective_vs_rt", 0xC, U16);
        stats(it, "stat_bonus", 0x22, S8, 10);
        stats(it, "growth_bonus", 0x2D, S8, 8);
        num(it, "category_rt", 0x14, U8);
        str(it, "iid", 0);
        str(it, "name_msg", 4);
        str(it, "help_msg", 8);
        for (int i = 0; i < 3; i++) str(it, "effect" + std::to_string(i + 1), 0x40 + 4 * i);
        finish(it);
    }
    return which >= 0 && which < FE10_DATA_TABLES ? &tables[which] : nullptr;
}

struct Live {
    const uint8_t* base;
    int count;
};
// The table's array and record count, or {nullptr, 0} until the game has built it.
Live live(int which) {
    switch (which) {
    case FE10_DATA_PERSON: return lbl_804CB794 && lbl_804CB790 > 0 ? Live{lbl_804CB794, lbl_804CB790} : Live{nullptr, 0};
    case FE10_DATA_JOB: return lbl_804CB79C && lbl_804CB798 > 0 ? Live{lbl_804CB79C, lbl_804CB798} : Live{nullptr, 0};
    case FE10_DATA_ITEM: return lbl_804CB7A4 && lbl_804CB7A0 > 0 ? Live{lbl_804CB7A4, lbl_804CB7A0} : Live{nullptr, 0};
    }
    return {nullptr, 0};
}

uint32_t u32at(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
// The text at a Wii address, if it is non-null and ends within 256 bytes.
// Bytes of game memory left from a Wii address to the end of its region (MEM1 or MEM2), or 0
// for an address outside both. Slots come from game data a mod may have replaced.
uint32_t room_at(uint32_t wii) {
    if (wii >= FE10_MEM1_LO && wii < FE10_MEM1_HI) return FE10_MEM1_HI - wii;
    if (wii >= FE10_MEM2_LO && wii < FE10_MEM2_HI) return FE10_MEM2_HI - wii;
    return 0;
}

const char* text_at(uint32_t wii) {
    const uint32_t room = room_at(wii);
    if (!room) return nullptr;
    const uint8_t* s = reinterpret_cast<const uint8_t*>(fe10_win + wii);
    return memchr(s, 0, room < 256 ? room : 256) ? reinterpret_cast<const char*>(s) : nullptr;
}

const char* string_of(int which, const Table& t, const Live& l, const uint8_t* rec, const Str& f) {
    const uint32_t slot = u32at(rec + f.off);
    if (!slot) return nullptr;
    switch (f.kind) {
    case Plain: return text_at(slot);
    case JobRef: { // must be a record of the job array
        const Live jobs = live(FE10_DATA_JOB);
        const uintptr_t a = fe10_win + slot, b = reinterpret_cast<uintptr_t>(jobs.base);
        if (which != FE10_DATA_JOB || !jobs.base || a < b || a >= b + size_t(jobs.count) * t.stride ||
            (a - b) % t.stride)
            return nullptr;
        return text_at(u32at(reinterpret_cast<const uint8_t*>(a)));
    }
    case Skill: {
        (void)l;
        if (room_at(slot) < 4) return nullptr;
        const uint8_t* skill = reinterpret_cast<const uint8_t*>(fe10_win + slot);
        const uint32_t id = uint32_t(skill[0]) << 24 | uint32_t(skill[1]) << 16 | uint32_t(skill[2]) << 8 | skill[3];
        return text_at(id);
    }
    }
    return nullptr;
}

const uint8_t* record(const Live& l, const Table& t, int index) {
    if (!l.base || index < 1 || index > l.count) return nullptr;
    return l.base + size_t(index - 1) * t.stride;
}

/* ---------------------------------------------------------------- fe10.data */
int data_count(int which) { return live(which).count; }

int data_find(int which, const char* id) {
    Table* t = build(which);
    const Live l = live(which);
    if (!t || !l.base || !id) return 0;
    const size_t length = strlen(id);
    if (length < 1 || length > 64) return 0;
    for (size_t i = 0; i < length; i++)
        if (static_cast<unsigned char>(id[i]) < 0x20 || static_cast<unsigned char>(id[i]) > 0x7E) return 0;
    // The ID is the first string of every record: compare there instead of going through the
    // game's name registry, which holds records of every table.
    for (int i = 1; i <= l.count; i++) {
        const char* name = string_of(which, *t, l, record(l, *t, i), t->strs[0]);
        if (name && strcmp(name, id) == 0) return i;
    }
    return 0;
}

const char* const* data_fields(int which) {
    Table* t = build(which);
    return t ? t->numNames.data() : nullptr;
}

const char* const* data_string_fields(int which) {
    Table* t = build(which);
    return t ? t->strNames.data() : nullptr;
}

Fe10Result data_number(int which, int index, const char* field, double* out) {
    Table* t = build(which);
    if (!t || !field || !out) return FE10_INVALID_ARGUMENT;
    const auto it = t->numIndex.find(field);
    if (it == t->numIndex.end()) return FE10_INVALID_ARGUMENT;
    const uint8_t* rec = record(live(which), *t, index);
    if (!rec) return FE10_NOT_FOUND;
    const Num& f = t->nums[it->second];
    const uint8_t* p = rec + f.off;
    switch (f.kind) {
    case U8: *out = p[0]; break;
    case S8: *out = static_cast<int8_t>(p[0]); break;
    case U16: {
        uint16_t v;
        memcpy(&v, p, 2);
        *out = v;
        break;
    }
    case U32: *out = u32at(p); break;
    }
    return FE10_OK;
}

Fe10Result data_string(int which, int index, const char* field, const char** out) {
    Table* t = build(which);
    if (!t || !field || !out) return FE10_INVALID_ARGUMENT;
    const auto it = t->strIndex.find(field);
    if (it == t->strIndex.end()) return FE10_INVALID_ARGUMENT;
    const Live l = live(which);
    const uint8_t* rec = record(l, *t, index);
    if (!rec) return FE10_NOT_FOUND;
    const char* text = string_of(which, *t, l, rec, t->strs[it->second]);
    if (!text) return FE10_NOT_FOUND;
    *out = text;
    return FE10_OK;
}

bool starts(const char* name, const char* prefix) { return !strncmp(name, prefix, strlen(prefix)); }
bool one_of(const char* name, std::initializer_list<const char*> names) {
    for (const char* n : names)
        if (!strcmp(name, n)) return true;
    return false;
}
// Plain numeric fields a script may write (verified against the file reader, no flags/pointers/_rt/unk).
bool writable(int which, const char* f) {
    // Raw and unknown fields are never writable, whatever prefix they share with a listed one
    // (job "base_ranks_rt_1" starts with "base_").
    if (strstr(f, "_rt") || starts(f, "unk_")) return false;
    switch (which) {
    case FE10_DATA_PERSON:
        return starts(f, "base_") || starts(f, "growth_") || one_of(f, {"level", "con", "authority"});
    case FE10_DATA_JOB:
        return starts(f, "base_") || starts(f, "cap_") || starts(f, "growth_") || starts(f, "promo_gain_") ||
               one_of(f, {"move", "con", "skill_capacity"});
    case FE10_DATA_ITEM:
        return starts(f, "stat_bonus_") || starts(f, "growth_bonus_") ||
               one_of(f, {"might", "hit", "crit", "weight", "uses", "wexp", "range_min", "range_max", "price_per_use"});
    }
    return false;
}

Fe10Result data_set(int which, int index, const char* field, double value) {
    Table* t = build(which);
    if (!t || !field || !writable(which, field)) return FE10_INVALID_ARGUMENT;
    const auto it = t->numIndex.find(field);
    if (it == t->numIndex.end()) return FE10_INVALID_ARGUMENT;
    const Num& f = t->nums[it->second];
    const double lo = f.kind == S8 ? -128 : 0, hi = f.kind == S8 ? 127 : f.kind == U8 ? 255 : f.kind == U16 ? 65535 : -1;
    if (hi < 0 || !(value >= lo && value <= hi) || value != static_cast<int>(value)) return FE10_INVALID_ARGUMENT;
    const uint8_t* rec = record(live(which), *t, index);
    if (!rec) return FE10_NOT_FOUND;
    uint8_t* p = const_cast<uint8_t*>(rec) + f.off;
    const int v = static_cast<int>(value);
    if (f.kind == U16) {
        const uint16_t w = static_cast<uint16_t>(v);
        memcpy(p, &w, 2);
    } else {
        p[0] = static_cast<uint8_t>(v);
    }
    return FE10_OK;
}

Fe10DataService gData = {FE10_SERVICE_HEADER(Fe10DataService, 1, 1), data_count, data_find,
                         data_fields, data_string_fields, data_number, data_string, data_set};

/* ---------------------------------------------------------------- fe10.game */
void game_state(Fe10GameState* out) {
    if (!out) return;
    out->tablesLoaded = live(FE10_DATA_PERSON).base && live(FE10_DATA_JOB).base && live(FE10_DATA_ITEM).base;
    int16_t turn;
    memcpy(&turn, lbl_803CAB38 + 0x12, 2);
    out->chapter = lbl_803CAB38[0x10];
    out->phase = lbl_803CAB38[0x11];
    out->turn = turn;
}

Fe10GameService gGame = {FE10_SERVICE_HEADER(Fe10GameService, 1, 0), game_state};

/* ---------------------------------------------------------------- fe10.units, fe10.map */
constexpr int unitCount = 0xFE, unitSize = 0x3F0, invSlots = 7, invOff = 0x1BC, invSize = 0x28;
constexpr int mapMax = 64, mapLayer = 0x1000, mapCells = 0xD;

const uint8_t* unit_rec(int n) { // unit number 1..254 with a person, else null
    if (!lbl_804CB810 || n < 1 || n > unitCount) return nullptr;
    const uint8_t* u = lbl_804CB810 + size_t(n - 1) * unitSize;
    return u32at(u + 0xEC) ? u : nullptr;
}

// ID of the record of table `which` that the Wii address `slot` points at (record boundary
// inside the table's array), or null.
const char* id_of(int which, uint32_t slot) {
    Table* t = build(which);
    const Live l = live(which);
    if (!t || !l.base || !slot) return nullptr;
    const uintptr_t a = fe10_win + slot, b = reinterpret_cast<uintptr_t>(l.base);
    if (a < b || a >= b + size_t(l.count) * t->stride || (a - b) % t->stride) return nullptr;
    return text_at(u32at(reinterpret_cast<const uint8_t*>(a)));
}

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

// Map size, or 0 x 0 when the battle map holds no valid size.
void map_size(int* w, int* h) {
    int32_t mw, mh;
    memcpy(&mw, lbl_803EC898, 4);
    memcpy(&mh, lbl_803EC898 + 4, 4);
    const bool ok = mw >= 1 && mw <= mapMax && mh >= 1 && mh <= mapMax;
    if (w) *w = ok ? mw : 0;
    if (h) *h = ok ? mh : 0;
}

// The byte of `layer` at a tile, or -1 outside the map.
int map_cell(int layer, int x, int y) {
    int w, h;
    map_size(&w, &h);
    if (x < 0 || y < 0 || x >= w || y >= h) return -1;
    return lbl_803EC898[mapCells + layer * mapLayer + x + y * mapMax];
}

int map_terrain(int x, int y) { return map_cell(1, x, y); }
int map_unit(int x, int y) { // unit number on the tile, 0 = none
    const int n = map_cell(0, x, y);
    return n >= 1 && n <= unitCount ? n : 0;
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
    out[FE10_UNIT_STAT_HP_MAX] = fn_801237EC(unit);
    out[FE10_UNIT_STAT_STR] = fn_8012386C(unit);
    out[FE10_UNIT_STAT_MAG] = fn_80123998(unit);
    out[FE10_UNIT_STAT_SKL] = fn_80123AC4(unit);
    out[FE10_UNIT_STAT_SPD] = fn_80123BF0(unit);
    out[FE10_UNIT_STAT_LCK] = fn_80123D1C(unit);
    out[FE10_UNIT_STAT_DEF] = fn_80123DC4(unit);
    out[FE10_UNIT_STAT_RES] = fn_80123EF0(unit);
    out[FE10_UNIT_STAT_MOV] = fn_8012408C(unit);
    out[FE10_UNIT_STAT_CON] = fn_8012401C(unit);
    return FE10_OK;
}

Fe10UnitsService gUnits = {FE10_SERVICE_HEADER(Fe10UnitsService, 1, 3), units_count, units_fields,
                           units_string_fields, units_number, units_string, units_item, map_unit, units_set,
                           units_set_item_uses, units_stats};

void rng_state(Fe10RngState* out) {
    if (!out) return;
    out->a = lbl_804CB5D0[0];
    out->b = lbl_804CB5D0[1];
    out->c = lbl_804CB5D0[2];
}
Fe10RngService gRng = {FE10_SERVICE_HEADER(Fe10RngService, 1, 0), rng_state};
Fe10MapService gMap = {FE10_SERVICE_HEADER(Fe10MapService, 1, 0), map_size, map_terrain, map_unit};

/* ---------------------------------------------------------------- battle stats (forecast hook) */
const char* const forecastNames[FE10_FORECAST_FIELDS] = {"attack", "defense", "speed", "hit", "avoid",
                                                         "hit_rate", "crit", "crit_avoid", "crit_rate"};
constexpr int buSize = 0x4A0, statsOff = 0x448;

// The BU if it is one of the three of the game's Battle, else null.
uint8_t* battle_bu(const void* bu) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(bu), b = reinterpret_cast<uintptr_t>(lbl_803C8E80);
    if (!bu || a < b || a >= b + 3 * buSize || (a - b) % buSize) return nullptr;
    return const_cast<uint8_t*>(static_cast<const uint8_t*>(bu));
}
} // namespace

extern "C" {
const char* fe10_fe_forecast_name(int field) {
    return field >= 0 && field < FE10_FORECAST_FIELDS ? forecastNames[field] : nullptr;
}

int fe10_fe_forecast_unit(const void* bu) {
    const uint8_t* p = battle_bu(bu);
    if (!p || !lbl_804CB810) return 0;
    const uintptr_t a = fe10_win + u32at(p + 0x3F0), b = reinterpret_cast<uintptr_t>(lbl_804CB810);
    if (a < b || a >= b + size_t(unitCount) * unitSize || (a - b) % unitSize) return 0;
    return static_cast<int>((a - b) / unitSize) + 1;
}

int fe10_fe_forecast_get(const void* bu, int field, int* out) {
    const uint8_t* p = battle_bu(bu);
    if (!p || !out || field < 0 || field >= FE10_FORECAST_FIELDS) return 0;
    int16_t v;
    memcpy(&v, p + statsOff + 2 * field, 2);
    *out = v;
    return 1;
}

int fe10_fe_bu_hp(const void* bu, int* out) {
    const uint8_t* p = battle_bu(bu);
    if (!p || !out) return 0;
    *out = static_cast<int8_t>(p[0x114]);
    return 1;
}

int fe10_fe_event_info(const void* header, Fe10EventInfo* out) {
    if (!header || !out) return 0;
    const uintptr_t a = reinterpret_cast<uintptr_t>(header);
    if (a < fe10_win || a - fe10_win > 0xFFFFFFFFu) return 0;
    const uint32_t wii = static_cast<uint32_t>(a - fe10_win);
    if (room_at(wii) < 0x14) return 0;
    const uint8_t* h = static_cast<const uint8_t*>(header);
    out->kind = h[0x0C];
    uint16_t index;
    memcpy(&index, h + 0x10, 2);
    out->index = index;
    out->script[0] = 0;
    const uint32_t script = u32at(h + 0x08);
    if (room_at(script) >= 0x18) {
        const uint8_t* name = reinterpret_cast<const uint8_t*>(fe10_win + script) + 4;
        int n = 0;
        while (n < 20 && name[n] >= 0x20 && name[n] < 0x7F) {
            out->script[n] = static_cast<char>(name[n]);
            ++n;
        }
        if (n < 20 && name[n] != 0) n = 0; // not a plain ASCII name
        out->script[n] = 0;
    }
    return 1;
}

int fe10_fe_forecast_set(void* bu, int field, double value) {
    uint8_t* p = battle_bu(bu);
    if (!p || field < 0 || field >= FE10_FORECAST_FIELDS) return 0;
    if (!(value >= -32768 && value <= 32767) || value != static_cast<int>(value)) return 0;
    const int16_t v = static_cast<int16_t>(static_cast<int>(value));
    memcpy(p + statsOff + 2 * field, &v, 2);
    return 1;
}
}

// fe10.save (save_service.cpp): a slot read into the game's own save buffer is a load; the
// file menu reads every slot into fresh buffers.
static int save_load_probe(const void* data) { return data && data == lbl_804CBFD0; }

extern "C" void fe10_fe_services_init(void) {
    static bool done;
    if (done) return;
    done = true;
    build(0);
    fe10_service_register(FE10_DATA_SERVICE, &gData.header);
    fe10_service_register(FE10_GAME_SERVICE, &gGame.header);
    fe10_service_register(FE10_UNITS_SERVICE, &gUnits.header);
    fe10_service_register(FE10_MAP_SERVICE, &gMap.header);
    fe10_service_register(FE10_RNG_SERVICE, &gRng.header);
    fe10_save_set_load_probe(save_load_probe);
    fe10_nand_set_observer(fe10_save_nand_observer());
}
