// fe10.battle helpers: the stats of a Battle BU (forecast hook) (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"

using namespace fe10::fe;

namespace {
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

int fe10_fe_forecast_set(void* bu, int field, double value) {
    uint8_t* p = battle_bu(bu);
    if (!p || field < 0 || field >= FE10_FORECAST_FIELDS) return 0;
    if (!(value >= -32768 && value <= 32767) || value != static_cast<int>(value)) return 0;
    const int16_t v = static_cast<int16_t>(static_cast<int>(value));
    memcpy(p + statsOff + 2 * field, &v, 2);
    return 1;
}
}

// ---- lot D1: strikes, weapon triangle, affinity, biorhythm (docs/port/SERVICES.md) ----
extern "C" uint8_t lbl_803C8DA0[]; // the battle's per-strike rolls; next slot at +0xA0 (fe_battle_rules.hpp)

namespace {
constexpr int triangleOff = 0x474; // s16 damage, then s16 hit (weaponTriangleBonus via weaponTriangleLookup)
}

extern "C" {
int fe10_fe_bu_triangle(const void* bu, int* damage, int* hit) {
    const uint8_t* p = battle_bu(bu);
    if (!p || !damage || !hit) return 0;
    int16_t v[2];
    memcpy(v, p + triangleOff, sizeof v);
    *damage = v[0];
    *hit = v[1];
    return 1;
}

int fe10_fe_bu_set_triangle(void* bu, int damage, int hit) {
    uint8_t* p = battle_bu(bu);
    if (!p || damage < -127 || damage > 127 || hit < -127 || hit > 127) return 0;
    const int16_t v[2] = {static_cast<int16_t>(damage), static_cast<int16_t>(hit)};
    memcpy(p + triangleOff, v, sizeof v);
    return 1;
}

int fe10_fe_roll_slot(void) { return lbl_803C8DA0[0xA0]; }

int fe10_fe_unit_number(const void* unit) {
    if (const int n = fe10_fe_forecast_unit(unit)) return n;
    if (!unit || !lbl_804CB810) return 0;
    const uintptr_t a = reinterpret_cast<uintptr_t>(unit), b = reinterpret_cast<uintptr_t>(lbl_804CB810);
    if (a < b || a >= b + size_t(unitCount) * unitSize || (a - b) % unitSize) return 0;
    return static_cast<int>((a - b) / unitSize) + 1;
}
}
