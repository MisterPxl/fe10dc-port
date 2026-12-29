/* heapover.cpp: overflow memory for the game's own heaps (rJ heapAllocBestFit / heapAllocFromTail).
 *
 * The game stacks 16 named heaps over the MEM1 arena with fixed sizes made for the Wii's 24 MB.
 * Mods that load bigger data (battle models on the map: ~300 KB of skinning buffers per unit,
 * docs/port/BATTLE_MODELS.md) run them out; on the Wii the allocator then calls the fatal
 * out-of-memory handler. On the host a failed allocation takes a block from a separate region
 * of the game window instead (0x40000000.., 256 MB, committed on first use; 0x50000000.. on
 * Windows, where fe10_host.exe itself is linked at 0x40000000), with the same
 * 32-byte block header so callers see a normal block. The header marks it: heap = the region
 * base (no game heap lives there), +0x04 = the game heap it was meant for. gameHeapFree (free)
 * returns such blocks here; when a game heap is created again at an address (heapCreate,
 * chapter changes rebuild the heap stack), the overflow blocks of the old heap there are freed.
 */
#include <stdint.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <psapi.h>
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
extern void (*fe10_on_mem_free)(const void* p, uint32_t size);   /* os_mem.c */
}

namespace {
#ifdef FE10_LOWWIN
constexpr uint32_t kLo = 0x50000000u;   /* 0x40000000.. holds the .exe / ELF image (--image-base) */
#else
constexpr uint32_t kLo = 0x40000000u;
#endif
constexpr uint32_t kSize = 0x10000000u;
constexpr uint32_t kMem2ExtLo = 0x94000000u, kMem2ExtSize = 0x04000000u;
#ifdef _WIN32
/* Commit a region reserved by fe10_heapover_reserve; reserve it here if that failed. */
bool winCommit(uint32_t lo, uint32_t size) {
    void* p = (void*)(fe10_win + lo);
    return VirtualAlloc(p, size, MEM_COMMIT, PAGE_READWRITE) == p ||
           VirtualAlloc(p, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) == p;
}
#endif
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
    if (!winCommit(kLo, kSize)) {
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

/* rJ heapAllocBestFit / heapAllocFromTail when the heap has no block of `size` bytes (header included):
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

/* rJ gameHeapFree (free): 1 if the block (its header) came from the overflow region. Called first
   for every block the game frees, so the hook of the renderer covers the game heaps too. */
extern "C" int fe10_heap_overflow_free(void* header) {
    if (fe10_on_mem_free && header) {
        const int32_t n = ((const Block*)header)->size;   /* negative while in use (game heaps) */
        fe10_on_mem_free((const Block*)header + 1, (uint32_t)(n < 0 ? -n : n));
    }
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

/* rJ heapCreate (heap create at `heap`): blocks lent to an old heap at that address die
   with it */
extern "C" void fe10_heap_overflow_drop(void* heap) {
    if (fe10_on_mem_free) fe10_on_mem_free(nullptr, 0);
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

/* rI fileTableInit (the game's MEM2 file cache heap, lbl_804CBF90, is created): with battle
   models on the map the cache gets 64 MB more behind the Wii's MEM2 (0x94000000..). The
   battle model packs are bigger than the map ones; when the Wii-sized cache had no block left,
   the loader decompressed into a NULL buffer (crash in rF decompressLz77Stream on the decompression
   thread). The region keeps the MEM2 tag 0x9xxxxxxx, so frees go to the same heap. */
extern "C" void fe10_expheap_add(MEMiHeapHead* heap, void* start, uint32_t size);
extern "C" int fe10_setting_bool(const char* key, int def);
extern "C" void fe10_mem2_extend(void* heap) {
    const char* env = getenv("FE10_BATTLE_MODELS");
    bool on = env ? atoi(env) != 0 : fe10_setting_bool("map.battle_models_on_map", 1) != 0;
    if (!on || !heap) return;
    constexpr uint32_t lo = kMem2ExtLo, size = kMem2ExtSize;
#ifdef _WIN32
    if (!winCommit(lo, size)) {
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

#if defined(__linux__) && defined(FE10_LOWWIN)
/* Linux: as on Windows, os_min.cpp maps the window region by region; both regions are reserved
   at start (PROT_NONE, MAP_FIXED_NOREPLACE) and made writable on first use (mprotect above) */
extern "C" void fe10_heapover_reserve(void) {
    const uint32_t regions[][2] = {{kLo, kSize}, {kMem2ExtLo, kMem2ExtSize}};
    for (const auto& r : regions) {
        void* p = (void*)(fe10_win + r[0]);
        void* got = mmap(p, r[1], PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
        if (got != p) {
            fprintf(stderr, "fe10: cannot reserve %#x..%#x of the game window (got %p, %s)\n", r[0], r[0] + r[1], got, strerror(errno));
            if (got != MAP_FAILED) munmap(got, r[1]);
        }
    }
}
#endif

#ifdef _WIN32
/* Windows: os_min.cpp maps the game window region by region (FE10_WIN_BASE 0, no 4 GB
   reservation). The overflow region first sat at 0x40000000, where fe10_host.exe is linked, so
   committing it failed with ERROR_INVALID_ADDRESS (487) as soon as a mod overflowed a game heap
   (all four mods of make_mods.ps1 on the Prologue map: exit 3). It now sits at 0x50000000, and
   both regions are reserved at start (fe10_host_init) so that no later allocation of the process
   (GPU driver, mod textures) can take them; they are committed on first use. */
extern "C" void fe10_heapover_reserve(void) {
    /* called by fe10_win_hold (os_min.cpp) at the very start, before the setup pages' GPU
       allocations, and again by fe10_host_init: once is enough */
    static bool sDone;
    if (sDone) return;
    sDone = true;
    const uint32_t regions[][2] = {{kLo, kSize}, {kMem2ExtLo, kMem2ExtSize}};
    for (const auto& r : regions) {
        void* p = (void*)(fe10_win + r[0]);
        if (VirtualAlloc(p, r[1], MEM_RESERVE, PAGE_NOACCESS) == p) continue;
        fprintf(stderr, "fe10: cannot reserve %#x..%#x of the game window (%lu); in use:\n", r[0], r[0] + r[1],
                (unsigned long)GetLastError());
        for (uintptr_t a = fe10_win + r[0], e = a + r[1]; a < e;) {   /* what holds it */
            MEMORY_BASIC_INFORMATION mi;
            if (!VirtualQuery((void*)a, &mi, sizeof mi)) break;
            if (mi.State != MEM_FREE) {
                char mod[MAX_PATH] = "";
                GetMappedFileNameA(GetCurrentProcess(), mi.AllocationBase, mod, sizeof mod);
                fprintf(stderr, "fe10:   %p..%p alloc %p type %#lx %s\n", mi.BaseAddress,
                        (void*)((uintptr_t)mi.BaseAddress + mi.RegionSize), mi.AllocationBase,
                        (unsigned long)mi.Type, mod);
            }
            a = (uintptr_t)mi.BaseAddress + mi.RegionSize;
        }
    }
}
#endif
