// Pure logic of the fe10.data 1.3 writes (lot A2 of docs/port/DOMAIN_SERVICES_PLAN.md): the flag
// fields and their bit-mask whitelists, the reference fields, the text fields, the 8-byte skill
// slot, and the pool of new texts. No game globals, so port/mods/tests/fe_data_tests.cpp builds it
// alone. The evidence for every offset and mask is in docs/port/SERVICES.md, "fe10.data writes
// (lot A2)".
#pragma once

#include "fe10/svc_fe.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>

namespace fe10::fe::wr {

// A flag word of a record: `width` 2 (u16) or 4 (u32), host byte order like the rest of the
// runtime record; `mask` is the set of bits a script may set or clear.
struct FlagField {
    int table;
    const char* name;
    int off;
    int width;
    uint32_t mask;
};

// Item attribute bits that itemFlagKeywordParse sets from the file's attribute names. The low byte of
// flags_lo (0x01..0x80) is set by itemSetTypeFlags from the weapon type instead (0x04 by both), so it
// is left out; so are the bits no attribute sets (flags_lo 0x10..0x80, 0x800; flags_hi
// 0x20..0x100 and from 0x08000000).
constexpr uint32_t itemFlagsHiMask = 0x07FFFE1Fu;
constexpr uint32_t itemFlagsLoMask = 0xFFFFF708u;
// SFXC_* bits of classTagBitFromName (MAGE 0x1 ... DOORBREAK 0x1000). 0x8000 is what the function returns
// for a null or unknown name: not a class type, not writable.
constexpr uint32_t sfxcMask = 0x1FFFu;

inline const FlagField* flag_field(int table, const char* name) {
    static const FlagField fields[] = {
        {FE10_DATA_ITEM, "flags_hi", 0x38, 4, itemFlagsHiMask},
        {FE10_DATA_ITEM, "flags_lo", 0x3C, 4, itemFlagsLoMask},
        {FE10_DATA_ITEM, "effective_vs_rt", 0x0C, 2, sfxcMask},
        {FE10_DATA_JOB, "class_types_rt", 0xEE, 2, sfxcMask},
    };
    if (!name) return nullptr;
    for (const FlagField& f : fields)
        if (f.table == table && !strcmp(f.name, name)) return &f;
    return nullptr;
}

// A request to set and clear bits: both inside the mask, no bit in both.
inline bool flags_ok(const FlagField& f, uint32_t set, uint32_t clear) {
    return !(set & ~f.mask) && !(clear & ~f.mask) && !(set & clear);
}
inline uint32_t apply_flags(uint32_t old, uint32_t set, uint32_t clear) { return (old & ~clear) | set; }

// A reference field: a job record pointer (prev_job, next_job, alt_job) or a skill slot.
enum RefKind { RefJob, RefSkill };
struct RefField {
    int off;
    RefKind kind;
};
constexpr int skillSlots = 18, skillSlotSize = 8;
constexpr int personSkills = 0x4C, jobSkills = 0x24;

// "skill_1" .. "skill_18" -> 0 .. 17, else -1.
inline int skill_number(const char* name) {
    if (!name || strncmp(name, "skill_", 6)) return -1;
    const char* d = name + 6;
    if (d[0] < '1' || d[0] > '9') return -1;
    int n = d[0] - '0';
    if (d[1]) {
        if (d[1] < '0' || d[1] > '9' || d[2]) return -1;
        n = n * 10 + (d[1] - '0');
    }
    return n >= 1 && n <= skillSlots ? n - 1 : -1;
}

inline bool ref_field(int table, const char* name, RefField* out) {
    if (!name || !out) return false;
    if (table == FE10_DATA_JOB) {
        if (!strcmp(name, "prev_job")) return *out = {0x10, RefJob}, true;
        if (!strcmp(name, "next_job")) return *out = {0x14, RefJob}, true;
        if (!strcmp(name, "alt_job")) return *out = {0x18, RefJob}, true;
    }
    if (table != FE10_DATA_PERSON && table != FE10_DATA_JOB) return false;
    const int n = skill_number(name);
    if (n < 0) return false;
    *out = {(table == FE10_DATA_PERSON ? personSkills : jobSkills) + skillSlotSize * n, RefSkill};
    return true;
}

// The 8 bytes of a skill slot as the loader writes them (skillTableAddByName -> Slot(item, uses, flags)):
// the skill record's Wii address in host order, then uses and flags (person 0 and 2, job 1 and 0,
// from gameDatabasePersonsLoad and gameDatabaseJobsLoad), flags | 1 when byte 0x20 of the skill record is 0, then two
// zero bytes. A cleared slot is 8 zero bytes.
inline void skill_slot(uint8_t out[skillSlotSize], int table, uint32_t record, uint8_t record20) {
    memset(out, 0, skillSlotSize);
    if (!record) return;
    memcpy(out, &record, 4);
    out[4] = table == FE10_DATA_PERSON ? 0 : 1;
    out[5] = static_cast<uint8_t>((table == FE10_DATA_PERSON ? 2 : 0) | (record20 == 0 ? 1 : 0));
}

// Text fields a script may point at a new string: the message IDs of a record. The IDs (pid, jid,
// iid) are not: the game's name registry and the save header's ID tables are keyed by them.
inline int text_field(int table, const char* name) {
    if (!name || table < FE10_DATA_PERSON || table > FE10_DATA_ITEM) return -1;
    if (!strcmp(name, "name_msg")) return 4;
    if (!strcmp(name, "help_msg")) return table == FE10_DATA_JOB ? 0xC : 8;
    return -1;
}

// A new text: 1 to 63 bytes of printable ASCII without spaces (message IDs are such names).
constexpr size_t textMax = 63;
inline bool valid_text(const char* s) {
    if (!s) return false;
    const size_t n = strlen(s);
    if (n < 1 || n > textMax) return false;
    for (size_t i = 0; i < n; i++)
        if (static_cast<unsigned char>(s[i]) < 0x21 || static_cast<unsigned char>(s[i]) > 0x7E) return false;
    return true;
}

// New texts at stable Wii addresses. Each distinct text is copied once into memory from `alloc`
// (zeroed, never freed, inside the game window) and keeps that address for the life of the process.
// Bounded: at most maxTexts texts and maxBytes bytes in all.
struct TextPool {
    static constexpr size_t maxTexts = 256, maxBytes = 16384;
    std::map<std::string, uint32_t> byText;
    std::map<uint32_t, size_t> byAddr; // address -> length (without the NUL)
    size_t bytes = 0;

    // The Wii address of `text`, 0 when the text is invalid or the pool is full. `alloc(n)` returns
    // a host pointer to n zeroed bytes, `wii(p)` its Wii address (0 if it has none).
    template <class Alloc, class Wii> uint32_t intern(const char* text, Alloc alloc, Wii wii) {
        if (!valid_text(text)) return 0;
        const auto it = byText.find(text);
        if (it != byText.end()) return it->second;
        const size_t n = strlen(text);
        if (byText.size() >= maxTexts || bytes + n + 1 > maxBytes) return 0;
        char* p = static_cast<char*>(alloc(n + 1));
        if (!p) return 0;
        const uint32_t a = wii(p);
        if (!a) return 0;
        memcpy(p, text, n + 1);
        byText.emplace(text, a);
        byAddr.emplace(a, n);
        bytes += n + 1;
        return a;
    }
    bool owns(uint32_t wii) const { return byAddr.count(wii) != 0; }
};

} // namespace fe10::fe::wr
