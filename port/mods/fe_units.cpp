// fe10.units: the unit array (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"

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
} // namespace

Fe10UnitsService gUnits = {FE10_SERVICE_HEADER(Fe10UnitsService, 1, 3), units_count, units_fields,
                           units_string_fields, units_number, units_string, units_item, map_unit, units_set,
                           units_set_item_uses, units_stats};
} // namespace fe10::fe
