// Shared internals of the Fire Emblem domain services (fe_*.cpp, registered by
// fe_services.cpp): the game globals they read, the table descriptions of fe10.data, and the
// range-checked helpers that turn Wii addresses and record numbers into host pointers.
//
// The tables are built by game code after boot; until then the globals are zero. Every
// access here checks that, the record range, and non-zero pointer slots. Runs without
// exceptions (services are built that way, see luau_runtime.cpp).
#pragma once

#include "fe10/svc_fe.h"

#include "fe10/host.h"

#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "fe10/names.h"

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
int16_t unitEffectiveMaxHp(void*); // max HP
int16_t unitEffectiveStrength(void*); // str
int16_t unitEffectiveMagic(void*); // mag
int16_t unitEffectiveSkill(void*); // skl
int16_t unitEffectiveSpeed(void*); // spd
int16_t unitEffectiveLuck(void*); // lck
int16_t unitEffectiveDefense(void*); // def
int16_t unitEffectiveResistance(void*); // res
int8_t unitEffectiveMovement(void*);  // mov
int8_t unitWeightBase(void*);  // con
extern uint8_t lbl_803EC898[]; // battle map: w, h (s32), layers of 0x1000 from +0x0D
extern uint8_t lbl_803CAB38[]; // GameData: +0x10 chapter, +0x11 phase side, +0x12 turn (s16)
extern uint8_t* lbl_804CBFD0; // the save buffer that a real load reads a slot into (saveJobLoadSlotA)
}

namespace fe10::fe {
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

// The description of table `which` of fe10.data (fe_data.cpp), or null.
Table* build(int which);

struct Live {
    const uint8_t* base;
    int count;
};
// The table's array and record count, or {nullptr, 0} until the game has built it.
inline Live live(int which) {
    switch (which) {
    case FE10_DATA_PERSON: return lbl_804CB794 && lbl_804CB790 > 0 ? Live{lbl_804CB794, lbl_804CB790} : Live{nullptr, 0};
    case FE10_DATA_JOB: return lbl_804CB79C && lbl_804CB798 > 0 ? Live{lbl_804CB79C, lbl_804CB798} : Live{nullptr, 0};
    case FE10_DATA_ITEM: return lbl_804CB7A4 && lbl_804CB7A0 > 0 ? Live{lbl_804CB7A4, lbl_804CB7A0} : Live{nullptr, 0};
    }
    return {nullptr, 0};
}

inline uint32_t u32at(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
// The text at a Wii address, if it is non-null and ends within 256 bytes.
// Bytes of game memory left from a Wii address to the end of its region (MEM1 or MEM2), or 0
// for an address outside both. Slots come from game data a mod may have replaced.
inline uint32_t room_at(uint32_t wii) {
    if (wii >= FE10_MEM1_LO && wii < FE10_MEM1_HI) return FE10_MEM1_HI - wii;
    if (wii >= FE10_MEM2_LO && wii < FE10_MEM2_HI) return FE10_MEM2_HI - wii;
    return 0;
}

inline const char* text_at(uint32_t wii) {
    const uint32_t room = room_at(wii);
    if (!room) return nullptr;
    const uint8_t* s = reinterpret_cast<const uint8_t*>(fe10_win + wii);
    return memchr(s, 0, room < 256 ? room : 256) ? reinterpret_cast<const char*>(s) : nullptr;
}

inline const uint8_t* record(const Live& l, const Table& t, int index) {
    if (!l.base || index < 1 || index > l.count) return nullptr;
    return l.base + size_t(index - 1) * t.stride;
}

/* ---------------------------------------------------------------- fe10.units, fe10.map */
constexpr int unitCount = 0xFE, unitSize = 0x3F0, invSlots = 7, invOff = 0x1BC, invSize = 0x28;
constexpr int mapMax = 64, mapLayer = 0x1000, mapCells = 0xD;

inline const uint8_t* unit_rec(int n) { // unit number 1..254 with a person, else null
    if (!lbl_804CB810 || n < 1 || n > unitCount) return nullptr;
    const uint8_t* u = lbl_804CB810 + size_t(n - 1) * unitSize;
    return u32at(u + 0xEC) ? u : nullptr;
}

// ID of the record of table `which` that the Wii address `slot` points at (record boundary
// inside the table's array), or null.
inline const char* id_of(int which, uint32_t slot) {
    Table* t = build(which);
    const Live l = live(which);
    if (!t || !l.base || !slot) return nullptr;
    const uintptr_t a = fe10_win + slot, b = reinterpret_cast<uintptr_t>(l.base);
    if (a < b || a >= b + size_t(l.count) * t->stride || (a - b) % t->stride) return nullptr;
    return text_at(u32at(reinterpret_cast<const uint8_t*>(a)));
}

// Map size, or 0 x 0 when the battle map holds no valid size.
inline void map_size(int* w, int* h) {
    int32_t mw, mh;
    memcpy(&mw, lbl_803EC898, 4);
    memcpy(&mh, lbl_803EC898 + 4, 4);
    const bool ok = mw >= 1 && mw <= mapMax && mh >= 1 && mh <= mapMax;
    if (w) *w = ok ? mw : 0;
    if (h) *h = ok ? mh : 0;
}

// The byte of `layer` at a tile, or -1 outside the map.
inline int map_cell(int layer, int x, int y) {
    int w, h;
    map_size(&w, &h);
    if (x < 0 || y < 0 || x >= w || y >= h) return -1;
    return lbl_803EC898[mapCells + layer * mapLayer + x + y * mapMax];
}

inline int map_terrain(int x, int y) { return map_cell(1, x, y); }
inline int map_unit(int x, int y) { // unit number on the tile, 0 = none
    const int n = map_cell(0, x, y);
    return n >= 1 && n <= unitCount ? n : 0;
}

// Tables of fe10.data beyond person, job and item (table number >= FE10_DATA_TABLES), in
// fe_data_tables.cpp (lot A1 of docs/port/DOMAIN_SERVICES_PLAN.md). Until that lot fills them
// they answer as for an unknown table: no records, no fields, FE10_INVALID_ARGUMENT.
int extra_count(int which);
int extra_find(int which, const char* id);
const char* const* extra_fields(int which);
const char* const* extra_string_fields(int which);
Fe10Result extra_number(int which, int index, const char* field, double* out);
Fe10Result extra_string(int which, int index, const char* field, const char** out);

// The service structs, one per file (fe_data.cpp, fe_game.cpp, fe_units.cpp, fe_map.cpp,
// fe_rng.cpp); fe10_fe_services_init registers them.
extern Fe10DataService gData;
extern Fe10GameService gGame;
extern Fe10UnitsService gUnits;
extern Fe10MapService gMap;
extern Fe10RngService gRng;
} // namespace fe10::fe
