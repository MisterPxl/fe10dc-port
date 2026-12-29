// Pure logic of the extra fe10.data tables (lot A1): bounds-checked access to the game window,
// big-endian readers, the walk over the variable-length support records, the Kizna scan and the
// table names. No game globals, so port/mods/tests/fe_data_tests.cpp builds it alone.
#pragma once

#include "fe10/svc_fe.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace fe10::fe::tbl {

// The game window: a Wii address `a` is the host address win + a, valid only inside MEM1/MEM2.
struct Space {
    uintptr_t win;
    uint32_t lo1, hi1, lo2, hi2;

    uint32_t room(uint32_t wii) const {
        if (wii >= lo1 && wii < hi1) return hi1 - wii;
        if (wii >= lo2 && wii < hi2) return hi2 - wii;
        return 0;
    }
    // len bytes at a Wii address, inside one region, or null.
    const uint8_t* at(uint32_t wii, size_t len) const {
        const uint32_t r = room(wii);
        if (!r || len > r) return nullptr;
        return reinterpret_cast<const uint8_t*>(win + wii);
    }
    uint32_t wii_of(const void* host) const {
        const uintptr_t a = reinterpret_cast<uintptr_t>(host);
        if (a < win || a - win >= 0x100000000ull) return 0;
        return static_cast<uint32_t>(a - win);
    }
    // len bytes at a host pointer into the window, or null.
    const uint8_t* host(const void* p, size_t len) const { return p ? at(wii_of(p), len) : nullptr; }
    // The text at a Wii address that ends within 256 bytes, or null.
    const char* text(uint32_t wii) const {
        const uint32_t r = room(wii);
        if (!r) return nullptr;
        const uint8_t* s = reinterpret_cast<const uint8_t*>(win + wii);
        return memchr(s, 0, r < 256 ? r : 256) ? reinterpret_cast<const char*>(s) : nullptr;
    }
};

inline uint32_t be16(const uint8_t* p) { return uint32_t(p[0]) << 8 | p[1]; }
inline uint32_t be32(const uint8_t* p) {
    return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}
inline float bef32(const uint8_t* p) {
    const uint32_t v = be32(p);
    float f;
    memcpy(&f, &v, 4);
    return f;
}
inline int s8(uint8_t v) { return static_cast<int8_t>(v); }

constexpr uint32_t maxRecords = 4096; // sanity bound of every record count read from game memory
constexpr uint32_t maxPartners = 4096;

// ---- supports (RelianceData): {BE ptr pid, BE u32 k, k x {BE ptr, s8, u8, BE u16}} ----
struct Sup {
    const uint8_t* rec; // 8 + 8k bytes, all checked
    uint32_t pid;       // Wii address of the owner's ID text
    uint32_t count;     // k
    uint32_t first;     // flat index (0-based) of its first partner
};

// Record `index` (1-based) of the n records at `data`; false when the walk leaves the window.
inline bool sup_record(const Space& s, const uint8_t* data, uint32_t n, uint32_t index, Sup* out) {
    if (index < 1 || index > n || n > maxRecords) return false;
    const uint8_t* p = data;
    uint32_t first = 0;
    for (uint32_t i = 1; i <= index; i++) {
        const uint8_t* h = s.host(p, 8);
        if (!h) return false;
        const uint32_t k = be32(h + 4);
        if (k > maxPartners || !s.host(p, 8 + size_t(k) * 8)) return false;
        if (i == index) {
            *out = Sup{p, be32(h), k, first};
            return true;
        }
        p += 8 + size_t(k) * 8;
        first += k;
    }
    return false;
}

// Total partner entries, or -1 when the walk is invalid.
inline long sup_total(const Space& s, const uint8_t* data, uint32_t n) {
    if (n > maxRecords) return -1;
    long total = 0;
    const uint8_t* p = data;
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t* h = s.host(p, 8);
        if (!h) return -1;
        const uint32_t k = be32(h + 4);
        if (k > maxPartners || !s.host(p, 8 + size_t(k) * 8)) return -1;
        total += k;
        p += 8 + size_t(k) * 8;
    }
    return total;
}

// Partner `flat` (1-based) over all records: its owner record (1-based) and position j (0-based).
inline bool sup_partner(const Space& s, const uint8_t* data, uint32_t n, uint32_t flat, uint32_t* owner,
                        uint32_t* j, Sup* out) {
    if (flat < 1 || n > maxRecords) return false;
    uint32_t remaining = flat - 1;
    const uint8_t* p = data;
    for (uint32_t i = 1; i <= n; i++) {
        const uint8_t* h = s.host(p, 8);
        if (!h) return false;
        const uint32_t k = be32(h + 4);
        if (k > maxPartners || !s.host(p, 8 + size_t(k) * 8)) return false;
        if (remaining < k) {
            *owner = i;
            *j = remaining;
            *out = Sup{p, be32(h), k, flat - 1 - remaining};
            return true;
        }
        remaining -= k;
        p += 8 + size_t(k) * 8;
    }
    return false;
}

// ---- bonds (KiznaData): 0xC-byte records, the BE u32 count sits 4 bytes before the first ----
// The game's own loop (entryListResolveRecords) scans until a null first pointer, and it turns an ID that is
// not a person into a null pointer: the last record of Rev 0 holds such an ID, so the game never
// sees it. The table here is the file's: `count` records, each checked to be in the window.
// Returns 0 when the header or a record is outside the window.
inline uint32_t kizna_count(const Space& s, const uint8_t* base) {
    const uint8_t* h = s.host(base - 4, 4);
    if (!h) return 0;
    const uint32_t n = be32(h);
    if (n > maxRecords || !s.host(base, size_t(n) * 12)) return 0;
    return n;
}

// ---- table names ----
inline int table_by_name(const char* name) {
    struct E {
        const char* name;
        int id;
    };
    static const E names[] = {
        {"skill", FE10_DATA_SKILL},       {"terrain", FE10_DATA_TERRAIN},
        {"reliance", FE10_DATA_RELIANCE}, {"reliance_partner", FE10_DATA_RELIANCE_PARTNER},
        {"reliance_param", FE10_DATA_RELIANCE_PARAM}, {"kizna", FE10_DATA_KIZNA},
        {"triangle", FE10_DATA_TRIANGLE}, {"sukumi", FE10_DATA_TRIANGLE},
        {"bio", FE10_DATA_BIO},           {"bio_param", FE10_DATA_BIO_PARAM},
    };
    if (!name) return -1;
    for (const E& e : names)
        if (!strcmp(name, e.name)) return e.id;
    return -1;
}

// A record ID given to find(): 1 to 64 printable ASCII characters.
inline bool valid_find_id(const char* id) {
    if (!id) return false;
    const size_t n = strlen(id);
    if (n < 1 || n > 64) return false;
    for (size_t i = 0; i < n; i++)
        if (static_cast<unsigned char>(id[i]) < 0x20 || static_cast<unsigned char>(id[i]) > 0x7E) return false;
    return true;
}

} // namespace fe10::fe::tbl
