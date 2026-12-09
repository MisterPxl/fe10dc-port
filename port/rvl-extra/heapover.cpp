/* heapover.cpp: overflow memory for the game's own heaps (rJ fn_80077F98 / fn_80078218).
 *
 * The game stacks 16 named heaps over the MEM1 arena with fixed sizes made for the Wii's 24 MB.
 * Mods that load bigger data (battle models on the map: ~300 KB of skinning buffers per unit,
 * docs/port/BATTLE_MODELS.md) run them out; on the Wii the allocator then calls the fatal
 * out-of-memory handler. On the host a failed allocation takes a block from a separate region
 * of the game window instead (0x40000000.., 256 MB, committed on first use), with the same
 * 32-byte block header so callers see a normal block. The header marks it: heap = the region
 * base (no game heap lives there), +0x04 = the game heap it was meant for. fn_80078E24 (free)
 * returns such blocks here; when a game heap is created again at an address (fn_800785FC,
 * chapter changes rebuild the heap stack), the overflow blocks of the old heap there are freed.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#include <mutex>
#include <unordered_set>

#include "fe10/host.h"

extern "C" {
typedef struct MEMiHeapHead MEMiHeapHead;
MEMiHeapHead* MEMCreateExpHeapEx(void* start, uint32_t size, uint16_t opt);
void* MEMAllocFromExpHeapEx(MEMiHeapHead* heap, uint32_t size, int32_t align);
void MEMFreeToExpHeap(MEMiHeapHead* heap, void* p);
}

namespace {
constexpr uint32_t kLo = 0x40000000u, kSize = 0x10000000u;
MEMiHeapHead* gHeap;
std::mutex gMu;   /* game heaps are used from the main and the file loader threads */
std::unordered_set<uint8_t*> gBlocks;
uint64_t gUsed, gPeak;

struct Block {   /* rJ fn_800785FC.cpp, Wii layout */
    uint32_t v0, owner, prev, next;
    int32_t size;
    uint32_t heap;
    uint8_t p18[8];
};
static_assert(sizeof(Block) == 0x20, "Block");

bool init() {
    if (gHeap) return true;
#ifdef _WIN32
    if (!VirtualAlloc((void*)(fe10_win + kLo), kSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) {
        fprintf(stderr, "fe10: heap overflow region VirtualAlloc failed (%lu)\n", (unsigned long)GetLastError());
        return false;
    }
#else
    if (mprotect((void*)(fe10_win + kLo), kSize, PROT_READ | PROT_WRITE)) {
        perror("fe10: heap overflow region");
        return false;
    }
#endif
    gHeap = MEMCreateExpHeapEx(FE10_WII(kLo), kSize, 0);
    return gHeap != nullptr;
}
uint32_t wii(const void* p) { return (uint32_t)((uintptr_t)p - fe10_win); }
}  // namespace

/* rJ fn_80077F98 / fn_80078218 when the heap has no block of `size` bytes (header included):
   a block header from the overflow region, or NULL */
extern "C" void* fe10_heap_overflow_alloc(void* heap, uint32_t size) {
    std::lock_guard<std::mutex> g(gMu);
    if (!init()) return nullptr;
    uint8_t* p = (uint8_t*)MEMAllocFromExpHeapEx(gHeap, size, 32);
    if (!p) return nullptr;
    memset(p, 0, size);
    Block* b = (Block*)p;
    b->size = (int32_t)size;
    b->heap = kLo;
    b->owner = heap ? wii(heap) : 0;
    gBlocks.insert(p);
    gUsed += size;
    if (gUsed > gPeak) gPeak = gUsed;
    static int reported;
    if (reported++ < 8 || (reported & 255) == 0) {
        const char* name = heap ? (const char*)heap + 4 : "?";
        fprintf(stderr, "fe10: heap '%.12s' full: %u bytes from the overflow region (in use %.1f MB, peak %.1f MB)\n",
                name, size, gUsed / 1048576.0, gPeak / 1048576.0);
    }
    return p;
}

/* rJ fn_80078E24 (free): 1 if the block (its header) came from the overflow region */
extern "C" int fe10_heap_overflow_free(void* header) {
    std::lock_guard<std::mutex> g(gMu);
    Block* b = (Block*)header;
    if (!gHeap || !b || b->heap != kLo) return 0;
    auto it = gBlocks.find((uint8_t*)b);
    if (it == gBlocks.end()) return 0;
    gUsed -= (uint32_t)b->size;
    gBlocks.erase(it);
    MEMFreeToExpHeap(gHeap, b);
    return 1;
}

/* rJ fn_800785FC (heap create at `heap`): blocks lent to an old heap at that address die
   with it */
extern "C" void fe10_heap_overflow_drop(void* heap) {
    std::lock_guard<std::mutex> g(gMu);
    if (!gHeap || gBlocks.empty()) return;
    uint32_t h = wii(heap);
    for (auto it = gBlocks.begin(); it != gBlocks.end();) {
        Block* b = (Block*)*it;
        if (b->owner == h) {
            gUsed -= (uint32_t)b->size;
            MEMFreeToExpHeap(gHeap, b);
            it = gBlocks.erase(it);
        } else {
            ++it;
        }
    }
}

/* the game heap an overflow block holding Wii address `a` was lent to, or 0 (not an overflow
   block); rE fn_800F7890.cpp fe10_bm_heap_reset */
extern "C" uint32_t fe10_heap_overflow_owner_of(uint32_t a) {
    std::lock_guard<std::mutex> g(gMu);
    for (uint8_t* p : gBlocks) {
        const Block* b = (const Block*)p;
        uint32_t lo = wii(p);
        if (a >= lo && a < lo + (uint32_t)b->size) return b->owner;
    }
    return 0;
}

/* current / peak overflow use in bytes (diagnostics) */
extern "C" void fe10_heap_overflow_stats(uint64_t* used, uint64_t* peak) {
    if (used) *used = gUsed;
    if (peak) *peak = gPeak;
}

/* rI fn_8023F0C8 (the game's MEM2 file cache heap, lbl_804CBF90, is created): with battle
   models on the map the cache gets 64 MB more behind the Wii's MEM2 (0x94000000..). The
   battle model packs are bigger than the map ones; when the Wii-sized cache had no block left,
   the loader decompressed into a NULL buffer (crash in rF fn_8017F4C8 on the decompression
   thread). The region keeps the MEM2 tag 0x9xxxxxxx, so frees go to the same heap. */
extern "C" void fe10_expheap_add(MEMiHeapHead* heap, void* start, uint32_t size);
extern "C" int fe10_setting_bool(const char* key, int def);
extern "C" void fe10_mem2_extend(void* heap) {
    const char* env = getenv("FE10_BATTLE_MODELS");
    bool on = env ? atoi(env) != 0 : fe10_setting_bool("map.battle_models_on_map", 1) != 0;
    if (!on || !heap) return;
    constexpr uint32_t lo = 0x94000000u, size = 0x04000000u;
#ifdef _WIN32
    if (!VirtualAlloc((void*)(fe10_win + lo), size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) {
        fprintf(stderr, "fe10: MEM2 file cache extension VirtualAlloc failed (%lu)\n", (unsigned long)GetLastError());
        return;
    }
#else
    if (mprotect((void*)(fe10_win + lo), size, PROT_READ | PROT_WRITE)) {
        perror("fe10: MEM2 file cache extension");
        return;
    }
#endif
    fe10_expheap_add((MEMiHeapHead*)heap, FE10_WII(lo), size);
    fprintf(stderr, "fe10: MEM2 file cache +%u MB (battle models on the map)\n", size >> 20);
}
