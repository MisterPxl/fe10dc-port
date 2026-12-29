// fe10.events helpers of lot E3: message text and base shop stock (fe10/svc_fe.h, E3 block;
// docs/port/SERVICES.md "fe10.events messages, base, preparations and shop"). Pure rules:
// fe_events_base_logic.hpp. Game thread only; no game function is called.
#include "fe_common.hpp"
#include "fe_events_base_logic.hpp"

#include <cstdio>
#include "fe10/names.h"

extern "C" {
// The game's name registry (rO fn_80075AC0.cpp, NameTab): int n; u32 heap; u32 mem; u32 b[0x7EB],
// 32-bit window addresses in native order. Nodes: u32 next, u32 hash31, u32 name, u32 data.
// Its lock (lbl_803CD828) is a no-op object on the host (os_min.cpp HostLock).
extern uint8_t lbl_803CB870[];
void* gameDataCurrentChapterRecord(void*); // the current chapter's record (FE10Data, big-endian fields)
void* fe10_alloc(size_t size, size_t align);
}

namespace {
namespace eb = fe10::fe::events_base;
using fe10::fe::room_at;
using fe10::fe::u32at;

constexpr uint32_t hostLo = FE10_HOSTMEM_LO, hostHi = FE10_HOSTMEM_HI;

inline uint8_t* at(uint32_t wii) { return reinterpret_cast<uint8_t*>(fe10_win + wii); }

// The node the game's lookup answers for `id` (residentSymbolFind: the last node of the bucket whose
// hash31 matches), if its name is `id`; null otherwise. Walks at most 65536 nodes.
uint8_t* registry_node(const char* id) {
    const uint32_t g = eb::hash31(id);
    uint32_t slot = u32at(lbl_803CB870 + 12 + 4 * (eb::hash37(id) % eb::registryBuckets));
    uint8_t* found = nullptr;
    for (int n = 0; slot && n < 65536; ++n) {
        if (room_at(slot) < 16) return nullptr;
        uint8_t* node = at(slot);
        if (u32at(node + 4) == g) found = node;
        slot = u32at(node);
    }
    if (!found) return nullptr;
    const uint32_t name = u32at(found + 8);
    const uint32_t room = room_at(name);
    if (!room) return nullptr;
    const size_t n = strlen(id);
    if (room <= n || memcmp(at(name), id, n + 1) != 0) return nullptr;
    return found;
}

struct Alloc {
    uint32_t operator()(size_t n) {
        void* p = fe10_alloc(n, 4);
        if (!p) return 0;
        const uintptr_t a = reinterpret_cast<uintptr_t>(p) - fe10_win;
        return a >= hostLo && a + n <= hostHi ? static_cast<uint32_t>(a) : 0;
    }
};
eb::TextPool<Alloc> gTexts;
Alloc gAlloc;

// Whether `data` (a registry node's data) is the text of message `id`: one of our pool copies,
// or a label of a loaded message file (eb::message_container, header searched backwards up to
// 2 MiB inside the same memory region).
bool is_message(const char* id, uint32_t data) {
    if (data >= hostLo && data < hostHi) return gTexts.owns(data);
    const uint32_t room = room_at(data);
    if (!room || (data & 3)) return false;
    const uint32_t lo = data >= FE10_MEM2_LO ? FE10_MEM2_LO : FE10_MEM1_LO;
    const uint32_t limit = eb::maxMessageFile + eb::maxPatchGrowth;
    for (uint32_t h = (data - 0x20) & ~3u; h >= lo && data - h <= limit; h -= 4) {
        const uint32_t size = (data + room) - h; // bytes readable from h to the region's end
        if (eb::message_container(at(h), size, data - (h + 0x20), id)) return true;
        if (h < lo + 4) break;
    }
    return false;
}

// A text at a window address: MEM1/MEM2 or our pool, NUL within maxReadLength bytes.
const char* text_of(uint32_t data) {
    uint32_t room = room_at(data);
    if (!room && data >= hostLo && data < hostHi) room = hostHi - data;
    if (!room) return nullptr;
    const char* s = reinterpret_cast<const char*>(at(data));
    return memchr(s, 0, room < eb::maxReadLength ? room : eb::maxReadLength) ? s : nullptr;
}

/* ---- shops ---- */
// One HOSTMEM list per shop label written, reused by later writes (at most 128 labels).
std::map<std::string, uint32_t> gStock;
constexpr size_t maxStockLists = 128, stockBytes = 8 * (eb::maxStock + 1);

bool label_for(int kind, const char* cid, std::string& label) {
    char current[16];
    if (!cid) {
        if (!fe10_fe_chapter_cid(current, sizeof current)) return false;
        cid = current;
    }
    label = eb::shop_label(kind, cid);
    return !label.empty();
}

// The Wii address of the ID text of item record `id` (the slot the item table holds), or 0.
uint32_t item_name(const char* id) {
    const fe10::fe::Live l = fe10::fe::live(FE10_DATA_ITEM);
    if (!l.base) return 0;
    for (int i = 0; i < l.count; ++i) {
        const uint32_t name = u32at(l.base + size_t(i) * 0x50);
        const char* s = fe10::fe::text_at(name);
        if (s && strcmp(s, id) == 0) return name;
    }
    return 0;
}
} // namespace

extern "C" {
const char* fe10_fe_message(const char* id) {
    if (!eb::valid_id(id)) return nullptr;
    const uint8_t* node = registry_node(id);
    if (!node) return nullptr;
    const uint32_t data = u32at(node + 12);
    return is_message(id, data) ? text_of(data) : nullptr;
}

Fe10Result fe10_fe_set_message(const char* id, const char* text) {
    if (!eb::valid_id(id) || !eb::valid_text(text)) return FE10_INVALID_ARGUMENT;
    uint8_t* node = registry_node(id);
    if (!node || !is_message(id, u32at(node + 12))) return FE10_NOT_FOUND;
    const uint32_t copy = gTexts.get(text, gAlloc);
    if (!copy) return FE10_ERROR;
    memcpy(at(copy), text, strlen(text) + 1);
    memcpy(node + 12, &copy, 4);
    return FE10_OK;
}

int fe10_fe_chapter_cid(char* out, int size) {
    if (!out || size < 16 || !fe10::fe::live(FE10_DATA_ITEM).base) return 0; // tables not built yet
    const uint8_t* chapter = static_cast<const uint8_t*>(gameDataCurrentChapterRecord(lbl_803CAB38));
    if (!chapter) return 0;
    const uintptr_t a = reinterpret_cast<uintptr_t>(chapter) - fe10_win;
    if (a >= 0x100000000ull || room_at(static_cast<uint32_t>(a)) < 4) return 0;
    const char* cid = fe10::fe::text_at(eb::be32(chapter)); // chapter record +0: big-endian ID address
    if (!cid || !eb::valid_chapter_id(cid)) return 0;
    snprintf(out, size, "%s", cid);
    return 1;
}

int fe10_fe_shop_stock(int kind, const char* cid, Fe10ShopEntry* out, int max) {
    std::string label;
    if (!label_for(kind, cid, label)) return -1;
    const uint8_t* node = registry_node(label.c_str());
    if (!node) return -1;
    const uint32_t data = u32at(node + 12);
    const bool ours = gStock.count(label) && gStock[label] == data;
    if (!ours && room_at(data) < 8) return -1;
    int n = 0;
    for (; n < eb::maxStock; ++n) {
        const uint8_t* e = at(data + 8u * n);
        if (!ours && room_at(data + 8u * n) < 8) return -1;
        // the shop's own rule (rI procBaseWeaponShopSpawn EntName): slots below 0x80430000 are native
        const uint32_t name = data + 8u * n < 0x80430000u ? u32at(e) : eb::be32(e);
        if (!name) break;
        const char* item = fe10::fe::text_at(name);
        if (!item) return -1;
        if (out && n < max) out[n] = {item, e[4] != 0, e[4] ? e[5] : 0};
    }
    return n;
}

Fe10Result fe10_fe_set_shop_stock(int kind, const char* cid, const Fe10ShopEntry* in, int count) {
    std::string label;
    if (!label_for(kind, cid, label) || count < 0 || count > eb::maxStock || (count && !in)) return FE10_INVALID_ARGUMENT;
    uint32_t names[eb::maxStock];
    for (int i = 0; i < count; ++i) {
        if (!in[i].item || (in[i].limited && (in[i].flag < 0 || in[i].flag > eb::maxShopFlag))) return FE10_INVALID_ARGUMENT;
        names[i] = item_name(in[i].item);
        if (!names[i]) return FE10_INVALID_ARGUMENT;
    }
    uint8_t* node = registry_node(label.c_str());
    if (!node) return FE10_NOT_FOUND;
    uint32_t list;
    auto it = gStock.find(label);
    if (it != gStock.end()) {
        list = it->second;
    } else {
        if (gStock.size() >= maxStockLists || !(list = gAlloc(stockBytes))) return FE10_ERROR;
        gStock.emplace(label, list);
    }
    uint8_t* p = at(list);
    for (int i = 0; i < count; ++i) eb::put_entry(p + 8 * i, names[i], in[i].limited != 0, in[i].flag);
    memset(p + 8 * count, 0, 8); // the null name that ends the list
    memcpy(node + 12, &list, 4);
    return FE10_OK;
}
} // extern "C"
