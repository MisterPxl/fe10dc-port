// Pure rules of lot E3 (fe10.events messages, base, preparations and shop; fe_events_base.cpp):
// the game's name hashes, the checks of message IDs, texts, shop labels and stock entries, the
// message-file patcher of events.patch_messages, and the test that a loaded IS container is a
// message file. No game globals: tests/fe_events_tests.cpp builds it alone.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace fe10::fe::events_base {

// Name registry hashes (rO residentSymbolFind / residentSymbolAdd): the bucket is hash37 % 0x7EB, a node
// matches by hash31 alone (the game never compares the names).
constexpr uint32_t registryBuckets = 0x7EB;
inline uint32_t hash37(const char* s) {
    uint32_t h = 0;
    for (; *s; ++s) h = *s + h * 37; // plain char, as the game's own host build
    return h;
}
inline uint32_t hash31(const char* s) {
    uint32_t h = 0;
    for (; *s; ++s) h = *s + h * 31;
    return h;
}

constexpr size_t maxIdLength = 127;   // message IDs: MS_0105_OP_01, MMM_LIBRARY, MT_C09_s<SJIS>
constexpr size_t maxTextLength = 4095; // one message body (the longest disc message is ~1.7 KB)
constexpr size_t maxReadLength = 8192; // events.message reads at most this many bytes
constexpr size_t poolTexts = 256, poolBytes = 64 * 1024;

// A message ID: 1..127 bytes, none below 0x20 and no 0x7F (Shift-JIS bytes allowed).
inline bool valid_id(const char* id) {
    if (!id) return false;
    const size_t n = strnlen(id, maxIdLength + 1);
    if (n == 0 || n > maxIdLength) return false;
    for (size_t i = 0; i < n; ++i) {
        const unsigned char c = static_cast<unsigned char>(id[i]);
        if (c < 0x20 || c == 0x7F) return false;
    }
    return true;
}
// A message text: at most 4095 bytes (the caller already refused embedded NUL bytes).
inline bool valid_text(const char* text) { return text && strnlen(text, maxTextLength + 1) <= maxTextLength; }

/* ---- shops ---- */
enum ShopKind { WeaponShop = 0, ItemShop = 1 };
constexpr int maxStock = 64;   // entries per list (disc lists have at most 59)
constexpr int maxShopFlag = 63; // bit of GameData +0x104 that marks a one-time entry as bought (disc: 0..16)

// A chapter ID as the shop labels use it ("C0105"): 1..15 of A-Z a-z 0-9 _.
inline bool valid_chapter_id(const char* cid) {
    if (!cid) return false;
    const size_t n = strnlen(cid, 16);
    if (n == 0 || n > 15) return false;
    for (size_t i = 0; i < n; ++i) {
        const char c = cid[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) return false;
    }
    return true;
}
// "WSHOP_ITEMS_<cid>" / "ISHOP_ITEMS_<cid>" (the labels basesWeaponShopOpen / basesItemShopOpen build), or "".
inline std::string shop_label(int kind, const char* cid) {
    if ((kind != WeaponShop && kind != ItemShop) || !valid_chapter_id(cid)) return {};
    return std::string(kind == WeaponShop ? "WSHOP_ITEMS_" : "ISHOP_ITEMS_") + cid;
}
// One stock entry as the shop reads it (rI procBaseWeaponShopSpawn): a name slot, then byte +4 "one-time"
// and byte +5 the bit that marks it bought. 8 bytes per entry, a null name ends the list.
inline void put_entry(uint8_t* slot, uint32_t name, bool limited, int flag) {
    memcpy(slot, &name, 4); // native order: the shop reads slots below 0x80430000 natively
    slot[4] = limited ? 1 : 0;
    slot[5] = limited ? static_cast<uint8_t>(flag) : 0;
    slot[6] = slot[7] = 0;
}

/* ---- IS containers (docs/formats/containers.md): disc form, big-endian ---- */
inline uint32_t be32(const uint8_t* p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }
inline void put_be32(uint8_t* p, uint32_t v) {
    p[0] = uint8_t(v >> 24);
    p[1] = uint8_t(v >> 16);
    p[2] = uint8_t(v >> 8);
    p[3] = uint8_t(v);
}

constexpr size_t maxMessageFile = 4u << 20, maxPatchGrowth = 1u << 20;
enum PatchResult { PatchOk, PatchBadFile, PatchUnknownId, PatchTooLarge, PatchBadArgument };

// Replaces the text of message IDs of a disc-form message file: each new text is appended to the
// data region, NUL-terminated and padded to 4 bytes (docs/formats/text.md, writer alignment), and
// its label points there; every other byte keeps its place relative to its table. `missing` names
// the first ID the file does not have.
inline PatchResult patch_messages(const std::vector<uint8_t>& in, const std::map<std::string, std::string>& changes,
                                  std::vector<uint8_t>& out, std::string& missing) {
    if (in.size() < 0x20 || in.size() > maxMessageFile) return PatchBadFile;
    const uint32_t fileSize = be32(&in[0]), dataSize = be32(&in[4]), nPtr = be32(&in[8]), nLab = be32(&in[12]),
                   nLab2 = be32(&in[16]);
    if (fileSize != in.size() || (dataSize & 3) || nLab2 != 0 || nPtr > in.size() / 4 || nLab > in.size() / 8) return PatchBadFile;
    const size_t tables = 0x20 + size_t(dataSize), labels = tables + 4 * size_t(nPtr), names = labels + 8 * size_t(nLab);
    if (names > in.size()) return PatchBadFile;
    std::map<std::string, uint32_t> index; // label name -> its entry
    for (uint32_t i = 0; i < nLab; ++i) {
        const size_t at = names + be32(&in[labels + 8 * size_t(i) + 4]);
        if (at >= in.size()) return PatchBadFile;
        const void* end = memchr(&in[at], 0, in.size() - at);
        if (!end) return PatchBadFile;
        index[std::string(reinterpret_cast<const char*>(&in[at]), static_cast<const uint8_t*>(end) - &in[at])] = i;
    }
    std::vector<uint8_t> extra;
    std::vector<std::pair<uint32_t, uint32_t>> moved; // label entry, new data offset
    for (const auto& [id, text] : changes) {
        if (!valid_id(id.c_str()) || id.size() != strlen(id.c_str()) || text.size() > maxTextLength ||
            text.find('\0') != std::string::npos)
            return PatchBadArgument;
        auto it = index.find(id);
        if (it == index.end()) {
            missing = id;
            return PatchUnknownId;
        }
        moved.emplace_back(it->second, dataSize + static_cast<uint32_t>(extra.size()));
        extra.insert(extra.end(), text.begin(), text.end());
        extra.push_back(0);
        while (extra.size() & 3) extra.push_back(0);
        if (extra.size() > maxPatchGrowth) return PatchTooLarge;
    }
    out.clear();
    out.reserve(in.size() + extra.size());
    out.insert(out.end(), in.begin(), in.begin() + tables);
    out.insert(out.end(), extra.begin(), extra.end());
    out.insert(out.end(), in.begin() + tables, in.end());
    put_be32(&out[0], static_cast<uint32_t>(out.size()));
    put_be32(&out[4], dataSize + static_cast<uint32_t>(extra.size()));
    for (const auto& [entry, offset] : moved) put_be32(&out[labels + extra.size() + 8 * size_t(entry)], offset);
    return PatchOk;
}

// A loaded IS container (rO residentDataLink: header words and tables in native order, data still
// big-endian, +0x1F = 1 once its labels are registered) that holds the text at data offset
// `offset` under label `id`, the way message files do: no pointer table, no second label table,
// and a label of that name pointing exactly at the text. `bytes` is the container from its
// header on, `size` how many of them may be read.
inline bool message_container(const uint8_t* bytes, size_t size, uint32_t offset, const char* id) {
    if (size < 0x20) return false;
    uint32_t h[5];
    memcpy(h, bytes, sizeof h);
    const uint32_t fileSize = h[0], dataSize = h[1], nPtr = h[2], nLab = h[3], nLab2 = h[4];
    if (fileSize < 0x20 || fileSize > size || fileSize > maxMessageFile + maxPatchGrowth || nPtr != 0 || nLab2 != 0 ||
        nLab == 0 || bytes[0x1F] != 1)
        return false;
    if (offset >= dataSize || 0x20 + size_t(dataSize) > fileSize) return false;
    const size_t labels = 0x20 + size_t(dataSize & ~3u), names = labels + 8 * size_t(nLab);
    if (nLab > fileSize / 8 || names > fileSize) return false;
    const size_t idLength = strlen(id);
    for (uint32_t i = 0; i < nLab; ++i) {
        uint32_t e[2];
        memcpy(e, bytes + labels + 8 * size_t(i), sizeof e);
        if (e[0] != offset) continue;
        const size_t at = names + e[1];
        if (at + idLength < fileSize && memcmp(bytes + at, id, idLength + 1) == 0) return true;
    }
    return false;
}

// The text pool of events.set_message: one copy per distinct text, bounded; `alloc` gives
// zeroed, never-freed memory and its Wii-window offset (fe10_alloc on the game thread).
template <class Alloc> struct TextPool {
    std::map<std::string, uint32_t> copies;
    size_t bytes = 0;
    // The window offset of a copy of `text`, or 0 when the pool is full or allocation failed.
    uint32_t get(const char* text, Alloc& alloc) {
        auto it = copies.find(text);
        if (it != copies.end()) return it->second;
        const size_t n = strlen(text) + 1;
        if (copies.size() >= poolTexts || bytes + n > poolBytes) return 0;
        const uint32_t at = alloc(n);
        if (!at) return 0;
        bytes += n;
        copies.emplace(text, at);
        return at;
    }
    bool owns(uint32_t at) const {
        for (const auto& kv : copies)
            if (kv.second == at) return true;
        return false;
    }
};
} // namespace fe10::fe::events_base
