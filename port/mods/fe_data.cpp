// fe10.data: the game's data tables. Offsets, widths and signedness are those of
// tools/fe10data_dump.cpp, which is checked field by field against tools/formats/fe10data.py
// (docs/port/M1_NOTES.md) (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"
#include "fe_data_write.hpp"

#include <initializer_list>

extern "C" {
extern uint32_t lbl_804CB7A8; // skill count (fe_data_tables.cpp)
extern uint8_t* lbl_804CB7AC; // skills, 0x2C bytes each
}

namespace fe10::fe {
namespace {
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
} // namespace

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

namespace {
wr::TextPool gTexts; // new texts of set_text (game thread only, like every service call)

const char* string_of(int which, const Table& t, const Live& l, const uint8_t* rec, const Str& f) {
    const uint32_t slot = u32at(rec + f.off);
    if (!slot) return nullptr;
    switch (f.kind) {
    case Plain:
        // A text of set_text lives outside MEM1/MEM2 (fe10_alloc), so text_at does not take it.
        if (gTexts.owns(slot)) return reinterpret_cast<const char*>(fe10_win + slot);
        return text_at(slot);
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

/* ---------------------------------------------------------------- fe10.data */
int data_count(int which) { return which >= FE10_DATA_TABLES ? extra_count(which) : live(which).count; }

int data_find(int which, const char* id) {
    if (which >= FE10_DATA_TABLES) return extra_find(which, id);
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
    if (which >= FE10_DATA_TABLES) return extra_fields(which);
    Table* t = build(which);
    return t ? t->numNames.data() : nullptr;
}

const char* const* data_string_fields(int which) {
    if (which >= FE10_DATA_TABLES) return extra_string_fields(which);
    Table* t = build(which);
    return t ? t->strNames.data() : nullptr;
}

Fe10Result data_number(int which, int index, const char* field, double* out) {
    if (which >= FE10_DATA_TABLES) return extra_number(which, index, field, out);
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
    if (which >= FE10_DATA_TABLES) return extra_string(which, index, field, out);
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
    // 1.4: the affinity, an index that data_set keeps within the eight the game knows.
    if (which == FE10_DATA_PERSON && !strcmp(f, "affinity_rt")) return true;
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
    if (!strcmp(field, "affinity_rt") && (value < 1 || value > 8)) return FE10_INVALID_ARGUMENT;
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

/* ---------------------------------------------------------------- 1.3: flags, refs, texts */
// The Wii address of a host pointer into the game window, or 0.
uint32_t wii_of(const void* p) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(p) - fe10_win;
    return p && a < 0x100000000ull ? static_cast<uint32_t>(a) : 0;
}

uint8_t* record_rw(int which, int index) {
    Table* t = build(which);
    return t ? const_cast<uint8_t*>(record(live(which), *t, index)) : nullptr;
}

Fe10Result data_flag_mask(int which, const char* field, uint32_t* out) {
    const wr::FlagField* f = wr::flag_field(which, field);
    if (!f || !out) return FE10_INVALID_ARGUMENT;
    *out = f->mask;
    return FE10_OK;
}

Fe10Result data_set_flags(int which, int index, const char* field, uint32_t set, uint32_t clear) {
    const wr::FlagField* f = wr::flag_field(which, field);
    if (!f || !wr::flags_ok(*f, set, clear)) return FE10_INVALID_ARGUMENT;
    uint8_t* rec = record_rw(which, index);
    if (!rec) return FE10_NOT_FOUND;
    if (f->width == 2) {
        uint16_t v;
        memcpy(&v, rec + f->off, 2);
        v = static_cast<uint16_t>(wr::apply_flags(v, set, clear));
        memcpy(rec + f->off, &v, 2);
    } else {
        const uint32_t v = wr::apply_flags(u32at(rec + f->off), set, clear);
        memcpy(rec + f->off, &v, 4);
    }
    return FE10_OK;
}

// A job record's Wii address if `wii` is the boundary of one, else 0.
const uint8_t* job_at(uint32_t wii) {
    const Live jobs = live(FE10_DATA_JOB);
    const uintptr_t a = fe10_win + wii, b = reinterpret_cast<uintptr_t>(jobs.base);
    const size_t stride = 0x11C;
    if (!wii || !jobs.base || a < b || a >= b + size_t(jobs.count) * stride || (a - b) % stride) return nullptr;
    return reinterpret_cast<const uint8_t*>(a);
}

Fe10Result data_set_ref(int which, int index, const char* field, const char* id) {
    wr::RefField f;
    if (!wr::ref_field(which, field, &f)) return FE10_INVALID_ARGUMENT;
    uint8_t* rec = record_rw(which, index);
    if (!rec) return FE10_NOT_FOUND;
    if (f.kind == wr::RefJob) {
        uint32_t target = 0;
        if (id) {
            const int j = data_find(FE10_DATA_JOB, id);
            if (j < 1 || j == index) return FE10_INVALID_ARGUMENT; // unknown, or the record itself
            target = wii_of(record(live(FE10_DATA_JOB), *build(FE10_DATA_JOB), j));
            if (!target) return FE10_INVALID_ARGUMENT;
            if (f.off != 0x18) { // prev_job / next_job: refuse a chain that comes back to this record
                const uint32_t self = wii_of(rec);
                const uint8_t* cur = job_at(target);
                for (int step = 0; cur && step < live(FE10_DATA_JOB).count; step++) {
                    const uint32_t next = u32at(cur + f.off);
                    if (next == self) return FE10_INVALID_ARGUMENT;
                    cur = job_at(next);
                }
            }
        }
        memcpy(rec + f.off, &target, 4);
        return FE10_OK;
    }
    uint8_t slot[wr::skillSlotSize];
    if (!id) {
        wr::skill_slot(slot, which, 0, 0);
    } else {
        const int k = extra_find(FE10_DATA_SKILL, id);
        if (k < 1 || !lbl_804CB7AC) return FE10_INVALID_ARGUMENT;
        const uint8_t* skill = lbl_804CB7AC + size_t(k - 1) * 0x2C;
        const uint32_t target = wii_of(skill);
        if (!target || room_at(target) < 0x2C) return FE10_INVALID_ARGUMENT;
        const int base = which == FE10_DATA_PERSON ? wr::personSkills : wr::jobSkills;
        for (int s = 0; s < wr::skillSlots; s++) // the game's lists never hold a skill twice (SlotAdd)
            if (base + s * wr::skillSlotSize != f.off && u32at(rec + base + s * wr::skillSlotSize) == target)
                return FE10_INVALID_ARGUMENT;
        wr::skill_slot(slot, which, target, skill[0x20]);
    }
    memcpy(rec + f.off, slot, sizeof slot);
    return FE10_OK;
}

Fe10Result data_set_text(int which, int index, const char* field, const char* text) {
    const int off = wr::text_field(which, field);
    if (off < 0 || !wr::valid_text(text)) return FE10_INVALID_ARGUMENT;
    uint8_t* rec = record_rw(which, index);
    if (!rec) return FE10_NOT_FOUND;
    const uint32_t a = gTexts.intern(
        text, [](size_t n) { return fe10_alloc(n, 4); }, [](const void* p) { return wii_of(p); });
    if (!a) return FE10_ERROR;
    memcpy(rec + off, &a, 4);
    return FE10_OK;
}
} // namespace

Fe10DataService gData = {FE10_SERVICE_HEADER(Fe10DataService, 1, 4), data_count, data_find,
                         data_fields, data_string_fields, data_number, data_string, data_set,
                         data_flag_mask, data_set_flags, data_set_ref, data_set_text};
} // namespace fe10::fe
