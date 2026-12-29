/* P4 debugging: consistency check of the game's own heaps (rJ fn_80077F98.cpp, Wii layout:
   Heap {magic, name[12], below @0x10, used @0x14, free @0x18, size @0x1C}, Block {prev @0x08,
   next @0x0C, size @0x10, heap @0x14}, links = 32-bit window addresses). FE10_HEAPCHECK=1:
   every frame (gx_aurora.cpp) / every retrace wait, walk both lists of every heap in
   lbl_803CD868[16] and report the first inconsistency with the bytes around it. */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#include <execinfo.h>
#endif
#include <algorithm>
#include <vector>

#ifdef _WIN32
static void* fe10_dlsym_self(const char* name) {
    return (void*)GetProcAddress(GetModuleHandleA(nullptr), name);
}
#else
static void* fe10_dlsym_self(const char* name) {
    return dlsym(RTLD_DEFAULT, name);
}
#endif

extern "C" uintptr_t fe10_win;
/* FE10_HEAPCHECK=2 (nodeOpCallOnce): the process script and function that ran last */
extern "C" { const void* fe10_hc_script; const void* fe10_hc_fn; int fe10_hc_level; }

static const uint8_t* W(uint32_t v) { return v ? (const uint8_t*)(fe10_win + v) : nullptr; }
static uint32_t ld(const uint8_t* p, int o) { return *(const uint32_t*)(p + o); }

static bool checkList(const uint8_t* h, uint32_t lo, uint32_t hi, int off, const char* what, int frame) {
    uint32_t prev = 0;
    int n = 0;
    for (uint32_t b = ld(h, off); b; b = ld(W(b), 0xC)) {
        const uint8_t* p = W(b);
        int32_t size = (int32_t)ld(p, 0x10);
        if (size < 0) size = -size;   /* blocks allocated from the top keep a negative size */
        bool bad = b < lo || b >= hi || (b & 0x1F) || ld(p, 8) != prev || size <= 0 || (uint32_t)size > hi - lo ||
                   (size & 0x1F);
        if (bad || ++n > 100000) {
            if (fe10_hc_fn) {
#ifdef _WIN32
                fprintf(stderr, "fe10: HEAPCHECK after process script %p call %p\n", fe10_hc_script, fe10_hc_fn);
#else
                Dl_info di{};
                fprintf(stderr, "fe10: HEAPCHECK after process script %p call %s\n", fe10_hc_script,
                        dladdr(fe10_hc_fn, &di) && di.dli_sname ? di.dli_sname : "?");
#endif
            }
            if (fe10_hc_level >= 3) {
                void* bt[20];
#ifdef _WIN32
                USHORT k = CaptureStackBackTrace(0, 20, bt, nullptr);
                fprintf(stderr, "fe10: HEAPCHECK call stack (%u frames):\n", (unsigned)k);
                for (USHORT fi = 0; fi < k; fi++) fprintf(stderr, "  #%u %p\n", (unsigned)fi, bt[fi]);
#else
                int k = backtrace(bt, 20);
                fprintf(stderr, "fe10: HEAPCHECK call stack:\n");
                backtrace_symbols_fd(bt, k, 2);
#endif
            }
            fprintf(stderr, "fe10: HEAPCHECK frame %d heap %.12s (%#x..%#x) %s list: block %#x after %#x: prev %#x next %#x size %#x heap %#x\n",
                    frame, (const char*)h + 4, lo, hi, what, b, prev, b >= lo && b < hi ? ld(p, 8) : 0,
                    b >= lo && b < hi ? ld(p, 0xC) : 0, size, b >= lo && b < hi ? ld(p, 0x14) : 0);
            if (b >= lo && b < hi) {
                for (int i = -0x40; i < 0x40; i += 16) {
                    fprintf(stderr, "   %08x:", b + i);
                    for (int j = 0; j < 16; j++) fprintf(stderr, " %02x", p[i + j]);
                    fprintf(stderr, "\n");
                }
            }
            if (b >= lo && b < hi) {   /* a table of 8-byte host pointers over the header? */
                const uint64_t* q = (const uint64_t*)p;
                if ((q[0] >> 32) == (fe10_win >> 32)) {
                    const uint64_t* st = q;
                    while ((st[-1] >> 32) == (fe10_win >> 32)) st--;
                    const uint64_t* en = q;
                    while ((en[0] >> 32) == (fe10_win >> 32)) en++;
                    fprintf(stderr, "  host-pointer table %#x..%#x (%ld entries), first -> %#x, last -> %#x\n",
                            (uint32_t)((uintptr_t)st - fe10_win), (uint32_t)((uintptr_t)en - fe10_win), (long)(en - st),
                            (uint32_t)st[0], (uint32_t)en[-1]);
                    const uint8_t* o = (const uint8_t*)(uintptr_t)st[0];
                    for (int i = 0; i < 0xC0; i += 16) {
                        fprintf(stderr, "   obj %08x:", (uint32_t)((uintptr_t)o - fe10_win) + i);
                        for (int j = 0; j < 16; j++) fprintf(stderr, " %02x", o[i + j]);
                        fprintf(stderr, "\n");
                    }
                }
            }
            {   /* the used block just below the bad one */
                uint32_t best = 0;
                for (uint32_t u = ld(h, 0x14); u && u >= lo && u < hi; u = ld(W(u), 0xC))
                    if (u < b && u > best) best = u;
                if (best) {
                    const uint8_t* q = W(best);
                    int32_t sz = (int32_t)ld(q, 0x10);
                    fprintf(stderr, "  used block below: %#x size %#x (ends %#x); data:", best, sz, best + (sz < 0 ? -sz : sz));
                    for (int j = 0; j < 32; j++) fprintf(stderr, " %02x", q[0x20 + j]);
                    fprintf(stderr, "\n");
                }
            }
            if (prev && false) {
                const uint8_t* q = W(prev);
                fprintf(stderr, "  previous block %#x size %#x, bytes before the bad header:\n", prev, ld(q, 0x10));
                if (b >= lo && b < hi) {
                    for (int i = -0x40; i < 0x20; i += 16) {
                        fprintf(stderr, "   %08x:", b + i);
                        for (int j = 0; j < 16; j++) fprintf(stderr, " %02x", p[i + j]);
                        fprintf(stderr, "\n");
                    }
                }
            }
            return false;
        }
        prev = b;
    }
    return true;
}

/* FE10_HEAPCHECK=2: also after every process script call (nodeOpCallOnce); the report then names
   the process (script, function) that ran last */
extern "C" void fe10_heapcheck(int frame) {
    static int on = getenv("FE10_HEAPCHECK") ? (fe10_hc_level = atoi(getenv("FE10_HEAPCHECK")), 1) : 0;
    static bool reported;
    if (!on || reported) return;
    static uint8_t** heaps = (uint8_t**)fe10_dlsym_self("lbl_803CD868");
    if (!heaps) {
        fprintf(stderr, "fe10: HEAPCHECK: lbl_803CD868 not found\n");
        reported = true;
        return;
    }
    static int once = (fprintf(stderr, "fe10: HEAPCHECK on, heap table %p\n", (void*)heaps), 0);
    (void)once;
    static uint8_t** extra = (uint8_t**)fe10_dlsym_self("lbl_804CB5B0");   /* the GActor heap */
    for (int i = 0; i < 17; i++) {
        const uint8_t* h = i < 16 ? heaps[i] : (extra ? *extra : nullptr);
        if (!h || (uintptr_t)h < fe10_win || (uintptr_t)h >= fe10_win + 0x100000000ull) continue;
        uint32_t lo = (uint32_t)((uintptr_t)h - fe10_win), hi = lo + ld(h, 0x1C) + 0x40;
        if (!checkList(h, lo, hi, 0x18, "free", frame) || !checkList(h, lo, hi, 0x14, "used", frame)) {
            reported = true;
            return;
        }
        /* overlap: every block of both lists, sorted by address, must end before the next */
        static std::vector<std::pair<uint32_t, uint32_t>> v;
        v.clear();
        for (int off : {0x14, 0x18})
            for (uint32_t b = ld(h, off); b; b = ld(W(b), 0xC)) {
                int32_t sz = (int32_t)ld(W(b), 0x10);
                v.push_back({b, (uint32_t)(sz < 0 ? -sz : sz)});
            }
        std::sort(v.begin(), v.end());
        for (size_t k = 1; k < v.size(); k++) {
            if (v[k - 1].first + v[k - 1].second > v[k].first) {
                fprintf(stderr, "fe10: HEAPCHECK frame %d heap %.12s: block %#x size %#x overlaps block %#x\n", frame,
                        (const char*)h + 4, v[k - 1].first, v[k - 1].second, v[k].first);
                if (fe10_hc_level >= 3) {
                    void* bt[20];
#ifdef _WIN32
                    USHORT nb = CaptureStackBackTrace(0, 20, bt, nullptr);
                    for (USHORT fi = 0; fi < nb; fi++) fprintf(stderr, "  #%u %p\n", (unsigned)fi, bt[fi]);
#else
                    int nb = backtrace(bt, 20);
                    backtrace_symbols_fd(bt, nb, 2);
#endif
                }
                reported = true;
                return;
            }
        }
    }
}
