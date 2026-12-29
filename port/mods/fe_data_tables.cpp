#include "fe10/names.h"
// fe10.data tables beyond person, job and item (fe_common.hpp, extra_*): skills, terrain,
// supports ("reliance"), bonds ("kizna"), the weapon triangle and the biorhythm tables.
// Lot A1 of docs/port/DOMAIN_SERVICES_PLAN.md. Read only; layouts and evidence in
// docs/port/SERVICES.md ("fe10.data extra tables") and docs/formats/fe10data.md.
//
// SkillData, TerrainData, RelianceData, KiznaData, BioData and BioParam are used by the game in
// their file form: big-endian numbers and big-endian 32-bit Wii addresses, read here with
// explicit byte swaps (fe_data_tables.hpp). The weapon triangle is copied by the game into a
// native array (weaponTriangleTableLoad). Every pointer from game memory is checked against MEM1/MEM2.
#include "fe_common.hpp"
#include "fe_data_tables.hpp"

#include <cstdio>
#include <string>

extern "C" {
extern uint32_t lbl_804CB7A8; // skill count
extern uint8_t* lbl_804CB7AC; // skills, 0x2C bytes each
extern uint8_t* lbl_804CB7B0; // terrain, 0x10 bytes each, 199 records
extern uint8_t* lbl_804CB7B4; // supports (count is the BE u32 before it)
extern uint8_t* lbl_804CB7E4; // bonds (count is the BE u32 before it)
extern void* lbl_804CB808;    // RelianceParam, 16 bytes
extern uint8_t lbl_803EC3AC[]; // weapon triangle, 9 x 3 of {attacker, defender, s8 damage, s8 hit}
void* residentDataFindByName(const char* name); // block directory lookup (pure read, takes the table lock)
}

namespace fe10::fe {
namespace {
using namespace tbl;

constexpr int terrainCount = 199, triangleCount = 27, bioCount = 10, bioParamCount = 5;
constexpr int skillList = 7, skillListB = 8, moveCosts = 23;

Space space() { return Space{fe10_win, FE10_MEM1_LO, FE10_MEM1_HI, FE10_MEM2_LO, FE10_MEM2_HI}; }

struct ETable {
    int id;
    std::vector<std::string> nums, strs;
    std::vector<const char*> numNames, strNames; // NULL-terminated
    std::map<std::string, int> numIndex, strIndex;
    void add_num(const std::string& n) { nums.push_back(n); }
    void add_str(const std::string& n) { strs.push_back(n); }
    void finish() {
        for (size_t i = 0; i < nums.size(); i++) {
            numIndex[nums[i]] = static_cast<int>(i);
            numNames.push_back(nums[i].c_str());
        }
        for (size_t i = 0; i < strs.size(); i++) {
            strIndex[strs[i]] = static_cast<int>(i);
            strNames.push_back(strs[i].c_str());
        }
        numNames.push_back(nullptr);
        strNames.push_back(nullptr);
    }
};

// Field numbers (the position in the name lists).
enum SkillNum { sk_id, sk_unk1d, sk_capacity, sk_icon, sk_la_count, sk_lb_count, sk_unk22, sk_unk23, sk_flags };
enum TerrainNum { tr_id, tr_unk0d, tr_unk0e, tr_unk0f, tr_a_avoid, tr_a_def, tr_a_res, tr_b_avoid, tr_b_def,
                  tr_b_res, tr_heal, tr_flags, tr_move };

ETable* etable(int which) {
    static ETable tables[FE10_DATA_TABLES_ALL - FE10_DATA_TABLES];
    static bool done;
    if (!done) {
        done = true;
        auto T = [&](int id) -> ETable& {
            tables[id - FE10_DATA_TABLES].id = id;
            return tables[id - FE10_DATA_TABLES];
        };
        ETable& sk = T(FE10_DATA_SKILL);
        for (const char* n : {"id", "unk_1d", "capacity", "icon", "list_a_count", "list_b_count", "unk_22", "unk_23"})
            sk.add_num(n);
        for (int i = 1; i <= skillList; i++) sk.add_num("list_a_flag_" + std::to_string(i));
        for (int i = 1; i <= skillListB; i++) sk.add_num("list_b_flag_" + std::to_string(i));
        for (const char* n : {"sid", "name_msg", "help_msg", "help2_msg", "effect1", "effect2", "item"}) sk.add_str(n);
        for (int i = 1; i <= skillList; i++) sk.add_str("list_a_" + std::to_string(i));
        for (int i = 1; i <= skillListB; i++) sk.add_str("list_b_" + std::to_string(i));
        sk.finish();

        ETable& tr = T(FE10_DATA_TERRAIN);
        for (const char* n : {"id", "unk_0d", "unk_0e", "unk_0f", "bonus_a_avoid", "bonus_a_def", "bonus_a_res",
                              "bonus_b_avoid", "bonus_b_def", "bonus_b_res", "heal", "flags"})
            tr.add_num(n);
        for (int i = 1; i <= moveCosts; i++) tr.add_num("move_cost_" + std::to_string(i));
        for (const char* n : {"name_jp", "name_msg", "effect", "sound1", "sound2"}) tr.add_str(n);
        tr.finish();

        ETable& re = T(FE10_DATA_RELIANCE);
        re.add_num("partner_count");
        re.add_num("first_partner");
        re.add_str("pid");
        re.finish();

        ETable& rp = T(FE10_DATA_RELIANCE_PARTNER);
        for (const char* n : {"owner", "slot", "person", "unk_4", "unk_5", "unk_6"}) rp.add_num(n);
        rp.add_str("pid");
        rp.add_str("owner_pid");
        rp.finish();

        ETable& rm = T(FE10_DATA_RELIANCE_PARAM);
        for (int i = 1; i <= 16; i++) rm.add_num("raw_" + std::to_string(i));
        rm.finish();

        ETable& kz = T(FE10_DATA_KIZNA);
        for (const char* n : {"person_a", "person_b", "unk_8", "value", "unk_a"}) kz.add_num(n);
        kz.add_str("pid_a");
        kz.add_str("pid_b");
        kz.finish();

        ETable& tg = T(FE10_DATA_TRIANGLE);
        for (const char* n : {"attacker", "defender", "damage", "hit"}) tg.add_num(n);
        tg.finish();

        ETable& bi = T(FE10_DATA_BIO);
        for (const char* n : {"amp", "scale", "freq", "base"}) bi.add_num(n);
        bi.finish();

        ETable& bp = T(FE10_DATA_BIO_PARAM);
        bp.add_num("mult");
        for (int i = 1; i <= 8; i++) bp.add_num("bonus_" + std::to_string(i));
        bp.finish();
    }
    return which >= FE10_DATA_TABLES && which < FE10_DATA_TABLES_ALL ? &tables[which - FE10_DATA_TABLES] : nullptr;
}

// ---- where the tables are ----
const uint8_t* skills() {
    const uint32_t n = lbl_804CB7A8;
    return lbl_804CB7AC && n >= 1 && n <= maxRecords ? lbl_804CB7AC : nullptr;
}
int skill_count() { return skills() ? static_cast<int>(lbl_804CB7A8) : 0; }
const uint8_t* skill_rec(int index) {
    const uint8_t* b = skills();
    if (!b || index < 1 || index > skill_count()) return nullptr;
    return space().host(b + size_t(index - 1) * 0x2C, 0x2C);
}
const uint8_t* terrain_rec(int index) {
    if (!lbl_804CB7B0 || !skills() || index < 1 || index > terrainCount) return nullptr;
    return space().host(lbl_804CB7B0 + size_t(index - 1) * 0x10, 0x10);
}
// The 0x2C-byte parameter block of a terrain record.
const uint8_t* terrain_params(const uint8_t* rec) {
    const uint32_t a = be32(rec + 8);
    return a ? space().at(a, 0x2C) : nullptr;
}
int sup_n() {
    if (!lbl_804CB7B4) return 0;
    const uint8_t* h = space().host(lbl_804CB7B4 - 4, 4);
    if (!h) return 0;
    const uint32_t n = be32(h);
    return n >= 1 && n <= maxRecords ? static_cast<int>(n) : 0;
}
int partner_total() {
    const int n = sup_n();
    if (!n) return 0;
    const long t = sup_total(space(), lbl_804CB7B4, static_cast<uint32_t>(n));
    return t > 0 ? static_cast<int>(t) : 0;
}
int kizna_n() { return lbl_804CB7E4 ? static_cast<int>(kizna_count(space(), lbl_804CB7E4)) : 0; }
const uint8_t* kizna_rec(int index) {
    if (index < 1 || index > kizna_n()) return nullptr;
    return space().host(lbl_804CB7E4 + size_t(index - 1) * 12, 12);
}
const uint8_t* param_rec() {
    return lbl_804CB7B4 && lbl_804CB808 ? space().host(lbl_804CB808, 16) : nullptr;
}
const uint8_t* triangle_rec(int index) {
    if (!lbl_804CB7E4 || !skills() || index < 1 || index > triangleCount) return nullptr;
    return lbl_803EC3AC + size_t(index - 1) * 4;
}
// BioData / BioParam are found by name in the game's block directory, as the game's own
// biorhythm functions do. The name is a host string: refuse it if the lookup's TARGET_PC test
// would take its address for a Wii address. With the window at 0 (Windows, where the program
// itself is below 4 GB) both are the same address.
const uint8_t* block(const char* name, size_t len) {
    if (!skills() || (fe10_win && reinterpret_cast<uintptr_t>(name) - 0x80000000ull < 0x80000000ull)) return nullptr;
    return space().host(residentDataFindByName(name), len);
}
const uint8_t* bio_rec(int index) {
    if (index < 1 || index > bioCount) return nullptr;
    const uint8_t* b = block("BioData", size_t(bioCount) * 16);
    return b ? b + size_t(index - 1) * 16 : nullptr;
}
const uint8_t* bio_param_rec(int index) {
    if (index < 1 || index > bioParamCount) return nullptr;
    const uint8_t* b = block("BioParam", size_t(bioParamCount) * 12);
    return b ? b + size_t(index - 1) * 12 : nullptr;
}

// Number of the person record that a Wii address points at (record boundary), or 0.
int person_number(uint32_t slot) {
    if (!slot || !lbl_804CB794 || lbl_804CB790 <= 0) return 0;
    const uintptr_t a = fe10_win + slot, b = reinterpret_cast<uintptr_t>(lbl_804CB794);
    if (a < b || a >= b + size_t(lbl_804CB790) * 0xFC || (a - b) % 0xFC) return 0;
    return static_cast<int>((a - b) / 0xFC) + 1;
}
const char* person_id(uint32_t slot) { return person_number(slot) ? id_of(FE10_DATA_PERSON, slot) : nullptr; }

// A list of a skill record: entry j (0-based), or null beyond the count or outside the window.
const uint8_t* skill_entry(const uint8_t* rec, bool b, int j) {
    const int count = rec[b ? 0x21 : 0x20];
    const int max = b ? skillListB : skillList;
    if (j < 0 || j >= count || j >= max) return nullptr;
    const uint32_t list = be32(rec + (b ? 0x28 : 0x24));
    return list ? space().at(list + 8u * j, 8) : nullptr;
}

/* ---------------------------------------------------------------- numbers */
Fe10Result number_of(int which, int index, int f, double* out) {
    const Space sp = space();
    switch (which) {
    case FE10_DATA_SKILL: {
        const uint8_t* r = skill_rec(index);
        if (!r) return FE10_NOT_FOUND;
        if (f < sk_flags) {
            *out = r[0x1C + f];
            return FE10_OK;
        }
        const bool b = f >= sk_flags + skillList;
        const uint8_t* e = skill_entry(r, b, f - sk_flags - (b ? skillList : 0));
        *out = e ? e[0] : 0; // 0 beyond the list count
        return FE10_OK;
    }
    case FE10_DATA_TERRAIN: {
        const uint8_t* r = terrain_rec(index);
        if (!r) return FE10_NOT_FOUND;
        if (f == tr_id) { *out = r[12]; return FE10_OK; }
        if (f >= tr_unk0d && f <= tr_unk0f) { *out = r[13 + (f - tr_unk0d)]; return FE10_OK; }
        const uint8_t* p = terrain_params(r);
        if (!p) return FE10_NOT_FOUND;
        if (f >= tr_a_avoid && f <= tr_flags) { *out = p[f - tr_a_avoid]; return FE10_OK; }
        *out = p[20 + (f - tr_move)]; // 255 = the unit class cannot enter
        return FE10_OK;
    }
    case FE10_DATA_RELIANCE: {
        const int n = sup_n();
        Sup s;
        if (!n || !sup_record(sp, lbl_804CB7B4, n, index, &s)) return FE10_NOT_FOUND;
        *out = f == 0 ? s.count : (s.count ? s.first + 1 : 0);
        return FE10_OK;
    }
    case FE10_DATA_RELIANCE_PARTNER: {
        const int n = sup_n();
        uint32_t owner, j;
        Sup s;
        if (!n || index < 1 || !sup_partner(sp, lbl_804CB7B4, n, index, &owner, &j, &s)) return FE10_NOT_FOUND;
        const uint8_t* e = s.rec + 8 + 8 * j;
        switch (f) {
        case 0: *out = owner; break;
        case 1: *out = j + 1; break;
        case 2: *out = person_number(be32(e)); break;
        case 3: *out = s8(e[4]); break;
        case 4: *out = e[5]; break;
        default: *out = be16(e + 6); break;
        }
        return FE10_OK;
    }
    case FE10_DATA_RELIANCE_PARAM: {
        const uint8_t* r = param_rec();
        if (index != 1 || !r) return FE10_NOT_FOUND;
        *out = r[f];
        return FE10_OK;
    }
    case FE10_DATA_KIZNA: {
        const uint8_t* r = kizna_rec(index);
        if (!r) return FE10_NOT_FOUND;
        switch (f) {
        case 0: *out = person_number(be32(r)); break;
        case 1: *out = person_number(be32(r + 4)); break;
        case 2: *out = r[8]; break;
        case 3: *out = r[9]; break;
        default: *out = be16(r + 10); break;
        }
        return FE10_OK;
    }
    case FE10_DATA_TRIANGLE: {
        const uint8_t* r = triangle_rec(index);
        if (!r) return FE10_NOT_FOUND;
        *out = f < 2 ? r[f] : s8(r[f]);
        return FE10_OK;
    }
    case FE10_DATA_BIO: {
        const uint8_t* r = bio_rec(index);
        if (!r) return FE10_NOT_FOUND;
        *out = bef32(r + 4 * f);
        return FE10_OK;
    }
    case FE10_DATA_BIO_PARAM: {
        const uint8_t* r = bio_param_rec(index);
        if (!r) return FE10_NOT_FOUND;
        *out = f == 0 ? bef32(r) : s8(r[3 + f]);
        return FE10_OK;
    }
    }
    return FE10_INVALID_ARGUMENT;
}

/* ---------------------------------------------------------------- strings */
Fe10Result string_of_field(int which, int index, int f, const char** out) {
    const Space sp = space();
    const char* text = nullptr;
    switch (which) {
    case FE10_DATA_SKILL: {
        const uint8_t* r = skill_rec(index);
        if (!r) return FE10_NOT_FOUND;
        if (f < 7) {
            text = sp.text(be32(r + 4 * f));
        } else {
            const bool b = f >= 7 + skillList;
            const uint8_t* e = skill_entry(r, b, f - 7 - (b ? skillList : 0));
            text = e ? sp.text(be32(e + 4)) : nullptr;
        }
        break;
    }
    case FE10_DATA_TERRAIN: {
        const uint8_t* r = terrain_rec(index);
        if (!r) return FE10_NOT_FOUND;
        if (f < 2) {
            text = sp.text(be32(r + 4 * f));
        } else {
            const uint8_t* p = terrain_params(r);
            text = p ? sp.text(be32(p + 8 + 4 * (f - 2))) : nullptr;
        }
        break;
    }
    case FE10_DATA_RELIANCE: {
        const int n = sup_n();
        Sup s;
        if (!n || !sup_record(sp, lbl_804CB7B4, n, index, &s)) return FE10_NOT_FOUND;
        text = sp.text(s.pid);
        break;
    }
    case FE10_DATA_RELIANCE_PARTNER: {
        const int n = sup_n();
        uint32_t owner, j;
        Sup s;
        if (!n || index < 1 || !sup_partner(sp, lbl_804CB7B4, n, index, &owner, &j, &s)) return FE10_NOT_FOUND;
        // the game replaced the partner's ID text by the person record at load (supportResolvePartners)
        text = f == 0 ? person_id(be32(s.rec + 8 + 8 * j)) : sp.text(s.pid);
        break;
    }
    case FE10_DATA_KIZNA: {
        const uint8_t* r = kizna_rec(index);
        if (!r) return FE10_NOT_FOUND; // entryListResolveRecords replaced both IDs by person records
        text = person_id(be32(r + 4 * f));
        break;
    }
    default: return FE10_INVALID_ARGUMENT;
    }
    if (!text) return FE10_NOT_FOUND;
    *out = text;
    return FE10_OK;
}
} // namespace

int extra_count(int which) {
    switch (which) {
    case FE10_DATA_SKILL: return skill_count();
    case FE10_DATA_TERRAIN: return skills() && lbl_804CB7B0 ? terrainCount : 0;
    case FE10_DATA_RELIANCE: return sup_n();
    case FE10_DATA_RELIANCE_PARTNER: return partner_total();
    case FE10_DATA_RELIANCE_PARAM: return param_rec() ? 1 : 0;
    case FE10_DATA_KIZNA: return kizna_n();
    case FE10_DATA_TRIANGLE: return triangle_rec(1) ? triangleCount : 0;
    case FE10_DATA_BIO: return bio_rec(1) ? bioCount : 0;
    case FE10_DATA_BIO_PARAM: return bio_param_rec(1) ? bioParamCount : 0;
    }
    return 0;
}

// The first record whose first string field is `id` (skill sid, reliance pid, kizna pid_a). The
// other tables have no ASCII ID and answer 0.
int extra_find(int which, const char* id) {
    if (which != FE10_DATA_SKILL && which != FE10_DATA_RELIANCE && which != FE10_DATA_KIZNA) return 0;
    if (!valid_find_id(id)) return 0;
    const int n = extra_count(which);
    for (int i = 1; i <= n; i++) {
        const char* text = nullptr;
        if (string_of_field(which, i, 0, &text) == FE10_OK && text && !strcmp(text, id)) return i;
    }
    return 0;
}

const char* const* extra_fields(int which) {
    ETable* t = etable(which);
    return t ? t->numNames.data() : nullptr;
}
const char* const* extra_string_fields(int which) {
    ETable* t = etable(which);
    return t ? t->strNames.data() : nullptr;
}

Fe10Result extra_number(int which, int index, const char* field, double* out) {
    ETable* t = etable(which);
    if (!t || !field || !out) return FE10_INVALID_ARGUMENT;
    const auto it = t->numIndex.find(field);
    if (it == t->numIndex.end()) return FE10_INVALID_ARGUMENT;
    return number_of(which, index, it->second, out);
}

Fe10Result extra_string(int which, int index, const char* field, const char** out) {
    ETable* t = etable(which);
    if (!t || !field || !out) return FE10_INVALID_ARGUMENT;
    const auto it = t->strIndex.find(field);
    if (it == t->strIndex.end()) return FE10_INVALID_ARGUMENT;
    return string_of_field(which, index, it->second, out);
}
} // namespace fe10::fe
