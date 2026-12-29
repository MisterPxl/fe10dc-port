/* os_min.cpp: the minimum of OS / MEM / runtime the M1 game code calls, for the host.
 *
 * - The 4 GB game window (fe10_win) that makes 32-bit pointer slots work, and the
 *   OS arena inside it (OSGetArenaLo/Hi).
 * - Library functions the game calls by address name (fn_8xxxxxxx >= 0x8028BC54,
 *   names from lib/map.json): mutex stubs, MEM unit heap, MEM list walk, expanded-heap
 *   allocation, __construct_new_array, strcmp/strncpy.
 * - Host objects for game globals that are C++ objects with a vtable (lock objects):
 *   their vptr must be a host vtable, so they are defined here instead of generated.
 *
 * Each implementation is the documented SDK behaviour reduced to what M1 needs, not a
 * port of the SDK source (see docs/port/M1_NOTES.md).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <mutex>
#include <string>
#include <vector>
#include <unordered_map>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dbghelp.h>
#include <tlhelp32.h>
#include <signal.h>
#include <map>
#include <vector>
#include <algorithm>
#include <Zydis/Zydis.h>
#elif defined(__linux__)
/* Linux x86-64 (docs/port/LINUX.md): the Windows memory model (window at 0, executable linked
   at 0x40000000) and the Windows fault emulation (Zydis), driven by POSIX signals. The Win32
   names the emulation uses (CONTEXT, EXCEPTION_POINTERS, ...) are small local structs filled
   from and written back to the signal's ucontext. */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <dlfcn.h>
#include <sys/mman.h>
#include <signal.h>
#include <ucontext.h>
#include <errno.h>
#include <execinfo.h>
#include <unistd.h>
#include <map>
#include <vector>
#include <algorithm>
#include <Zydis/Zydis.h>
#define FE10_LINUX_X64 1
typedef uint64_t DWORD64;
typedef uint32_t DWORD;
typedef uintptr_t ULONG_PTR;
typedef long LONG;
struct M128A { uint64_t Low; int64_t High; };
struct XSAVE_FORMAT_LX { M128A XmmRegisters[16]; };
struct CONTEXT {
    DWORD64 Rax, Rcx, Rdx, Rbx, Rsp, Rbp, Rsi, Rdi, R8, R9, R10, R11, R12, R13, R14, R15, Rip;
    DWORD EFlags;
    XSAVE_FORMAT_LX FltSave;
};
struct EXCEPTION_RECORD {
    DWORD ExceptionCode;
    DWORD NumberParameters;
    void* ExceptionAddress;
    ULONG_PTR ExceptionInformation[2];
};
struct EXCEPTION_POINTERS { EXCEPTION_RECORD* ExceptionRecord; CONTEXT* ContextRecord; };
typedef EXCEPTION_POINTERS* PEXCEPTION_POINTERS;
#define EXCEPTION_ACCESS_VIOLATION 0xC0000005u
#define EXCEPTION_INT_DIVIDE_BY_ZERO 0xC0000094u
#else
#include <dlfcn.h>
#include <sys/mman.h>
#include <signal.h>
#include <sys/ucontext.h>
#include <execinfo.h>
#include <unistd.h>
#include <mach/mach.h>
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
/* iOS SDK: no mach_vm.h; vm_remap is the same call with 64-bit vm_address_t on arm64 */
#define FE10_VM_ADDR vm_address_t
#define mach_vm_remap vm_remap
#else
#include <mach/mach_vm.h>
#define FE10_VM_ADDR mach_vm_address_t
#endif
#include <mach-o/dyld.h>
#include <mach-o/getsect.h>
#endif

#include "fe10/disc_image.h"
#include "fe10/host.h"

/* ASan does not know the window (it is mmap'ed). In sanitizer builds the host part of
   the window (file buffers, SDK heaps) starts poisoned and each fe10_alloc block is
   unpoisoned with a poisoned red zone after it. The game's own heap (OS arena) is not
   poisoned: its block allocator legitimately writes its free space. */
#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#include <sanitizer/asan_interface.h>
#define FE10_POISON(p, n) ASAN_POISON_MEMORY_REGION(p, n)
#define FE10_UNPOISON(p, n) ASAN_UNPOISON_MEMORY_REGION(p, n)
#define FE10_REDZONE 64
#endif
#include "fe10/names.h"
#endif
#ifndef FE10_POISON
#define FE10_POISON(p, n) ((void)0)
#define FE10_UNPOISON(p, n) ((void)0)
#define FE10_REDZONE 0
#endif

extern "C" {

uintptr_t fe10_win;
#if defined(_WIN32) || defined(FE10_LINUX_X64)
uintptr_t fe10_text_lo, fe10_text_hi;
#endif
uint32_t fe10_gqr[8];       /* Gekko GQR0-7 (fe10/gekko.h) */
static uint8_t* sBump;      /* host allocator for SDK heaps (exp heap) */
static uint8_t* sBumpEnd;

#ifdef _WIN32
static std::mutex sSymMu;
static bool sSymInited = false;
static void ensureSyms(void) {
    if (!sSymInited) {
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
        SymInitialize(GetCurrentProcess(), NULL, TRUE);
        sSymInited = true;
    }
}
static bool winLookupSym(uintptr_t addr, char* outName, size_t outCap, uintptr_t* outDisp) {
    std::lock_guard<std::mutex> g(sSymMu);
    ensureSyms();
    alignas(SYMBOL_INFO) uint8_t buf[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO* sym = (SYMBOL_INFO*)buf;
    memset(sym, 0, sizeof(SYMBOL_INFO));
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    DWORD64 disp = 0;
    if (SymFromAddr(GetCurrentProcess(), (DWORD64)addr, &disp, sym)) {
        snprintf(outName, outCap, "%s", sym->Name);
        if (outDisp) *outDisp = (uintptr_t)disp;
        return true;
    }
    snprintf(outName, outCap, "?");
    if (outDisp) *outDisp = 0;
    return false;
}
static void printBacktrace(void) {
    void* bt[64];
    USHORT n = CaptureStackBackTrace(1, 64, bt, NULL);
    for (USHORT i = 0; i < n; i++) {
        char name[256];
        uintptr_t disp = 0;
        if (winLookupSym((uintptr_t)bt[i], name, sizeof name, &disp))
            fprintf(stderr, "  #%02u %p %s+%#llx\n", (unsigned)i, bt[i], name, (unsigned long long)disp);
        else
            fprintf(stderr, "  #%02u %p\n", (unsigned)i, bt[i]);
    }
}
#endif

#ifdef FE10_LINUX_X64
/* the Windows helpers' names, on dladdr / backtrace (symbols of the executable need -rdynamic) */
static bool winLookupSym(uintptr_t addr, char* outName, size_t outCap, uintptr_t* outDisp) {
    Dl_info di;
    if (dladdr((void*)addr, &di) && di.dli_sname) {
        snprintf(outName, outCap, "%s", di.dli_sname);
        if (outDisp) *outDisp = addr - (uintptr_t)di.dli_saddr;
        return true;
    }
    snprintf(outName, outCap, "?");
    if (outDisp) *outDisp = 0;
    return false;
}
static void printBacktrace(void) {
    void* bt[64];
    int n = backtrace(bt, 64);
    backtrace_symbols_fd(bt, n, 2);
}
#endif

#ifdef _WIN32
/* FE10_TRACE_EXIT=1: print who ends the process (an exit inside a DLL leaves no other trace). A TLS
   callback runs on the thread that called ExitProcess */
static void NTAPI exitTrace(PVOID, DWORD why, PVOID) {
    if (why != DLL_PROCESS_DETACH || !getenv("FE10_TRACE_EXIT")) return;
    fprintf(stderr, "fe10: process exit, backtrace:\n");
    printBacktrace();
    fflush(stderr);
}
extern "C" __attribute__((section(".CRT$XLY"), used)) const PIMAGE_TLS_CALLBACK fe10_exit_trace_cb = exitTrace;
#endif

void fe10_p32_fail(const void* p) {
    fprintf(stderr, "fe10: pointer %p is outside the 32-bit game window [%#llx, +4G)\n", p,
            (unsigned long long)fe10_win);
#ifdef _WIN32
    printBacktrace();
#else
    void* bt[64];
    int n = backtrace(bt, 64);
    backtrace_symbols_fd(bt, n, 2);
#endif
    abort();
}

/* Abort-on-call stubs (generated) land here. Default: report with a backtrace and abort.
   FE10_STUB_CONTINUE=1: log each stub once and return 0 (to see how far a run gets). */
void fe10_stub_called(const char* name) {
    static const char* seen[4096];
    static int nseen;
    if (getenv("FE10_STUB_CONTINUE")) {
        for (int i = 0; i < nseen; i++)
            if (seen[i] == name) return;
        if (nseen < 4096) seen[nseen++] = name;
        fprintf(stderr, "fe10: stub %s called (continuing)\n", name);
        return;
    }
    fprintf(stderr, "fe10: unimplemented function %s called\n", name);
#ifdef _WIN32
    printBacktrace();
#else
    void* bt[64];
    int n = backtrace(bt, 64);
    backtrace_symbols_fd(bt, n, 2);
#endif
    abort();
}

/* Stubs of SDK groups that are not needed to boot (generated as "inert", gen_data.py
   INERT_RE): log once and return 0. FE10_STUB_STRICT=1: abort like the other stubs. */
void fe10_stub_inert(const char* name) {
    static const char* seen[4096];
    static int nseen;
    if (getenv("FE10_STUB_STRICT")) {
#ifdef _WIN32
        _putenv_s("FE10_STUB_CONTINUE", "");
#else
        unsetenv("FE10_STUB_CONTINUE");
#endif
        fe10_stub_called(name);
        return;
    }
    for (int i = 0; i < nseen; i++)
        if (seen[i] == name) return;
    if (nseen < 4096) seen[nseen++] = name;
    fprintf(stderr, "fe10: inert stub %s (returns 0)\n", name);
}

/* P4: literal hardware-register accesses of game code (0xCC00xxxx: the GX write-gather pipe at
   0xCC008000 and the CP/PE/VI/PI registers) hit the host's __PAGEZERO. The fault handler
   decodes the arm64 load/store, emulates it and resumes after the instruction:
   stores to the pipe go to fe10_wgpipe_write (the GX layer: Aurora's FIFO, or dropped),
   other register stores are ignored, loads return 0. */
extern "C" __attribute__((weak)) void fe10_wgpipe_write(unsigned size, unsigned long long v) { (void)size; (void)v; }
#if defined(__aarch64__) && defined(__APPLE__)
/* FE10_TRACE_WGPIPE=1: count the pipe stores that take this fault path per code site and print
   the sites at exit (candidates for fe10/wgpipe.h, which skips the fault) */
static uintptr_t sPipePc[1024];
static unsigned long long sPipeN[1024];
static void countPipe(uintptr_t pc) {
    unsigned h = (unsigned)(pc >> 2) * 2654435761u >> 22;
    for (unsigned i = 0; i < 1024; i++, h = (h + 1) & 1023) {
        uintptr_t e = __atomic_load_n(&sPipePc[h], __ATOMIC_RELAXED);
        if (!e && __atomic_compare_exchange_n(&sPipePc[h], &e, pc, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) e = pc;
        if (e == pc) { __atomic_fetch_add(&sPipeN[h], 1, __ATOMIC_RELAXED); return; }
    }
}
extern "C" void fe10_wgpipe_report(void) {
    {
        if (!getenv("FE10_TRACE_WGPIPE")) return;
        struct { const char* fn; unsigned long long n; } f[1024];
        int nf = 0;
        unsigned long long tot = 0;
        for (int i = 0; i < 1024; i++) {
            if (!sPipePc[i]) continue;
            Dl_info di;
            const char* fn = dladdr((void*)sPipePc[i], &di) && di.dli_sname ? di.dli_sname : "?";
            int j = 0;
            while (j < nf && strcmp(f[j].fn, fn)) j++;
            if (j == nf) { f[nf].fn = fn; f[nf].n = 0; nf++; }
            f[j].n += sPipeN[i];
            tot += sPipeN[i];
        }
        fprintf(stderr, "fe10: wgpipe fault stores: %llu total\n", tot);
        for (int k = 0; k < nf; k++)
            for (int j = k + 1; j < nf; j++)
                if (f[j].n > f[k].n) { auto t = f[k]; f[k] = f[j]; f[j] = t; }
        for (int k = 0; k < nf; k++) fprintf(stderr, "fe10: wgpipe %12llu %s\n", f[k].n, f[k].fn);
    }
}
static bool emulateHw(siginfo_t* si, void* ucv) {
    uintptr_t a = (uintptr_t)(si ? si->si_addr : 0);
    /* an instruction fetch fault (a call through a bad code pointer): nothing to emulate, and
       reading the instruction at pc would fault again inside the handler */
    if (ucv && a == (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__pc) return false;
    /* P4: a sign-extended Wii address (an s32 that held a pointer, converted to a pointer by C)
       is the same access; FE10_TRACE_RAWPTR=1 logs each code site once (to fix the draft) */
    if ((a >> 32) == 0xFFFFFFFFu && (uint32_t)a >= 0x80000000u) {
        if (getenv("FE10_TRACE_RAWPTR")) {
            static uintptr_t seen[256];
            static int nseen;
            uintptr_t pc = ucv ? (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__pc : 0;
            bool found = false;
            for (int i = 0; i < nseen; i++) found |= seen[i] == pc;
            if (!found && nseen < 256) {
                seen[nseen++] = pc;
                Dl_info di;
                if (dladdr((void*)pc, &di) && di.dli_sname)
                    fprintf(stderr, "fe10: sign-extended Wii address %#lx used at %s+%#lx\n", (unsigned long)a,
                            di.dli_sname, (unsigned long)(pc - (uintptr_t)di.dli_saddr));
            }
        }
        a = (uint32_t)a;
    }
    /* P4: literal Wii RAM addresses (OS globals at 0x800000xx, uncached mirrors) used without
       the window base: the access goes to the window */
    bool ram = (a >= 0x80000000u && a < 0x81800000u) || (a >= 0x90000000u && a < 0x94000000u) ||
               (a >= 0xC0000000u && a < 0xC1800000u);
    /* the wide area (host vtable images, widened data: gen_data WIDE_BASE..WIDE_END) without the
       window base: typically a clang `virtual` call on an object with a 32-bit MWCC vptr (the vptr
       word read as an 8-byte pointer, upper half 0). Emulated as the window access, reported once
       per code site so the class can be converted (tools/port/vconv.py --force) */
    if (a >= 0x84000000u && a < 0x88000000u) {
        ram = true;
        if (ucv) {
            static uintptr_t seenw[64];
            static int nseenw;
            uintptr_t pc = (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__pc;
            bool found = false;
            for (int i = 0; i < nseenw; i++) found |= seenw[i] == pc;
            if (!found && nseenw < 64) {
                seenw[nseenw++] = pc;
                Dl_info di;
                uintptr_t lr = (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__lr;
                Dl_info dl;
                fprintf(stderr, "fe10: raw wide-area access %#lx at %s+%#lx (caller %s): clang vcall on an MWCC object?\n",
                        (unsigned long)a, dladdr((void*)pc, &di) && di.dli_sname ? di.dli_sname : "?",
                        (unsigned long)(pc - (uintptr_t)di.dli_saddr), dladdr((void*)lr, &dl) && dl.dli_sname ? dl.dli_sname : "?");
            }
        }
    }
    /* P4: a NULL pointer plus a small offset (the game reads through a null record pointer, e.g.
       unitAnimSetName reading job +0x18 -> 0 +0x24 for non-laguz classes). On the Wii such a read
       does not fault (Dolphin returns 0); here it reads the zero-filled window page at that
       offset (a zero page) and writes are discarded. Reported once per code site. */
    /* from 0x4: the game also reads NULL+4/+8 (Hammerne: the item "unit" has no army, AuraOn reads
       team+8 -> address 8, which reads 0 on the Wii/Dolphin); a plain NULL+0 read still crashes */
    bool low = (a >= 0x4 && a < 0x10000u) || (a - fe10_win >= 0x4 && a - fe10_win < 0x10000u);
    if (low && a >= fe10_win) a -= fe10_win;
    if (low && ucv) {
        static uintptr_t seen[64];
        static int nseen;
        uintptr_t pc = (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__pc;
        bool found = false;
        for (int i = 0; i < nseen; i++) found |= seen[i] == pc;
        if (!found && nseen < 64) {
            seen[nseen++] = pc;
            Dl_info di;
            if (dladdr((void*)pc, &di) && di.dli_sname)
                fprintf(stderr, "fe10: null-page access %#lx at %s+%#lx (emulated as a read of 0)\n", (unsigned long)a,
                        di.dli_sname, (unsigned long)(pc - (uintptr_t)di.dli_saddr));
            static int bt = -1;   /* FE10_NULLPAGE_BT=1: also the callers (frame-pointer chain) */
            if (bt < 0) bt = getenv("FE10_NULLPAGE_BT") != nullptr;
            if (bt) {
                uintptr_t fp = (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__fp;
                uintptr_t lr = (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__lr;
                for (int k = 0; k < 8 && lr; k++) {
                    Dl_info dj;
                    if (dladdr((void*)lr, &dj) && dj.dli_sname)
                        fprintf(stderr, "fe10:   caller %s+%#lx\n", dj.dli_sname, (unsigned long)(lr - (uintptr_t)dj.dli_saddr));
                    if (!fp || fp & 7) break;
                    lr = ((uintptr_t*)fp)[1];
                    fp = ((uintptr_t*)fp)[0];
                }
            }
        }
        ram = true;
    }
    if (!ucv || (!ram && (a < 0xCC000000u || a >= 0xCD000000u))) return false;
    ucontext_t* uc = (ucontext_t*)ucv;
    __darwin_arm_thread_state64& ts = uc->uc_mcontext->__ss;
    uint32_t in = *(const uint32_t*)(uintptr_t)ts.__pc;
    unsigned size = in >> 30, V = (in >> 26) & 1, opc = (in >> 22) & 3, Rn = (in >> 5) & 31, Rt = in & 31;
    bool wb = false;
    long long off = 0;
    if ((in & 0x3B000000u) == 0x39000000u) {            /* unsigned immediate */
    } else if ((in & 0x3B200000u) == 0x38000000u) {     /* unscaled / pre / post index */
        unsigned m = (in >> 10) & 3;
        if (m == 1 || m == 3) { wb = true; off = (long long)((int32_t)(in << 11) >> 23); }
    } else if ((in & 0x3B200C00u) == 0x38200800u) {     /* register offset */
    } else {
        return false;
    }
    bool load;
    unsigned bytes;
    if (V) {
        load = opc & 1;
        bytes = (opc & 2) ? 16 : 1u << size;
    } else {
        load = opc != 0;
        bytes = 1u << size;
    }
    if (ram) {
        static uint8_t sNullPage[0x10010];   /* reads of NULL + offset see zeros (writes are discarded on the next read) */
        uint8_t* m = low ? (memset(sNullPage, 0, sizeof sNullPage), sNullPage + a)
                         : (uint8_t*)(fe10_win + (a >= 0xC0000000u ? a - 0x40000000u : a));
        if (load) {
            if (V) {
                memset(&uc->uc_mcontext->__ns.__v[Rt], 0, sizeof(uc->uc_mcontext->__ns.__v[Rt]));
                memcpy(&uc->uc_mcontext->__ns.__v[Rt], m, bytes);
            } else if (Rt != 31) {
                uint64_t v = 0;
                memcpy(&v, m, bytes);
                if (opc >= 2 && bytes < 8) {          /* LDRS*: sign-extend (to 64, or 32 for opc 3) */
                    int sh = 64 - 8 * (int)bytes;
                    v = (uint64_t)((int64_t)(v << sh) >> sh);
                    if (opc == 3) v &= 0xFFFFFFFFull;
                }
                ts.__x[Rt] = v;
            }
        } else {
            if (V) memcpy(m, &uc->uc_mcontext->__ns.__v[Rt], bytes);   /* up to 16: `str q0` of a struct copy */
            else {
                uint64_t v = Rt != 31 ? ts.__x[Rt] : 0;
                memcpy(m, &v, bytes);
            }
        }
    } else if (load) {
        if (V) memset(&uc->uc_mcontext->__ns.__v[Rt], 0, sizeof(uc->uc_mcontext->__ns.__v[Rt]));
        else if (Rt != 31) ts.__x[Rt] = 0;
    } else if (a >= 0xCC008000u && a < 0xCC008008u) {
        unsigned long long v = 0;
        if (V) memcpy(&v, &uc->uc_mcontext->__ns.__v[Rt], bytes > 8 ? 8 : bytes);
        else if (Rt != 31) v = ts.__x[Rt];
        if (bytes == 16) bytes = 8;
        static const bool trace = getenv("FE10_TRACE_WGPIPE");
        if (trace) countPipe((uintptr_t)ts.__pc);
        fe10_wgpipe_write(bytes, v);
    }
    if (wb && Rn != 31) ts.__x[Rn] += off;
    ts.__pc += 4;
    return true;
}
#endif

/* Ring of file loader events (FE_EV, src/game/rI_801DD7D4/fn_fe.h), for hangs in fileTableLoad:
   entry address, its flags/refcount at that time, name, a number (message type, flags, result). */
struct FeEvent { const char* what; const uint8_t* e; uint32_t arg, flags; uint16_t rc; char name[0x40]; };
static FeEvent sFeEvents[1024];
static unsigned sFeEventN;
extern "C" void fe10_fe_event(const char* what, const void* e, unsigned arg) {
    FeEvent& v = sFeEvents[__atomic_fetch_add(&sFeEventN, 1u, __ATOMIC_RELAXED) % 1024];
    const uint8_t* p = (const uint8_t*)e;
    v.what = what; v.e = p; v.arg = arg;
    if (!p) return;
    memcpy(v.name, p + 0x0C, 0x3F);
    memcpy(&v.flags, p + 0x50, 4);
    memcpy(&v.rc, p + 0x54, 2);
}
[[maybe_unused]] static void feEventDump(unsigned last) {   /* Windows: wdMain */
    unsigned n = sFeEventN, k = n > last ? n - last : 0;
    for (; k < n; k++) {
        const FeEvent& v = sFeEvents[k % 1024];
        uint32_t now = 0;
        if (v.e) memcpy(&now, v.e + 0x50, 4);
        fprintf(stderr, "fe10: file event %u %-6s %#x arg %#x flags %08x rc %u now %08x %s\n", k, v.what ? v.what : "?",
                (unsigned)(uintptr_t)v.e, v.arg, v.flags, v.rc, now, v.name);
    }
}
extern "C" { const void* fe10_last_proc; uint32_t fe10_last_fn; const void* fe10_last_cmd; uint32_t fe10_last_cmd_word; }

/* FE10_WATCHDOG=S (Windows): when the game thread presents no frame for S seconds, suspend it, print
   a few unwound stacks of it (a loop shows up as the same frames), then exit with code 124. For
   hangs in unattended bot runs, where no debugger is attached. */
#ifdef _WIN32
static volatile LONG sWdTicks;
static HANDLE sWdThread;
static void wdDumpStack(HANDLE th, int sample) {
    CONTEXT ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.ContextFlags = CONTEXT_FULL;
    if (!GetThreadContext(th, &ctx)) {
        fprintf(stderr, "fe10: watchdog: GetThreadContext failed (%lu)\n", GetLastError());
        return;
    }
    fprintf(stderr, "fe10: watchdog sample %d: rip %016llx rsp %016llx rax %016llx rcx %016llx rdx %016llx\n",
            sample, (unsigned long long)ctx.Rip, (unsigned long long)ctx.Rsp, (unsigned long long)ctx.Rax,
            (unsigned long long)ctx.Rcx, (unsigned long long)ctx.Rdx);
    for (int i = 0; i < 48 && ctx.Rip; i++) {
        char name[256];
        uintptr_t disp = 0;
        winLookupSym((uintptr_t)ctx.Rip, name, sizeof name, &disp);
        fprintf(stderr, "  #%02d %016llx %s+%#llx\n", i, (unsigned long long)ctx.Rip, name, (unsigned long long)disp);
        DWORD64 imageBase = 0;
        PRUNTIME_FUNCTION fe = RtlLookupFunctionEntry(ctx.Rip, &imageBase, NULL);
        if (fe) {
            PVOID handlerData = NULL;
            DWORD64 establisher = 0;
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, ctx.Rip, fe, &ctx, &handlerData, &establisher, NULL);
        } else {   /* leaf function: the return address is on top of the stack */
            if (IsBadReadPtr((const void*)ctx.Rsp, 8)) break;
            ctx.Rip = *(const DWORD64*)ctx.Rsp;
            ctx.Rsp += 8;
        }
    }
}
static DWORD WINAPI wdMain(LPVOID arg) {
    const DWORD limitMs = (DWORD)(uintptr_t)arg * 1000;
    LONG last = sWdTicks;
    DWORD still = 0;
    for (;;) {
        Sleep(500);
        LONG now = sWdTicks;
        if (now != last) { last = now; still = 0; continue; }
        if ((still += 500) < limitMs) continue;
        fprintf(stderr, "fe10: watchdog: no frame for %lu s (frame %ld), game thread stacks:\n",
                (unsigned long)(limitMs / 1000), (long)now);
        for (int s = 0; s < 4; s++) {
            if (SuspendThread(sWdThread) == (DWORD)-1) break;
            wdDumpStack(sWdThread, s);
            ResumeThread(sWdThread);
            Sleep(250);
        }
        /* the other threads once each: the game thread often waits for one of them (file loader) */
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snap != INVALID_HANDLE_VALUE) {
            const DWORD pid = GetCurrentProcessId(), me = GetCurrentThreadId(), game = GetThreadId(sWdThread);
            THREADENTRY32 te;
            te.dwSize = sizeof te;
            for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
                if (te.th32OwnerProcessID != pid || te.th32ThreadID == me || te.th32ThreadID == game) continue;
                HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
                if (!h) continue;
                fprintf(stderr, "fe10: watchdog: thread %lu\n", te.th32ThreadID);
                fflush(stderr);
                if (SuspendThread(h) != (DWORD)-1) {
                    wdDumpStack(h, 0);
                    ResumeThread(h);
                }
                CloseHandle(h);
            }
            CloseHandle(snap);
        }
        feEventDump(120);
        if (fe10_last_proc)
            fprintf(stderr, "fe10: last process callback: proc %p script %#x fn %#x\n", fe10_last_proc,
                    *(const uint32_t*)fe10_last_proc, fe10_last_fn);
        if (fe10_last_cmd)
            fprintf(stderr, "fe10: last script command: %p word %#x\n", fe10_last_cmd, fe10_last_cmd_word);
        fflush(stderr);
        _exit(124);
    }
}
#endif

/* FE10_PROFILE=S[,F] (Windows): from presented frame F (default 0) on, sample every thread of the
   process at each Sleep(1) wake-up (1 to 16 ms) for S seconds, then print, for each thread that used at least 2 % of
   one core, its CPU time and the functions most often on top of its stack ("self") and the first
   frame inside fe10_host.exe ("exe", the game or port code that called into a DLL or the
   system). The game keeps running. A sampling profiler without external tools. */
#ifdef _WIN32
static DWORD WINAPI profMain(LPVOID arg) {
    const DWORD secs = (DWORD)(uintptr_t)arg;
    const char* e = getenv("FE10_PROFILE");
    const char* comma = e ? strchr(e, ',') : NULL;
    const LONG startFrame = comma ? atol(comma + 1) : 0;
    while (sWdTicks < startFrame) Sleep(50);
    uintptr_t exeLo = (uintptr_t)GetModuleHandleW(NULL), exeHi = exeLo;
    {
        const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)exeLo;
        const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(exeLo + dos->e_lfanew);
        exeHi = exeLo + nt->OptionalHeader.SizeOfImage;
    }
    struct Th {
        HANDLE h = NULL;
        ULONGLONG cpu0 = 0;
        unsigned n = 0;
        std::map<uintptr_t, unsigned> self, exe;
    };
    std::map<DWORD, Th> ths;
    const DWORD me = GetCurrentThreadId(), pid = GetCurrentProcessId();
    auto cpuOf = [](HANDLE h) -> ULONGLONG {
        FILETIME c, x, k, u;
        if (!GetThreadTimes(h, &c, &x, &k, &u)) return 0;
        return ((ULONGLONG)k.dwHighDateTime << 32 | k.dwLowDateTime) + ((ULONGLONG)u.dwHighDateTime << 32 | u.dwLowDateTime);
    };
    auto refresh = [&]() {
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snap == INVALID_HANDLE_VALUE) return;
        THREADENTRY32 te;
        te.dwSize = sizeof te;
        for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
            if (te.th32OwnerProcessID != pid || te.th32ThreadID == me || ths.count(te.th32ThreadID)) continue;
            HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
            if (!h) continue;
            Th& t = ths[te.th32ThreadID];
            t.h = h;
            t.cpu0 = cpuOf(h);
        }
        CloseHandle(snap);
    };
    fprintf(stderr, "fe10: profile: %lu s from frame %ld\n", (unsigned long)secs, (long)sWdTicks);
    const ULONGLONG t0 = GetTickCount64();
    const LONG f0 = sWdTicks;
    ULONGLONG lastRefresh = 0;
    while (GetTickCount64() - t0 < secs * 1000ull) {
        if (GetTickCount64() - lastRefresh >= 1000) { refresh(); lastRefresh = GetTickCount64(); }
        for (auto& [tid, t] : ths) {
            if (SuspendThread(t.h) == (DWORD)-1) continue;
            CONTEXT ctx;
            memset(&ctx, 0, sizeof ctx);
            ctx.ContextFlags = CONTEXT_FULL;
            if (GetThreadContext(t.h, &ctx)) {
                t.n++;
                t.self[ctx.Rip]++;
                for (int i = 0; i < 24 && ctx.Rip; i++) {   /* first frame inside the exe */
                    if (ctx.Rip >= exeLo && ctx.Rip < exeHi) { t.exe[ctx.Rip]++; break; }
                    DWORD64 base = 0;
                    PRUNTIME_FUNCTION fe = RtlLookupFunctionEntry(ctx.Rip, &base, NULL);
                    if (fe) {
                        PVOID hd = NULL;
                        DWORD64 est = 0;
                        RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, ctx.Rip, fe, &ctx, &hd, &est, NULL);
                    } else {
                        if (IsBadReadPtr((const void*)ctx.Rsp, 8)) break;
                        ctx.Rip = *(const DWORD64*)ctx.Rsp;
                        ctx.Rsp += 8;
                    }
                }
            }
            ResumeThread(t.h);
        }
        Sleep(1);
    }
    const double wall = (GetTickCount64() - t0) / 1000.0;
    const LONG frames = sWdTicks - f0;
    fprintf(stderr, "fe10: profile: %.1f s, %ld frames (%.0f frames/s)\n", wall, (long)frames, frames / wall);
    auto top = [&](const char* what, const std::map<uintptr_t, unsigned>& m, unsigned n) {
        std::map<std::string, unsigned> byName;
        for (auto& [a, c] : m) {
            char name[256];
            if (!winLookupSym(a, name, sizeof name, NULL)) snprintf(name, sizeof name, "?%llx", (unsigned long long)a);
            byName[name] += c;
        }
        std::vector<std::pair<unsigned, std::string>> v;
        for (auto& [k, c] : byName) v.push_back({c, k});
        std::sort(v.begin(), v.end(), [](auto& x, auto& y) { return x.first > y.first; });
        for (size_t i = 0; i < v.size() && i < 20; i++)
            fprintf(stderr, "    %s %5.1f%% %s\n", what, 100.0 * v[i].first / n, v[i].second.c_str());
    };
    for (auto& [tid, t] : ths) {
        double cpu = (cpuOf(t.h) - t.cpu0) / 1e7;
        if (t.n == 0 || cpu < 0.02 * wall) continue;
        fprintf(stderr, "fe10: profile thread %lu: cpu %.1f s (%.0f %% of a core), %u samples\n", (unsigned long)tid, cpu,
                100.0 * cpu / wall, t.n);
        top("self", t.self, t.n);
        top("exe ", t.exe, t.n);
    }
    fflush(stderr);
    for (auto& [tid, t] : ths) CloseHandle(t.h);
    return 0;
}
#endif
/* game thread, once per presented frame (mods.cpp) */
extern "C" void fe10_watchdog_tick(void) {
#ifdef _WIN32
    static bool sStarted;
    if (!sStarted) {
        sStarted = true;
        if (const char* p = getenv("FE10_PROFILE"))
            if (atoi(p) > 0) CloseHandle(CreateThread(NULL, 0, profMain, (LPVOID)(uintptr_t)atoi(p), 0, NULL));
        const char* e = getenv("FE10_WATCHDOG");
        int secs = e ? atoi(e) : 0;
        if (secs > 0 && DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &sWdThread,
                                        THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION,
                                        FALSE, 0)) {
            CloseHandle(CreateThread(NULL, 0, wdMain, (LPVOID)(uintptr_t)secs, 0, NULL));
            fprintf(stderr, "fe10: watchdog armed (%d s)\n", secs);
        }
    }
    InterlockedIncrement(&sWdTicks);
#endif
}
#if defined(_WIN32) || defined(FE10_LINUX_X64)
#ifdef _WIN32
extern "C" {   /* crashreport.cpp (weak fallbacks allow M1 to link without crashreport.cpp) */
__attribute__((weak)) void fe10_crash_init(void) {}
__attribute__((weak)) int fe10_crash_try_continue(int code, void* excRecord, void* ctx) {
    (void)code; (void)excRecord; (void)ctx; return 0;
}
__attribute__((weak)) void fe10_crash_fatal(int code, void* excRecord, void* ctx) {
    (void)code; (void)excRecord; (void)ctx;
}
}
#else
extern "C" {   /* crashreport.cpp (POSIX signature; weak fallbacks for M1) */
__attribute__((weak)) void fe10_crash_init(void) {}
__attribute__((weak)) int fe10_crash_try_continue(int sig, siginfo_t* si, void* uc) {
    (void)sig; (void)si; (void)uc; return 0;
}
__attribute__((weak)) void fe10_crash_fatal(int sig, siginfo_t* si, void* uc) {
    (void)sig; (void)si; (void)uc;
}
}
#endif

static uintptr_t sPipePc[1024];
static unsigned long long sPipeN[1024];
static void countPipe(uintptr_t pc) {
    unsigned h = (unsigned)(pc >> 2) * 2654435761u >> 22;
    for (unsigned i = 0; i < 1024; i++, h = (h + 1) & 1023) {
        uintptr_t e = __atomic_load_n(&sPipePc[h], __ATOMIC_RELAXED);
        if (!e && __atomic_compare_exchange_n(&sPipePc[h], &e, pc, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) e = pc;
        if (e == pc) { __atomic_fetch_add(&sPipeN[h], 1, __ATOMIC_RELAXED); return; }
    }
}
extern "C" void fe10_wgpipe_report(void) {
    if (!getenv("FE10_TRACE_WGPIPE")) return;
    struct Entry { std::string fn; unsigned long long n; };
    Entry f[1024];
    int nf = 0;
    unsigned long long tot = 0;
    for (int i = 0; i < 1024; i++) {
        if (!sPipePc[i]) continue;
        char name[256];
        winLookupSym(sPipePc[i], name, sizeof name, NULL);
        int j = 0;
        while (j < nf && f[j].fn != name) j++;
        if (j == nf) { f[nf].fn = name; f[nf].n = 0; nf++; }
        f[j].n += sPipeN[i];
        tot += sPipeN[i];
    }
    fprintf(stderr, "fe10: wgpipe fault stores: %llu total\n", tot);
    for (int k = 0; k < nf; k++)
        for (int j = k + 1; j < nf; j++)
            if (f[j].n > f[k].n) { auto t = f[k]; f[k] = f[j]; f[j] = t; }
    for (int k = 0; k < nf; k++) fprintf(stderr, "fe10: wgpipe %12llu %s\n", f[k].n, f[k].fn.c_str());
}

static ZydisDecoder sZydisDecoder;

static DWORD64* gprBasePtr(CONTEXT* ctx, ZydisRegister reg, unsigned* bits, bool* high8) {
    *high8 = false;
    switch (reg) {
        case ZYDIS_REGISTER_RAX: *bits = 64; return &ctx->Rax;
        case ZYDIS_REGISTER_RCX: *bits = 64; return &ctx->Rcx;
        case ZYDIS_REGISTER_RDX: *bits = 64; return &ctx->Rdx;
        case ZYDIS_REGISTER_RBX: *bits = 64; return &ctx->Rbx;
        case ZYDIS_REGISTER_RSP: *bits = 64; return &ctx->Rsp;
        case ZYDIS_REGISTER_RBP: *bits = 64; return &ctx->Rbp;
        case ZYDIS_REGISTER_RSI: *bits = 64; return &ctx->Rsi;
        case ZYDIS_REGISTER_RDI: *bits = 64; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8:  *bits = 64; return &ctx->R8;
        case ZYDIS_REGISTER_R9:  *bits = 64; return &ctx->R9;
        case ZYDIS_REGISTER_R10: *bits = 64; return &ctx->R10;
        case ZYDIS_REGISTER_R11: *bits = 64; return &ctx->R11;
        case ZYDIS_REGISTER_R12: *bits = 64; return &ctx->R12;
        case ZYDIS_REGISTER_R13: *bits = 64; return &ctx->R13;
        case ZYDIS_REGISTER_R14: *bits = 64; return &ctx->R14;
        case ZYDIS_REGISTER_R15: *bits = 64; return &ctx->R15;

        case ZYDIS_REGISTER_EAX:  *bits = 32; return &ctx->Rax;
        case ZYDIS_REGISTER_ECX:  *bits = 32; return &ctx->Rcx;
        case ZYDIS_REGISTER_EDX:  *bits = 32; return &ctx->Rdx;
        case ZYDIS_REGISTER_EBX:  *bits = 32; return &ctx->Rbx;
        case ZYDIS_REGISTER_ESP:  *bits = 32; return &ctx->Rsp;
        case ZYDIS_REGISTER_EBP:  *bits = 32; return &ctx->Rbp;
        case ZYDIS_REGISTER_ESI:  *bits = 32; return &ctx->Rsi;
        case ZYDIS_REGISTER_EDI:  *bits = 32; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8D:  *bits = 32; return &ctx->R8;
        case ZYDIS_REGISTER_R9D:  *bits = 32; return &ctx->R9;
        case ZYDIS_REGISTER_R10D: *bits = 32; return &ctx->R10;
        case ZYDIS_REGISTER_R11D: *bits = 32; return &ctx->R11;
        case ZYDIS_REGISTER_R12D: *bits = 32; return &ctx->R12;
        case ZYDIS_REGISTER_R13D: *bits = 32; return &ctx->R13;
        case ZYDIS_REGISTER_R14D: *bits = 32; return &ctx->R14;
        case ZYDIS_REGISTER_R15D: *bits = 32; return &ctx->R15;

        case ZYDIS_REGISTER_AX:   *bits = 16; return &ctx->Rax;
        case ZYDIS_REGISTER_CX:   *bits = 16; return &ctx->Rcx;
        case ZYDIS_REGISTER_DX:   *bits = 16; return &ctx->Rdx;
        case ZYDIS_REGISTER_BX:   *bits = 16; return &ctx->Rbx;
        case ZYDIS_REGISTER_SP:   *bits = 16; return &ctx->Rsp;
        case ZYDIS_REGISTER_BP:   *bits = 16; return &ctx->Rbp;
        case ZYDIS_REGISTER_SI:   *bits = 16; return &ctx->Rsi;
        case ZYDIS_REGISTER_DI:   *bits = 16; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8W:  *bits = 16; return &ctx->R8;
        case ZYDIS_REGISTER_R9W:  *bits = 16; return &ctx->R9;
        case ZYDIS_REGISTER_R10W: *bits = 16; return &ctx->R10;
        case ZYDIS_REGISTER_R11W: *bits = 16; return &ctx->R11;
        case ZYDIS_REGISTER_R12W: *bits = 16; return &ctx->R12;
        case ZYDIS_REGISTER_R13W: *bits = 16; return &ctx->R13;
        case ZYDIS_REGISTER_R14W: *bits = 16; return &ctx->R14;
        case ZYDIS_REGISTER_R15W: *bits = 16; return &ctx->R15;

        case ZYDIS_REGISTER_AL:   *bits = 8; return &ctx->Rax;
        case ZYDIS_REGISTER_CL:   *bits = 8; return &ctx->Rcx;
        case ZYDIS_REGISTER_DL:   *bits = 8; return &ctx->Rdx;
        case ZYDIS_REGISTER_BL:   *bits = 8; return &ctx->Rbx;
        case ZYDIS_REGISTER_SPL:  *bits = 8; return &ctx->Rsp;
        case ZYDIS_REGISTER_BPL:  *bits = 8; return &ctx->Rbp;
        case ZYDIS_REGISTER_SIL:  *bits = 8; return &ctx->Rsi;
        case ZYDIS_REGISTER_DIL:  *bits = 8; return &ctx->Rdi;
        case ZYDIS_REGISTER_R8B:  *bits = 8; return &ctx->R8;
        case ZYDIS_REGISTER_R9B:  *bits = 8; return &ctx->R9;
        case ZYDIS_REGISTER_R10B: *bits = 8; return &ctx->R10;
        case ZYDIS_REGISTER_R11B: *bits = 8; return &ctx->R11;
        case ZYDIS_REGISTER_R12B: *bits = 8; return &ctx->R12;
        case ZYDIS_REGISTER_R13B: *bits = 8; return &ctx->R13;
        case ZYDIS_REGISTER_R14B: *bits = 8; return &ctx->R14;
        case ZYDIS_REGISTER_R15B: *bits = 8; return &ctx->R15;

        case ZYDIS_REGISTER_AH: *bits = 8; *high8 = true; return &ctx->Rax;
        case ZYDIS_REGISTER_CH: *bits = 8; *high8 = true; return &ctx->Rcx;
        case ZYDIS_REGISTER_DH: *bits = 8; *high8 = true; return &ctx->Rdx;
        case ZYDIS_REGISTER_BH: *bits = 8; *high8 = true; return &ctx->Rbx;
        default: return nullptr;
    }
}

static bool readGpr(CONTEXT* ctx, ZydisRegister reg, uint64_t* outVal) {
    unsigned bits = 0;
    bool high8 = false;
    DWORD64* p = gprBasePtr(ctx, reg, &bits, &high8);
    if (!p) return false;
    if (high8) { *outVal = (*p >> 8) & 0xFFull; return true; }
    switch (bits) {
        case 8:  *outVal = *p & 0xFFull; break;
        case 16: *outVal = *p & 0xFFFFull; break;
        case 32: *outVal = *p & 0xFFFFFFFFull; break;
        case 64: *outVal = *p; break;
        default: return false;
    }
    return true;
}

static bool writeGpr(CONTEXT* ctx, ZydisRegister reg, uint64_t val) {
    unsigned bits = 0;
    bool high8 = false;
    DWORD64* p = gprBasePtr(ctx, reg, &bits, &high8);
    if (!p) return false;
    if (high8) { *p = (*p & ~0xFF00ull) | ((val & 0xFFull) << 8); return true; }
    switch (bits) {
        case 8:  *p = (*p & ~0xFFull) | (val & 0xFFull); break;
        case 16: *p = (*p & ~0xFFFFull) | (val & 0xFFFFull); break;
        case 32: *p = val & 0xFFFFFFFFull; break; /* x86-64: 32-bit write zero-extends to 64-bit */
        case 64: *p = val; break;
        default: return false;
    }
    return true;
}

static M128A* xmmPtr(CONTEXT* ctx, ZydisRegister reg) {
    if (reg >= ZYDIS_REGISTER_XMM0 && reg <= ZYDIS_REGISTER_XMM15)
        return &ctx->FltSave.XmmRegisters[reg - ZYDIS_REGISTER_XMM0];
    return nullptr;
}

static void setFlagsLogic(CONTEXT* ctx, uint64_t res, unsigned bits) {
    uint64_t mask = bits == 64 ? ~0ull : ((1ull << bits) - 1ull);
    uint64_t sign = 1ull << (bits - 1);
    uint64_t r = res & mask;
    DWORD f = ctx->EFlags & ~(0x001u | 0x004u | 0x040u | 0x080u | 0x800u);
    if (r == 0) f |= 0x040u;                                          /* ZF */
    if (r & sign) f |= 0x080u;                                        /* SF */
    if ((__builtin_popcount((unsigned)(r & 0xFFu)) & 1) == 0) f |= 0x004u; /* PF */
    ctx->EFlags = f;
}

static void setFlagsSub(CONTEXT* ctx, uint64_t lhs, uint64_t rhs, unsigned bits) {
    uint64_t mask = bits == 64 ? ~0ull : ((1ull << bits) - 1ull);
    uint64_t sign = 1ull << (bits - 1);
    uint64_t a = lhs & mask, b = rhs & mask, r = (a - b) & mask;
    DWORD f = ctx->EFlags & ~(0x001u | 0x004u | 0x010u | 0x040u | 0x080u | 0x800u);
    if (a < b) f |= 0x001u;                                           /* CF */
    if (r == 0) f |= 0x040u;                                          /* ZF */
    if (r & sign) f |= 0x080u;                                        /* SF */
    if ((__builtin_popcount((unsigned)(r & 0xFFu)) & 1) == 0) f |= 0x004u; /* PF */
    if (((a ^ b) & (a ^ r)) & sign) f |= 0x800u;                      /* OF */
    if ((a ^ b ^ r) & 0x10u) f |= 0x010u;                             /* AF */
    ctx->EFlags = f;
}

static void setFlagsAdd(CONTEXT* ctx, uint64_t lhs, uint64_t rhs, unsigned bits) {
    uint64_t mask = bits == 64 ? ~0ull : ((1ull << bits) - 1ull);
    uint64_t sign = 1ull << (bits - 1);
    uint64_t a = lhs & mask, b = rhs & mask, r = (a + b) & mask;
    DWORD f = ctx->EFlags & ~(0x001u | 0x004u | 0x010u | 0x040u | 0x080u | 0x800u);
    if (r < a) f |= 0x001u;                                           /* CF */
    if (r == 0) f |= 0x040u;                                          /* ZF */
    if (r & sign) f |= 0x080u;                                        /* SF */
    if ((__builtin_popcount((unsigned)(r & 0xFFu)) & 1) == 0) f |= 0x004u; /* PF */
    if ((~(a ^ b) & (a ^ r)) & sign) f |= 0x800u;                     /* OF */
    if ((a ^ b ^ r) & 0x10u) f |= 0x010u;                             /* AF */
    ctx->EFlags = f;
}

static bool emulateHwWin64(PEXCEPTION_POINTERS ep) {
    EXCEPTION_RECORD* er = ep->ExceptionRecord;
    CONTEXT* ctx = ep->ContextRecord;
    if (!er || !ctx || er->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || er->NumberParameters < 2)
        return false;
    ULONG_PTR accessType = er->ExceptionInformation[0];
    uintptr_t a = (uintptr_t)er->ExceptionInformation[1];
    /* Skip instruction-fetch faults (DEP/execute or fault at RIP) */
    if (accessType == 8 || a == (uintptr_t)ctx->Rip) return false;

    /* On x86-64 Windows, #GP(0) from misaligned SSE (movaps/movapd/movdqa on 4/8-byte aligned
       Wii globals like lbl_8036DE28) arrives as ACCESS_VIOLATION with fault address ~0ull.
       Decode the instruction early to compute the true effective address. */
    ZydisDecodedInstruction instr;
    ZydisDecodedOperand operands[ZYDIS_MAX_OPERAND_COUNT];
    bool decoded = false;
    bool gpAlign = false;
    if (a == ~(uintptr_t)0) {
        if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &instr, operands)))
            return false;
        decoded = true;
        for (ZyanU8 i = 0; i < instr.operand_count_visible; i++) {
            if (operands[i].type == ZYDIS_OPERAND_TYPE_MEMORY) {
                uint64_t ea = 0;
                if (operands[i].mem.base == ZYDIS_REGISTER_RIP) {
                    ea = ctx->Rip + instr.length;
                } else if (operands[i].mem.base != ZYDIS_REGISTER_NONE) {
                    uint64_t b = 0;
                    if (!readGpr(ctx, operands[i].mem.base, &b)) return false;
                    ea = b;
                }
                if (operands[i].mem.index != ZYDIS_REGISTER_NONE) {
                    uint64_t idx = 0;
                    if (!readGpr(ctx, operands[i].mem.index, &idx)) return false;
                    ea += idx * operands[i].mem.scale;
                }
                if (operands[i].mem.disp.has_displacement)
                    ea = (uint64_t)((int64_t)ea + operands[i].mem.disp.value);
                a = (uintptr_t)ea;
                gpAlign = true;
                break;
            }
        }
        if (!gpAlign) return false;
    }

    /* Sign-extended Wii address (an s32 that held a pointer, sign-extended to 64-bit) */
    if ((a >> 32) == 0xFFFFFFFFu && (uint32_t)a >= 0x80000000u && (uint32_t)a < 0xD8000000u) {
        if (getenv("FE10_TRACE_RAWPTR")) {
            static uintptr_t seen[256];
            static int nseen;
            uintptr_t pc = (uintptr_t)ctx->Rip;
            bool found = false;
            for (int i = 0; i < nseen; i++) found |= seen[i] == pc;
            if (!found && nseen < 256) {
                seen[nseen++] = pc;
                char name[256];
                uintptr_t disp = 0;
                if (winLookupSym(pc, name, sizeof name, &disp))
                    fprintf(stderr, "fe10: sign-extended Wii address %#llx used at %s+%#llx\n",
                            (unsigned long long)a, name, (unsigned long long)disp);
            }
        }
        a = (uint32_t)a;
    }

    bool ram = (a >= 0x80000000u && a < 0x81800000u) ||
               (a >= 0x84000000u && a < 0x88000000u) ||
               (a >= 0x90000000u && a < 0x98000000u) ||
               (a >= 0xC0000000u && a < 0xC1800000u) ||
               (a >= 0xD0000000u && a < 0xD4000000u) ||
               (gpAlign && ((a >= FE10_HOSTMEM_LO && a < FE10_HOSTMEM_HI) ||
                            (a >= 0x40000000u && a < 0x48000000u) ||
                            (a >= 0x50000000u && a < 0x60000000u) ||   /* heapover.cpp */
                            (a >= 0xA0000000u && a < 0xB0000000u)));

    /* NULL + small offset page (reads return 0, writes discarded) */
    bool low = (a >= 0x4u && a < 0x10000u) ||
               (fe10_win && a >= fe10_win && (a - fe10_win) >= 0x4u && (a - fe10_win) < 0x10000u);
    if (low && fe10_win && a >= fe10_win) a -= fe10_win;
    if (low) {
        static uintptr_t seen[64];
        static int nseen;
        uintptr_t pc = (uintptr_t)ctx->Rip;
        bool found = false;
        for (int i = 0; i < nseen; i++) found |= seen[i] == pc;
        if (!found && nseen < 64) {
            seen[nseen++] = pc;
            char name[256];
            uintptr_t disp = 0;
            if (winLookupSym(pc, name, sizeof name, &disp))
                fprintf(stderr, "fe10: null-page access %#llx at %s+%#llx (emulated as a read of 0)\n",
                        (unsigned long long)a, name, (unsigned long long)disp);
        }
    }

    bool hw = (a >= 0xCC000000u && a < 0xCD000000u);
    if (!ram && !low && !hw) return false;

    if (!decoded && !ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &instr, operands)))
        return false;

    auto memRead = [&](void* dst, size_t n) {
        if (ram) {
            memcpy(dst, (const void*)(fe10_win + a), n);
        } else {
            memset(dst, 0, n);
        }
    };
    auto memWrite = [&](const void* src, size_t n) {
        if (ram) {
            memcpy((void*)(fe10_win + a), src, n);
        } else if (hw && a >= 0xCC008000u && a < 0xCC008008u) {
            unsigned long long v = 0;
            size_t nb = n > 8 ? 8 : n;
            memcpy(&v, src, nb);
            static const bool trace = getenv("FE10_TRACE_WGPIPE") != nullptr;
            if (trace) countPipe((uintptr_t)ctx->Rip);
            fe10_wgpipe_write((unsigned)nb, v);
        }
    };
    auto immVal = [](const ZydisDecodedOperand& op) -> uint64_t {
        return op.imm.is_signed ? (uint64_t)op.imm.value.s : op.imm.value.u;
    };

    /* String instructions (LODS* / STOS*) */
    switch (instr.mnemonic) {
        case ZYDIS_MNEMONIC_LODSB:
        case ZYDIS_MNEMONIC_LODSW:
        case ZYDIS_MNEMONIC_LODSD:
        case ZYDIS_MNEMONIC_LODSQ: {
            size_t sz = instr.mnemonic == ZYDIS_MNEMONIC_LODSB ? 1 :
                        instr.mnemonic == ZYDIS_MNEMONIC_LODSW ? 2 :
                        instr.mnemonic == ZYDIS_MNEMONIC_LODSD ? 4 : 8;
            ZydisRegister dstReg = sz == 1 ? ZYDIS_REGISTER_AL :
                                   sz == 2 ? ZYDIS_REGISTER_AX :
                                   sz == 4 ? ZYDIS_REGISTER_EAX : ZYDIS_REGISTER_RAX;
            bool rep = (instr.attributes & ZYDIS_ATTRIB_HAS_REP) != 0;
            if (rep && ctx->Rcx == 0) { ctx->Rip += instr.length; return true; }
            uint64_t v = 0;
            memRead(&v, sz);
            writeGpr(ctx, dstReg, v);
            int64_t delta = (ctx->EFlags & 0x400u) ? -(int64_t)sz : (int64_t)sz;
            ctx->Rsi = (DWORD64)((int64_t)ctx->Rsi + delta);
            if (!rep || --ctx->Rcx == 0) ctx->Rip += instr.length;
            return true;
        }
        case ZYDIS_MNEMONIC_STOSB:
        case ZYDIS_MNEMONIC_STOSW:
        case ZYDIS_MNEMONIC_STOSD:
        case ZYDIS_MNEMONIC_STOSQ: {
            size_t sz = instr.mnemonic == ZYDIS_MNEMONIC_STOSB ? 1 :
                        instr.mnemonic == ZYDIS_MNEMONIC_STOSW ? 2 :
                        instr.mnemonic == ZYDIS_MNEMONIC_STOSD ? 4 : 8;
            bool rep = (instr.attributes & ZYDIS_ATTRIB_HAS_REP) != 0;
            if (rep && ctx->Rcx == 0) { ctx->Rip += instr.length; return true; }
            uint64_t v = ctx->Rax;
            memWrite(&v, sz);
            int64_t delta = (ctx->EFlags & 0x400u) ? -(int64_t)sz : (int64_t)sz;
            ctx->Rdi = (DWORD64)((int64_t)ctx->Rdi + delta);
            if (!rep || --ctx->Rcx == 0) ctx->Rip += instr.length;
            return true;
        }
        default: break;
    }

    if (instr.operand_count_visible < 2) return false;
    const ZydisDecodedOperand& op0 = operands[0];
    const ZydisDecodedOperand& op1 = operands[1];

    /* Loads: reg <- [mem] */
    if (op0.type == ZYDIS_OPERAND_TYPE_REGISTER && op1.type == ZYDIS_OPERAND_TYPE_MEMORY) {
        size_t bytes = op1.size / 8;
        switch (instr.mnemonic) {
            case ZYDIS_MNEMONIC_MOV:
            case ZYDIS_MNEMONIC_MOVZX: {
                uint64_t v = 0;
                if (bytes == 0 || bytes > 8) return false;
                memRead(&v, bytes);
                if (!writeGpr(ctx, op0.reg.value, v)) return false;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSX:
            case ZYDIS_MNEMONIC_MOVSXD: {
                uint64_t v = 0;
                if (bytes == 0 || bytes > 4) return false;
                memRead(&v, bytes);
                int sh = 64 - 8 * (int)bytes;
                v = (uint64_t)((int64_t)(v << sh) >> sh);
                if (!writeGpr(ctx, op0.reg.value, v)) return false;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSS:
            case ZYDIS_MNEMONIC_VMOVSS:
            case ZYDIS_MNEMONIC_MOVD:
            case ZYDIS_MNEMONIC_VMOVD: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                uint32_t v = 0;
                memRead(&v, 4);
                x->Low = v;
                x->High = 0;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSD:
            case ZYDIS_MNEMONIC_VMOVSD:
            case ZYDIS_MNEMONIC_MOVQ:
            case ZYDIS_MNEMONIC_VMOVQ: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                uint64_t v = 0;
                memRead(&v, 8);
                x->Low = v;
                x->High = 0;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVAPS:
            case ZYDIS_MNEMONIC_VMOVAPS:
            case ZYDIS_MNEMONIC_MOVUPS:
            case ZYDIS_MNEMONIC_VMOVUPS:
            case ZYDIS_MNEMONIC_MOVDQA:
            case ZYDIS_MNEMONIC_VMOVDQA:
            case ZYDIS_MNEMONIC_MOVDQU:
            case ZYDIS_MNEMONIC_VMOVDQU:
            case ZYDIS_MNEMONIC_LDDQU:
            case ZYDIS_MNEMONIC_VLDDQU: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                M128A v{};
                memRead(&v, 16);
                *x = v;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVLPS:
            case ZYDIS_MNEMONIC_MOVLPD: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                uint64_t v = 0;
                memRead(&v, 8);
                x->Low = v;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVHPS:
            case ZYDIS_MNEMONIC_MOVHPD: {
                M128A* x = xmmPtr(ctx, op0.reg.value);
                if (!x) return false;
                int64_t v = 0;
                memRead(&v, 8);
                x->High = v;
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_CMP:
            case ZYDIS_MNEMONIC_TEST:
            case ZYDIS_MNEMONIC_ADD:
            case ZYDIS_MNEMONIC_SUB:
            case ZYDIS_MNEMONIC_AND:
            case ZYDIS_MNEMONIC_OR:
            case ZYDIS_MNEMONIC_XOR: {
                uint64_t lhs = 0, rhs = 0;
                if (bytes == 0 || bytes > 8 || !readGpr(ctx, op0.reg.value, &lhs)) return false;
                memRead(&rhs, bytes);
                unsigned bits = (unsigned)(bytes * 8);
                if (instr.mnemonic == ZYDIS_MNEMONIC_CMP) {
                    setFlagsSub(ctx, lhs, rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_TEST) {
                    setFlagsLogic(ctx, lhs & rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_ADD) {
                    setFlagsAdd(ctx, lhs, rhs, bits);
                    writeGpr(ctx, op0.reg.value, lhs + rhs);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_SUB) {
                    setFlagsSub(ctx, lhs, rhs, bits);
                    writeGpr(ctx, op0.reg.value, lhs - rhs);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_AND) {
                    uint64_t r = lhs & rhs;
                    setFlagsLogic(ctx, r, bits);
                    writeGpr(ctx, op0.reg.value, r);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_OR) {
                    uint64_t r = lhs | rhs;
                    setFlagsLogic(ctx, r, bits);
                    writeGpr(ctx, op0.reg.value, r);
                } else { /* XOR */
                    uint64_t r = lhs ^ rhs;
                    setFlagsLogic(ctx, r, bits);
                    writeGpr(ctx, op0.reg.value, r);
                }
                ctx->Rip += instr.length;
                return true;
            }
            default: break;
        }
    }

    /* Stores and memory-dst compares/ALU: [mem] <- reg / imm */
    if (op0.type == ZYDIS_OPERAND_TYPE_MEMORY) {
        size_t bytes = op0.size / 8;
        switch (instr.mnemonic) {
            case ZYDIS_MNEMONIC_MOV: {
                uint64_t v = 0;
                if (bytes == 0 || bytes > 8) return false;
                if (op1.type == ZYDIS_OPERAND_TYPE_REGISTER) {
                    if (!readGpr(ctx, op1.reg.value, &v)) return false;
                } else if (op1.type == ZYDIS_OPERAND_TYPE_IMMEDIATE) {
                    v = immVal(op1);
                } else {
                    return false;
                }
                memWrite(&v, bytes);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSS:
            case ZYDIS_MNEMONIC_VMOVSS:
            case ZYDIS_MNEMONIC_MOVD:
            case ZYDIS_MNEMONIC_VMOVD: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                uint32_t v = (uint32_t)x->Low;
                memWrite(&v, 4);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVSD:
            case ZYDIS_MNEMONIC_VMOVSD:
            case ZYDIS_MNEMONIC_MOVQ:
            case ZYDIS_MNEMONIC_VMOVQ: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                uint64_t v = x->Low;
                memWrite(&v, 8);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVAPS:
            case ZYDIS_MNEMONIC_VMOVAPS:
            case ZYDIS_MNEMONIC_MOVUPS:
            case ZYDIS_MNEMONIC_VMOVUPS:
            case ZYDIS_MNEMONIC_MOVDQA:
            case ZYDIS_MNEMONIC_VMOVDQA:
            case ZYDIS_MNEMONIC_MOVDQU:
            case ZYDIS_MNEMONIC_VMOVDQU: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                memWrite(x, 16);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVLPS:
            case ZYDIS_MNEMONIC_MOVLPD: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                uint64_t v = x->Low;
                memWrite(&v, 8);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_MOVHPS:
            case ZYDIS_MNEMONIC_MOVHPD: {
                if (op1.type != ZYDIS_OPERAND_TYPE_REGISTER) return false;
                M128A* x = xmmPtr(ctx, op1.reg.value);
                if (!x) return false;
                int64_t v = x->High;
                memWrite(&v, 8);
                ctx->Rip += instr.length;
                return true;
            }
            case ZYDIS_MNEMONIC_CMP:
            case ZYDIS_MNEMONIC_TEST:
            case ZYDIS_MNEMONIC_ADD:
            case ZYDIS_MNEMONIC_SUB:
            case ZYDIS_MNEMONIC_AND:
            case ZYDIS_MNEMONIC_OR:
            case ZYDIS_MNEMONIC_XOR: {
                if (bytes == 0 || bytes > 8) return false;
                uint64_t lhs = 0, rhs = 0;
                memRead(&lhs, bytes);
                if (op1.type == ZYDIS_OPERAND_TYPE_REGISTER) {
                    if (!readGpr(ctx, op1.reg.value, &rhs)) return false;
                } else if (op1.type == ZYDIS_OPERAND_TYPE_IMMEDIATE) {
                    rhs = immVal(op1);
                } else {
                    return false;
                }
                unsigned bits = (unsigned)(bytes * 8);
                if (instr.mnemonic == ZYDIS_MNEMONIC_CMP) {
                    setFlagsSub(ctx, lhs, rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_TEST) {
                    setFlagsLogic(ctx, lhs & rhs, bits);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_ADD) {
                    uint64_t r = lhs + rhs;
                    setFlagsAdd(ctx, lhs, rhs, bits);
                    memWrite(&r, bytes);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_SUB) {
                    uint64_t r = lhs - rhs;
                    setFlagsSub(ctx, lhs, rhs, bits);
                    memWrite(&r, bytes);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_AND) {
                    uint64_t r = lhs & rhs;
                    setFlagsLogic(ctx, r, bits);
                    memWrite(&r, bytes);
                } else if (instr.mnemonic == ZYDIS_MNEMONIC_OR) {
                    uint64_t r = lhs | rhs;
                    setFlagsLogic(ctx, r, bits);
                    memWrite(&r, bytes);
                } else { /* XOR */
                    uint64_t r = lhs ^ rhs;
                    setFlagsLogic(ctx, r, bits);
                    memWrite(&r, bytes);
                }
                ctx->Rip += instr.length;
                return true;
            }
            default: break;
        }
    }

    return false;
}

/* Integer division by 0 in game code. PPC divw / divwu do not trap: the quotient is 0, or -1 for a
   negative signed dividend (from memory of Dolphin's divwx, not checked), and the game's remainder (a - q * b) is a. arm64
   returns 0. x86 raises #DE, so give the PPC result and go on; each site is logged once. Only for
   code of this executable: a division by 0 in a DLL is not the game's. */
static bool emulateDivByZero(PEXCEPTION_POINTERS ep) {
    CONTEXT* ctx = ep->ContextRecord;
    static uintptr_t lo, hi;
#ifdef _WIN32
    if (!hi) {
        lo = (uintptr_t)GetModuleHandleW(NULL);
        const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(lo + ((const IMAGE_DOS_HEADER*)lo)->e_lfanew);
        hi = lo + nt->OptionalHeader.SizeOfImage;
    }
#else
    if (!hi) {
        lo = fe10_text_lo;
        hi = fe10_text_hi;
    }
#endif
    if (ctx->Rip < lo || ctx->Rip >= hi) return false;
    ZydisDecodedInstruction in;
    ZydisDecodedOperand ops[ZYDIS_MAX_OPERAND_COUNT];
    if (!ZYAN_SUCCESS(ZydisDecoderDecodeFull(&sZydisDecoder, (const void*)ctx->Rip, 15, &in, ops))) return false;
    if (in.mnemonic != ZYDIS_MNEMONIC_DIV && in.mnemonic != ZYDIS_MNEMONIC_IDIV) return false;
    const unsigned bits = ops[0].size;   /* the divisor; the dividend is twice as wide (ax, dx:ax, edx:eax, rdx:rax) */
    const bool sgn = in.mnemonic == ZYDIS_MNEMONIC_IDIV;
    uint64_t& ax = *(uint64_t*)&ctx->Rax;
    uint64_t& dx = *(uint64_t*)&ctx->Rdx;
    if (bits == 8) {
        const uint64_t q = sgn && (ax & 0x8000) ? 0xFF : 0;
        ax = (ax & ~0xFFFFull) | (ax & 0xFF) << 8 | q;   /* ah = remainder, al = quotient */
    } else if (bits == 16 || bits == 32 || bits == 64) {
        const uint64_t mask = bits == 64 ? ~0ull : (1ull << bits) - 1;
        const uint64_t keep = bits == 16 ? ~mask : 0;   /* 32-bit results clear the upper half */
        const uint64_t q = sgn && (dx >> (bits - 1) & 1) ? mask : 0, rem = ax & mask;
        ax = (ax & keep) | q;
        dx = (dx & keep) | rem;
    } else {
        return false;
    }
    static uintptr_t seen[64];
    static unsigned nSeen;
    bool known = false;
    for (unsigned i = 0; i < nSeen; i++) known |= seen[i] == ctx->Rip;
    if (!known && nSeen < 64) {
        seen[nSeen++] = ctx->Rip;
        char sym[256];
        uintptr_t disp = 0;
        winLookupSym(ctx->Rip, sym, sizeof sym, &disp);
        fprintf(stderr, "fe10: integer division by 0 at %#llx %s+%#llx: PPC result used (reported once)\n",
                (unsigned long long)ctx->Rip, sym, (unsigned long long)disp);
    }
    ctx->Rip += in.length;
    return true;
}

#ifdef _WIN32
extern "C" void fe10_win64_preempt_trampoline(void);   /* os_rvl.cpp */

static LONG CALLBACK vehHandler(PEXCEPTION_POINTERS ep) {
    if (!ep || !ep->ExceptionRecord || !ep->ContextRecord) return EXCEPTION_CONTINUE_SEARCH;
    EXCEPTION_RECORD* er = ep->ExceptionRecord;
    CONTEXT* ctx = ep->ContextRecord;
    DWORD code = er->ExceptionCode;
    /* The timer thread redirected this thread (pokeThreadWin64, os_rvl.cpp) after the instruction had faulted but
       before Windows built the context: the fault belongs to the interrupted instruction, whose address the timer
       pushed. Go back to it; the poll comes with the next poke. */
    if (ctx->Rip == (DWORD64)(uintptr_t)&fe10_win64_preempt_trampoline) {
        ctx->Rip = *(const uint64_t*)(uintptr_t)ctx->Rsp;
        ctx->Rsp += 8;
    }
    switch (code) {
        case EXCEPTION_ACCESS_VIOLATION:
        case EXCEPTION_ILLEGAL_INSTRUCTION:
        case EXCEPTION_INT_DIVIDE_BY_ZERO:
        case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        case EXCEPTION_PRIV_INSTRUCTION:
        case EXCEPTION_STACK_OVERFLOW:
        case EXCEPTION_IN_PAGE_ERROR:
        case EXCEPTION_DATATYPE_MISALIGNMENT:
            break;
        case EXCEPTION_BREAKPOINT:   /* an int3 (padding after a function without `ret`, an assert of a DLL): it ended the
                                        process with 0x80000003, "exit 3" in a shell, without a word */
            if (IsDebuggerPresent()) return EXCEPTION_CONTINUE_SEARCH;
            break;
        default:
            /* Let benign Windows / C++ / debugger / OutputDebugString exceptions pass through */
            return EXCEPTION_CONTINUE_SEARCH;
    }

    if (code == EXCEPTION_INT_DIVIDE_BY_ZERO && emulateDivByZero(ep)) return EXCEPTION_CONTINUE_EXECUTION;
    if (code == EXCEPTION_ACCESS_VIOLATION) {
        if (emulateHwWin64(ep)) {
            static unsigned long nHw;
            if (++nHw == 100000 || nHw == 1000000) {
                void* fa = er->NumberParameters >= 2 ? (void*)er->ExceptionInformation[1] : NULL;
                fprintf(stderr, "fe10: %lu emulated hardware accesses, last at %p\n", nHw, fa);
                if (fe10_last_proc)
                    fprintf(stderr, "fe10: last process callback: proc %p script %#x fn %#x\n", fe10_last_proc,
                            *(const uint32_t*)fe10_last_proc, fe10_last_fn);
            }
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        if (fe10_crash_try_continue((int)code, (void*)er, (void*)ctx))
            return EXCEPTION_CONTINUE_EXECUTION;
    }

    void* faultAddr = (code == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2)
                          ? (void*)er->ExceptionInformation[1]
                          : er->ExceptionAddress;
    char symName[256];
    uintptr_t disp = 0;
    winLookupSym((uintptr_t)ctx->Rip, symName, sizeof symName, &disp);
    fprintf(stderr, "fe10: exception %#lx at address %p (rip %#llx %s+%#llx), backtrace:\n",
            (unsigned long)code, faultAddr, (unsigned long long)ctx->Rip, symName, (unsigned long long)disp);
    printBacktrace();
    if (fe10_last_proc)
        fprintf(stderr, "fe10: last process callback: proc %p script %#x fn %#x\n", fe10_last_proc,
                *(const uint32_t*)fe10_last_proc, fe10_last_fn);
    if (fe10_last_cmd)
        fprintf(stderr, "fe10: last script command: %p word %#x\n", fe10_last_cmd, fe10_last_cmd_word);
    fprintf(stderr, "fe10: rip %016llx rsp %016llx rbp %016llx eflags %08lx\n",
            (unsigned long long)ctx->Rip, (unsigned long long)ctx->Rsp,
            (unsigned long long)ctx->Rbp, (unsigned long)ctx->EFlags);
    fprintf(stderr, "rax %016llx  rbx %016llx  rcx %016llx  rdx %016llx\n",
            (unsigned long long)ctx->Rax, (unsigned long long)ctx->Rbx,
            (unsigned long long)ctx->Rcx, (unsigned long long)ctx->Rdx);
    fprintf(stderr, "rsi %016llx  rdi %016llx  r8  %016llx  r9  %016llx\n",
            (unsigned long long)ctx->Rsi, (unsigned long long)ctx->Rdi,
            (unsigned long long)ctx->R8,  (unsigned long long)ctx->R9);
    fprintf(stderr, "r10 %016llx  r11 %016llx  r12 %016llx  r13 %016llx\n",
            (unsigned long long)ctx->R10, (unsigned long long)ctx->R11,
            (unsigned long long)ctx->R12, (unsigned long long)ctx->R13);
    fprintf(stderr, "r14 %016llx  r15 %016llx\n",
            (unsigned long long)ctx->R14, (unsigned long long)ctx->R15);
    fe10_crash_fatal((int)code, (void*)er, (void*)ctx);
    fflush(stderr);
    _exit(128 + 11);
}
#else   /* FE10_LINUX_X64 */
/* ucontext <-> the CONTEXT the emulation works on */
static const int kGregOf[17] = {REG_RAX, REG_RCX, REG_RDX, REG_RBX, REG_RSP, REG_RBP, REG_RSI, REG_RDI,
                                REG_R8, REG_R9, REG_R10, REG_R11, REG_R12, REG_R13, REG_R14, REG_R15, REG_RIP};
static void ctxFromUc(CONTEXT* c, const ucontext_t* uc) {
    DWORD64* r = &c->Rax;
    for (int i = 0; i < 17; i++) r[i] = (DWORD64)uc->uc_mcontext.gregs[kGregOf[i]];
    c->EFlags = (DWORD)uc->uc_mcontext.gregs[REG_EFL];
    if (uc->uc_mcontext.fpregs) memcpy(c->FltSave.XmmRegisters, uc->uc_mcontext.fpregs->_xmm, sizeof c->FltSave.XmmRegisters);
    else memset(c->FltSave.XmmRegisters, 0, sizeof c->FltSave.XmmRegisters);
}
static void ctxToUc(const CONTEXT* c, ucontext_t* uc) {
    const DWORD64* r = &c->Rax;
    for (int i = 0; i < 17; i++) uc->uc_mcontext.gregs[kGregOf[i]] = (greg_t)r[i];
    uc->uc_mcontext.gregs[REG_EFL] = (greg_t)((uc->uc_mcontext.gregs[REG_EFL] & ~0xFFFull) | (c->EFlags & 0xFFFu));
    if (uc->uc_mcontext.fpregs) memcpy(uc->uc_mcontext.fpregs->_xmm, c->FltSave.XmmRegisters, sizeof c->FltSave.XmmRegisters);
}
extern "C" void fe10_linux_preempt_trampoline(void);   /* os_rvl.cpp */
static void crash(int sig, siginfo_t* si, void* ucv) {
    ucontext_t* uc = (ucontext_t*)ucv;
    int savedErrno = errno;
    if (uc && (sig == SIGSEGV || sig == SIGBUS || sig == SIGFPE)) {
        CONTEXT ctx;
        ctxFromUc(&ctx, uc);
        EXCEPTION_RECORD er;
        memset(&er, 0, sizeof er);
        EXCEPTION_POINTERS ep = {&er, &ctx};
        er.ExceptionAddress = (void*)ctx.Rip;
        bool done = false;
        if (sig == SIGFPE && si && si->si_code == FPE_INTDIV) {
            er.ExceptionCode = EXCEPTION_INT_DIVIDE_BY_ZERO;
            done = emulateDivByZero(&ep);
        } else if (sig == SIGSEGV || sig == SIGBUS) {
            er.ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
            er.NumberParameters = 2;
            /* a #GP (misaligned SSE access, non-canonical address) reports no address: as on
               Windows (~0), the emulation then takes the address from the decoded instruction */
            const bool gp = uc->uc_mcontext.gregs[REG_TRAPNO] == 13 || (si && si->si_code == SI_KERNEL);
            er.ExceptionInformation[0] = (uc->uc_mcontext.gregs[REG_ERR] & 16) ? 8 : ((uc->uc_mcontext.gregs[REG_ERR] & 2) ? 1 : 0);
            er.ExceptionInformation[1] = gp ? ~(ULONG_PTR)0 : (ULONG_PTR)(si ? si->si_addr : 0);
            done = emulateHwWin64(&ep);
            if (done) {
                static unsigned long nHw;
                if (++nHw == 100000 || nHw == 1000000) {
                    char b[160];
                    int k = snprintf(b, sizeof b, "fe10: %lu emulated hardware accesses, last at %p\n", nHw, si ? si->si_addr : NULL);
                    if (k > 0) write(2, b, (size_t)k);
                }
            }
        }
        if (done) {
            ctxToUc(&ctx, uc);
            errno = savedErrno;
            return;
        }
        /* crashreport.cpp: a bad data access or call in game code; in an interactive run the
           player may choose to skip it */
        if ((sig == SIGSEGV || sig == SIGBUS) && fe10_crash_try_continue(sig, si, uc)) {
            errno = savedErrno;
            return;
        }
    }
    void* faultAddr = si ? si->si_addr : NULL;
    uintptr_t rip = uc ? (uintptr_t)uc->uc_mcontext.gregs[REG_RIP] : 0;
    char symName[256];
    uintptr_t disp = 0;
    winLookupSym(rip, symName, sizeof symName, &disp);
    fprintf(stderr, "fe10: signal %d (code %d) at address %p (rip %#llx %s+%#llx), backtrace:\n", sig, si ? si->si_code : 0,
            faultAddr, (unsigned long long)rip, symName, (unsigned long long)disp);
    printBacktrace();
    if (fe10_last_proc)
        fprintf(stderr, "fe10: last process callback: proc %p script %#x fn %#x\n", fe10_last_proc,
                *(const uint32_t*)fe10_last_proc, fe10_last_fn);
    if (fe10_last_cmd)
        fprintf(stderr, "fe10: last script command: %p word %#x\n", fe10_last_cmd, fe10_last_cmd_word);
    if (uc) {
        CONTEXT c;
        ctxFromUc(&c, uc);
        fprintf(stderr, "fe10: rip %016llx rsp %016llx rbp %016llx eflags %08lx\n", (unsigned long long)c.Rip,
                (unsigned long long)c.Rsp, (unsigned long long)c.Rbp, (unsigned long)c.EFlags);
        fprintf(stderr, "rax %016llx  rbx %016llx  rcx %016llx  rdx %016llx\n", (unsigned long long)c.Rax,
                (unsigned long long)c.Rbx, (unsigned long long)c.Rcx, (unsigned long long)c.Rdx);
        fprintf(stderr, "rsi %016llx  rdi %016llx  r8  %016llx  r9  %016llx\n", (unsigned long long)c.Rsi,
                (unsigned long long)c.Rdi, (unsigned long long)c.R8, (unsigned long long)c.R9);
        fprintf(stderr, "r10 %016llx  r11 %016llx  r12 %016llx  r13 %016llx\n", (unsigned long long)c.R10,
                (unsigned long long)c.R11, (unsigned long long)c.R12, (unsigned long long)c.R13);
        fprintf(stderr, "r14 %016llx  r15 %016llx\n", (unsigned long long)c.R14, (unsigned long long)c.R15);
    }
    fe10_crash_fatal(sig, si, uc);
    fflush(stderr);
    _exit(128 + sig);
}
#endif
#else
extern "C" {   /* crashreport.cpp */
void fe10_crash_init(void);
int fe10_crash_try_continue(int sig, siginfo_t* si, void* uc);
void fe10_crash_fatal(int sig, siginfo_t* si, void* uc);
}
static void crash(int sig, siginfo_t* si, void* uc) {
    static unsigned long nSig;
    ++nSig;
    {   /* per-pc histogram of faults, printed now and then (async-signal-safe) */
        static uintptr_t hp[64]; static unsigned hc[64];
        uintptr_t pc_ = uc ? (uintptr_t)((ucontext_t*)uc)->uc_mcontext->__ss.__pc : 0;
        for (int i = 0; i < 64; i++) { if (hp[i] == pc_ || hp[i] == 0) { hp[i] = pc_; hc[i]++; break; } }
        if (nSig == 3000 || nSig == 30000) {
            for (int i = 0; i < 64 && hp[i]; i++) {
                if (hc[i] < 50) continue;
                Dl_info di{};
                char b[160];
                int k = snprintf(b, sizeof b, "fe10: fault pc %s+%#lx x%u\n", dladdr((void*)hp[i], &di) && di.dli_sname ? di.dli_sname : "?",
                                 (unsigned long)(hp[i] - (uintptr_t)di.dli_saddr), hc[i]);
                write(2, b, k);
            }
        }
    }
    if (nSig == 200000) {
        Dl_info di{};
        uintptr_t pc = uc ? (uintptr_t)((ucontext_t*)uc)->uc_mcontext->__ss.__pc : 0;
        fprintf(stderr, "fe10: %lu signals, last %d at %p pc %s+%#lx\n", nSig, sig, si ? si->si_addr : NULL,
                dladdr((void*)pc, &di) && di.dli_sname ? di.dli_sname : "?", (unsigned long)(pc - (uintptr_t)di.dli_saddr));
    }
#if defined(__aarch64__) && defined(__APPLE__)
    if ((sig == SIGSEGV || sig == SIGBUS) && emulateHw(si, uc)) {
        /* a loop that only ever touches hardware registers (a bad pointer into 0xCCxxxxxx):
           report it instead of spinning */
        static unsigned long nHw;
        if (++nHw == 100000 || nHw == 1000000) {
            fprintf(stderr, "fe10: %lu emulated hardware accesses, last at %p\n", nHw, si ? si->si_addr : NULL);
            if (fe10_last_proc)
                fprintf(stderr, "fe10: last process callback: proc %p script %#x fn %#x\n", fe10_last_proc,
                        *(const uint32_t*)fe10_last_proc, fe10_last_fn);
        }
        return;
    }
    /* crashreport.cpp: a bad data access or call in game code; in an interactive run the
       player may choose to skip it (load 0 / store dropped / call returns 0) */
    if ((sig == SIGSEGV || sig == SIGBUS) && fe10_crash_try_continue(sig, si, uc)) return;
#endif
    void* bt[64];
    int n = backtrace(bt, 64);
    fprintf(stderr, "fe10: signal %d at address %p, backtrace:\n", sig, si ? si->si_addr : NULL);
    backtrace_symbols_fd(bt, n, 2);
    if (fe10_last_proc)
        fprintf(stderr, "fe10: last process callback: proc %p script %#x fn %#x\n", fe10_last_proc,
                *(const uint32_t*)fe10_last_proc, fe10_last_fn);
#if defined(__aarch64__) && defined(__APPLE__)
    if (uc) {
        const __darwin_arm_thread_state64& ts = ((ucontext_t*)uc)->uc_mcontext->__ss;
        fprintf(stderr, "fe10: pc %#llx lr %#llx sp %#llx\n", (unsigned long long)ts.__pc,
                (unsigned long long)ts.__lr, (unsigned long long)ts.__sp);
        for (int i = 0; i < 29; i++)
            fprintf(stderr, "x%-2d %016llx%s", i, (unsigned long long)ts.__x[i], i % 4 == 3 ? "\n" : "  ");
        fprintf(stderr, "\n");
    }
#endif
    fe10_crash_fatal(sig, si, uc);   /* report folder + alert (crashreport.cpp) */
    _exit(128 + sig);
}
#endif

/* Generated tables (fe10_host: hostgen/host_data.c; weak so that M1 links without them):
   templates of the static data objects and the function handle table. */
struct fe10_win_image { unsigned addr, size; const void* src; };
struct fe10_fn_ent { unsigned wii; void* fn; };
__attribute__((weak)) extern const struct fe10_win_image fe10_win_images[] = {{0, 0, 0}};
__attribute__((weak)) extern const struct fe10_fn_ent fe10_fn_table[] = {{0, 0}};
__attribute__((weak)) extern const unsigned fe10_fn_count = 0;
/* data from disc (docs/port/RELEASE.md): the generator leaves the game's own bytes out of the
   templates; these ops copy them from the player's main.dol into the window, in host byte
   order of `swap` (1: as on disc) */
struct fe10_dol_op { unsigned win, wii, len, swap; };
__attribute__((weak)) extern const struct fe10_dol_op fe10_dol_ops[] = {{0, 0, 0, 0}};
__attribute__((weak)) extern const unsigned fe10_dol_nops = 0;
__attribute__((weak)) extern const unsigned long long fe10_dol_ops_hash = 0;
static struct fe10_fn_ent* sFnByHost;   /* fe10_fn_table sorted by host address */

static void fe10_locale_init(void);
#ifdef _WIN32
static HANDLE sMem1Map, sMem2Map;
extern "C" void fe10_heapover_reserve(void);   /* heapover.cpp */
/* The game window's fixed regions, held (reserved, no access) from the start of main until
   fe10_host_init maps them: the first-start setup pages (setupui.cpp) run the GPU and the mod
   builder before host init, and their allocations took 0x10000000 (HOSTMEM), so the game
   stopped with "VirtualAlloc HOSTMEM ... failed (err 487)" right after the first-start page
   (2026-12-21). The heap overflow regions are only ever reserved, so they are reserved for good. */
static void* sHold[6];
extern "C" void fe10_win_hold(void) {
    const uint32_t r[6][2] = {{FE10_HOSTMEM_LO, FE10_HOSTMEM_HI}, {FE10_WIDE_LO, FE10_WIDE_HI},
                              {0x80000000u, FE10_MEM1_HI}, {0xC0000000u, 0xC0000000u + (FE10_MEM1_HI - 0x80000000u)},
                              {0x90000000u, FE10_MEM2_HI}, {0xD0000000u, 0xD0000000u + (FE10_MEM2_HI - 0x90000000u)}};
    for (int i = 0; i < 6; i++)
        sHold[i] = VirtualAlloc((void*)(FE10_WIN_BASE + r[i][0]), r[i][1] - r[i][0], MEM_RESERVE, PAGE_NOACCESS);
    fe10_win = FE10_WIN_BASE;
    fe10_heapover_reserve();
}
static void winReleaseHold(void) {
    for (void*& p : sHold)
        if (p) VirtualFree(p, 0, MEM_RELEASE), p = nullptr;
}
static void winAllocRegion(uint32_t lo, uint32_t hi, const char* label) {
    size_t sz = (size_t)(hi - lo);
    void* want = (void*)(fe10_win + lo);
    void* p = VirtualAlloc(want, sz, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (p != want) {
        fprintf(stderr, "fe10: VirtualAlloc %s at %p (%zu bytes) failed (got %p, err %lu)\n",
                label, want, sz, p, (unsigned long)GetLastError());
        exit(1);
    }
}
static HANDLE winMapMirror(uint32_t cached, uint32_t uncached, uint32_t size, const char* label) {
    HANDLE h = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, size, NULL);
    if (!h) {
        fprintf(stderr, "fe10: CreateFileMapping %s (%u bytes) failed (err %lu)\n",
                label, size, (unsigned long)GetLastError());
        exit(1);
    }
    void* p1 = MapViewOfFileEx(h, FILE_MAP_ALL_ACCESS, 0, 0, size, (void*)(fe10_win + cached));
    if (p1 != (void*)(fe10_win + cached)) {
        fprintf(stderr, "fe10: MapViewOfFileEx %s cached at %p failed (got %p, err %lu)\n",
                label, (void*)(fe10_win + cached), p1, (unsigned long)GetLastError());
        exit(1);
    }
    void* p2 = MapViewOfFileEx(h, FILE_MAP_ALL_ACCESS, 0, 0, size, (void*)(fe10_win + uncached));
    if (p2 != (void*)(fe10_win + uncached)) {
        fprintf(stderr, "fe10: MapViewOfFileEx %s uncached at %p failed (got %p, err %lu)\n",
                label, (void*)(fe10_win + uncached), p2, (unsigned long)GetLastError());
        exit(1);
    }
    return h;
}
static void initTextBoundsWin(void) {
    HMODULE mod = GetModuleHandleA(NULL);
    if (!mod) return;
    const uint8_t* base = (const uint8_t*)mod;
    const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)base;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return;
    const IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
    uintptr_t lo = ~(uintptr_t)0, hi = 0;
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if ((sec[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) &&
            memcmp(sec[i].Name, ".text\0\0\0", 8) == 0) {
            uintptr_t s = (uintptr_t)base + sec[i].VirtualAddress;
            uintptr_t sz = sec[i].Misc.VirtualSize ? sec[i].Misc.VirtualSize : sec[i].SizeOfRawData;
            if (s < lo) lo = s;
            if (s + sz > hi) hi = s + sz;
        }
    }
    if (lo < hi) {
        fe10_text_lo = lo;
        fe10_text_hi = hi;
    }
}
#elif defined(FE10_LINUX_X64)
extern "C" void fe10_heapover_reserve(void);   /* heapover.cpp */
/* Linux: the regions are mapped at their Wii addresses (window at 0, MAP_FIXED_NOREPLACE never
   replaces an existing mapping); MEM1/MEM2 and their uncached mirrors share one memfd each */
static void linuxAllocRegion(uint32_t lo, uint32_t hi, const char* label) {
    void* want = (void*)(fe10_win + lo);
    void* p = mmap(want, (size_t)(hi - lo), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
    if (p != want) {
        fprintf(stderr, "fe10: cannot map %s at %p (%u bytes): got %p (%s)\n", label, want, hi - lo, p, strerror(errno));
        exit(1);
    }
}
static void linuxMapMirror(uint32_t cached, uint32_t uncached, uint32_t size, const char* label) {
    int fd = memfd_create(label, MFD_CLOEXEC);
    if (fd < 0 || ftruncate(fd, size) != 0) {
        fprintf(stderr, "fe10: memfd for %s failed (%s)\n", label, strerror(errno));
        exit(1);
    }
    for (uint32_t at : {cached, uncached}) {
        void* want = (void*)(fe10_win + at);
        void* p = mmap(want, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED_NOREPLACE, fd, 0);
        if (p != want) {
            fprintf(stderr, "fe10: cannot map %s at %p: got %p (%s)\n", label, want, p, strerror(errno));
            exit(1);
        }
    }
    close(fd);
}
extern "C" char __executable_start[], etext[];
#else
static void aliasData(void);
static void commit(uint32_t lo, uint32_t hi) {
    if (mprotect((void*)(fe10_win + lo), hi - lo, PROT_READ | PROT_WRITE)) { perror("mprotect"); exit(1); }
}
static void mirror(uint32_t from, uint32_t to, uint32_t size) {
    FE10_VM_ADDR target = fe10_win + to;
    vm_prot_t cur, max;
    kern_return_t kr = mach_vm_remap(mach_task_self(), &target, size, 0, VM_FLAGS_FIXED | VM_FLAGS_OVERWRITE,
                                     mach_task_self(), fe10_win + from, FALSE, &cur, &max, VM_INHERIT_NONE);
    if (kr != KERN_SUCCESS) fprintf(stderr, "fe10: uncached mirror %#x -> %#x failed (%d)\n", from, to, kr);
}
#endif
static void wr32(uint32_t a, uint32_t v) { *(uint32_t*)(fe10_win + a) = v; }

/* FE10_DUMP_DATA=F: write every static data object as the game sees it at start (window bytes
   of each template, in fe10_win_images order) to F: compares a data-from-disc build with an
   FE10_DATA_EMBED=1 build */
static void dumpData() {
    const char* out = getenv("FE10_DUMP_DATA");
    if (!out) return;
    FILE* f = fopen(out, "wb");
    if (!f) return;
    for (const fe10_win_image* im = fe10_win_images; im->size; im++) {
        uint32_t hdr[2] = {im->addr, im->size};
        fwrite(hdr, sizeof hdr, 1, f);
        fwrite(FE10_WII(im->addr), 1, im->size, f);
    }
    fclose(f);
}

extern "C" void fe10_data_from_disc(const char* files) {
    if (!fe10_dol_nops) { dumpData(); return; }   /* FE10_DATA_EMBED=1 build: the templates hold everything */
    std::string path = std::string(files ? files : ".");
    while (path.size() > 1 && (path.back() == '/' || path.back() == '\\')) path.pop_back();
    size_t cut = path.find_last_of("/\\");
    path = (cut == std::string::npos ? std::string(".") : path.substr(0, cut)) + "/sys/main.dol";
    std::vector<uint8_t> d;
    if (fe10_disc_active()) {   /* no unpacked disc: main.dol out of the image */
        path = fe10_disc_path();
        d = fe10_disc_dol();
    } else if (FILE* f = fopen(path.c_str(), "rb")) {
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (n > 0x100) {
            d.resize((size_t)n);
            if (fread(d.data(), 1, d.size(), f) != d.size()) d.clear();
        }
        fclose(f);
    }
    auto be32 = [&](size_t o) { return (uint32_t)d[o] << 24 | (uint32_t)d[o + 1] << 16 | (uint32_t)d[o + 2] << 8 | d[o + 3]; };
    auto fileOff = [&](uint32_t a, uint32_t len) -> long {
        for (int i = 0; i < 18; i++) {
            uint32_t off = be32(i * 4), addr = be32(72 + i * 4), sz = be32(144 + i * 4);
            if (sz && a >= addr && a + len <= addr + sz && (size_t)off + (a - addr) + len <= d.size())
                return (long)off + (long)(a - addr);
        }
        return -1;
    };
    /* check first: every op inside main.dol and the hash of the bytes it reads as at build time */
    unsigned long long h = 0xcbf29ce484222325ull;
    bool ok = !d.empty();
    for (unsigned i = 0; ok && i < fe10_dol_nops; i++) {
        const fe10_dol_op& op = fe10_dol_ops[i];
        long o = fileOff(op.wii, op.len);
        if (o < 0) { ok = false; break; }
        for (unsigned k = 0; k < op.len; k++) h = (h ^ d[(size_t)o + k]) * 0x100000001b3ull;
    }
    if (!ok || h != fe10_dol_ops_hash) {
        fprintf(stderr, "fe10: %s: %s. The game needs main.dol of Fire Emblem: Radiant Dawn (US, RFEE01, "
                        "the revision this build was made from) to start.\n", path.c_str(), d.empty() ? "cannot read it" : "not the expected main.dol");
        fflush(nullptr);
        _exit(2);   /* the graphics threads are running already: exit() would end in a crash report */
    }
    for (unsigned i = 0; i < fe10_dol_nops; i++) {
        const fe10_dol_op& op = fe10_dol_ops[i];
        const uint8_t* src = d.data() + fileOff(op.wii, op.len);
        uint8_t* dst = (uint8_t*)FE10_WII(op.win);
        unsigned w = op.swap ? op.swap : 1;
        for (unsigned k = 0; k + w <= op.len; k += w)
            for (unsigned b = 0; b < w; b++) dst[k + b] = src[k + w - 1 - b];
    }
    if (getenv("FE10_TRACE_INIT"))
        fprintf(stderr, "fe10: %u data ops from %s\n", fe10_dol_nops, path.c_str());
    dumpData();
}

/* The 4 GB window at FE10_WIN_BASE (docs/port/P3_BOOT.md 1): reserved with a hint (never
   MAP_FIXED, which could replace an existing mapping) and checked. Regions committed: host
   memory, MEM1 (low memory, DOL data, arena), widened statics, MEM2. */
void fe10_host_init(void) {
#ifdef _WIN32
    initTextBoundsWin();
    fe10_win = FE10_WIN_BASE;
#if __has_feature(address_sanitizer)
    VirtualFree((void*)0x80000000ull, 0, MEM_RELEASE);   /* tools/windows/asan_run.py kept the ASan shadow off the window */
#endif
    winReleaseHold();   /* the regions fe10_win_hold kept free since main started */
    winAllocRegion(FE10_HOSTMEM_LO, FE10_HOSTMEM_HI, "HOSTMEM");
    winAllocRegion(FE10_WIDE_LO, FE10_WIDE_HI, "WIDE");
    sMem1Map = winMapMirror(0x80000000u, 0xC0000000u, FE10_MEM1_HI - 0x80000000u, "MEM1");
    sMem2Map = winMapMirror(0x90000000u, 0xD0000000u, FE10_MEM2_HI - 0x90000000u, "MEM2");
    fe10_heapover_reserve();   /* heapover.cpp: regions committed on first use */
    fe10_locale_init();
#elif defined(FE10_LINUX_X64)
    fe10_text_lo = (uintptr_t)__executable_start;   /* the executable's code (linked at 0x40000000) */
    fe10_text_hi = (uintptr_t)etext;
    fe10_win = FE10_WIN_BASE;
    linuxAllocRegion(FE10_HOSTMEM_LO, FE10_HOSTMEM_HI, "HOSTMEM");
    linuxAllocRegion(FE10_WIDE_LO, FE10_WIDE_HI, "WIDE");
    linuxMapMirror(0x80000000u, 0xC0000000u, FE10_MEM1_HI - 0x80000000u, "fe10-mem1");
    linuxMapMirror(0x90000000u, 0xD0000000u, FE10_MEM2_HI - 0x90000000u, "fe10-mem2");
    fe10_heapover_reserve();
    fe10_locale_init();
#else
    const uintptr_t G4 = 0x100000000ull;
    void* r = mmap((void*)FE10_WIN_BASE, G4, PROT_NONE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (r != (void*)FE10_WIN_BASE) {
        fprintf(stderr, "fe10: cannot reserve the game window at %#llx (got %p)\n", FE10_WIN_BASE, r);
        exit(1);
    }
    fe10_win = (uintptr_t)r;
    aliasData();
    commit(FE10_HOSTMEM_LO, FE10_HOSTMEM_HI);
    commit(FE10_MEM1_LO, FE10_MEM1_HI);
    commit(FE10_WIDE_LO, FE10_WIDE_HI);
    commit(FE10_MEM2_LO, FE10_MEM2_HI);
    /* uncached mirrors (P3 round 2): game code addresses MEM1/MEM2 also through
       0xC0000000 / 0xD0000000 (`(u32)p + 0x40000000`); same physical pages */
    mirror(0x80000000u, 0xC0000000u, FE10_MEM1_HI - 0x80000000u);
    mirror(0x90000000u, 0xD0000000u, FE10_MEM2_HI - 0x90000000u);
#endif
    sBump = (uint8_t*)FE10_WII(FE10_HOSTMEM_LO);
    sBumpEnd = (uint8_t*)FE10_WII(FE10_HOSTMEM_HI);
    FE10_POISON(sBump, (size_t)(sBumpEnd - sBump));
    /* __init_data: static data templates -> their window addresses */
    int nimg = 0;
    for (const fe10_win_image* im = fe10_win_images; im->size; im++, nimg++)
            memcpy(FE10_WII(im->addr), im->src, im->size);
    if (fe10_fn_count) {
        sFnByHost = (fe10_fn_ent*)malloc(sizeof(fe10_fn_ent) * fe10_fn_count);
        memcpy(sFnByHost, fe10_fn_table, sizeof(fe10_fn_ent) * fe10_fn_count);
        qsort(sFnByHost, fe10_fn_count, sizeof(fe10_fn_ent), [](const void* a, const void* b) {
            uintptr_t x = (uintptr_t)((const fe10_fn_ent*)a)->fn, y = (uintptr_t)((const fe10_fn_ent*)b)->fn;
            return x < y ? -1 : x > y;
        });
    }
    /* OS low memory globals (native byte order: read by host-compiled code) */
    wr32(0x80000028, 0x01800000);           /* physical MEM1 size */
    wr32(0x800000F0, 0x01800000);           /* simulated memory size */
    wr32(0x800000F8, 243000000);            /* bus clock */
    wr32(0x800000FC, 729000000);            /* CPU clock */
    wr32(0x80003118, 0x04000000);           /* MEM2 size */
    wr32(0x80003120, FE10_MEM2_ARENA_HI);
    fe10_locks_init();
    if (getenv("FE10_TRACE_INIT"))
        fprintf(stderr, "fe10: %d static data images copied, %u function handles\n", nimg,
                fe10_fn_count);
#ifdef _WIN32
    ZydisDecoderInit(&sZydisDecoder, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);
    if (!getenv("FE10_NO_CRASH_HANDLER")) {
        fe10_crash_init();
        signal(SIGABRT, [](int) {   /* abort() is no exception on Windows: it ended the process with exit code 3 and no word */
            fprintf(stderr, "fe10: abort() called, backtrace:\n");
            printBacktrace();
            fe10_crash_fatal(SIGABRT, NULL, NULL);
            fflush(stderr);
            _exit(3);
        });
#if __has_feature(address_sanitizer)
        AddVectoredExceptionHandler(0, vehHandler);   /* after ASan's, which commits its shadow memory on faults */
#else
        AddVectoredExceptionHandler(1, vehHandler);
#endif
    }
#else
#ifdef FE10_LINUX_X64
    ZydisDecoderInit(&sZydisDecoder, ZYDIS_MACHINE_MODE_LONG_64, ZYDIS_STACK_WIDTH_64);
    {   /* the fault handler runs on an alternate stack per thread only where one is set up; the
           game threads have their own stacks in HOSTMEM (os_rvl.cpp), deep enough for it */
    }
#endif
    if (!getenv("FE10_NO_CRASH_HANDLER")) {  /* sanitizer builds report on their own */
        fe10_crash_init();
        struct sigaction sa;
        memset(&sa, 0, sizeof sa);
        sa.sa_sigaction = crash;
        sa.sa_flags = SA_SIGINFO | SA_NODEFER;
        static const int sigs[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGABRT};
        for (int sg : sigs) sigaction(sg, &sa, NULL);
    }
#endif
}

#if !defined(_WIN32) && !defined(FE10_LINUX_X64)
/* Data alias (docs/port/P3_BOOT.md 2): the host image's __DATA_CONST and __DATA segments
   (C globals and statics of game and host objects, M1's generated data) are mapped a
   second time into the window at FE10_ALIAS_LO (same physical pages), so that a pointer to
   a host global has a 32-bit form: fe10_c32 gives the alias address, fe10_p32 of it points
   at the same memory. Raw `(u32)&global` truncation still does not work (site to fix). */
static uintptr_t sAliasLo, sAliasHi;
static void aliasData(void) {
    const struct mach_header_64* mh = (const struct mach_header_64*)_dyld_get_image_header(0);
    unsigned long n1 = 0, n2 = 0;
    uint8_t* c = getsegmentdata(mh, "__DATA_CONST", &n1);
    uint8_t* d = getsegmentdata(mh, "__DATA", &n2);
    uintptr_t lo = (uintptr_t)(c && n1 ? c : d), hi = (uintptr_t)d + n2;
    if (c && n1 && (uintptr_t)c + n1 > hi) hi = (uintptr_t)c + n1;
    if (d && (uintptr_t)d < lo) lo = (uintptr_t)d;
    const uintptr_t pg = 16384;
    lo &= ~(pg - 1);
    hi = (hi + pg - 1) & ~(pg - 1);
    if (hi - lo > FE10_ALIAS_HI - FE10_ALIAS_LO) {
        fprintf(stderr, "fe10: data segments too large for the alias region\n");
        return;
    }
    FE10_VM_ADDR target = fe10_win + FE10_ALIAS_LO;
    vm_prot_t cur, max;
    kern_return_t kr = mach_vm_remap(mach_task_self(), &target, hi - lo, 0, VM_FLAGS_FIXED | VM_FLAGS_OVERWRITE,
                                     mach_task_self(), lo, FALSE, &cur, &max, VM_INHERIT_NONE);
    if (kr != KERN_SUCCESS) {
        fprintf(stderr, "fe10: mach_vm_remap of the data segments failed (%d)\n", kr);
        return;
    }
    sAliasLo = lo;
    sAliasHi = hi;
    fe10_locale_init();
}
/* P4: string literals of host-compiled game code live in the executable's __TEXT,__cstring
   (outside the window); the game stores them in 32-bit slots (message ids, sound names).
   They get a copy in the window, one per literal address (read-only data, never freed). */
static uint32_t internString(const void* p) {
    static uintptr_t lo, hi;
    if (!hi) {
        unsigned long size = 0;
        const struct mach_header_64* mh = (const struct mach_header_64*)_dyld_get_image_header(0);
        uint8_t* d = getsectiondata(mh, "__TEXT", "__cstring", &size);
        lo = (uintptr_t)d;
        hi = lo + size;
    }
    uintptr_t a = (uintptr_t)p;
    if (a - lo >= hi - lo) return 0;
    static std::mutex mu;
    static std::unordered_map<uintptr_t, uint32_t> map;
    std::lock_guard<std::mutex> g(mu);
    uint32_t& w = map[a];
    if (!w) {
        size_t n = strlen((const char*)p) + 1;
        void* c = fe10_alloc(n, 4);
        memcpy(c, p, n);
        w = (uint32_t)((uintptr_t)c - fe10_win);
    }
    return w;
}
#endif

uint32_t fe10_c32_slow(const void* p) {
    uintptr_t a = (uintptr_t)p;
    /* a sign-extended Wii address (s32 that held a pointer) or a raw zero-extended one: the
       address itself (see emulateHw) */
    if (((a >> 32) == 0xFFFFFFFFu || (a >> 32) == 0) &&
        (((uint32_t)a >= 0x80000000u && (uint32_t)a < 0x94000000u) ||
         ((uint32_t)a >= 0xC0000000u && (uint32_t)a < 0xD4000000u)))
        return (uint32_t)a;
#if !defined(_WIN32) && !defined(FE10_LINUX_X64)
    if (a - sAliasLo < sAliasHi - sAliasLo) return (uint32_t)(FE10_ALIAS_LO + (a - sAliasLo));
#endif
    uint32_t h = fe10_fn2wii(p);
#if !defined(_WIN32) && !defined(FE10_LINUX_X64)
    if (!h) h = internString(p);
#else
    if (!h && a - fe10_win < 0x100000000ull) h = (uint32_t)(a - fe10_win);
#endif
    if (!h) fe10_p32_fail(p);
    return h;
}

/* handle table (docs/port/P3_BOOT.md 2) */
uint32_t fe10_fn2wii(const void* fn) {
    if (!sFnByHost) return 0;
    size_t lo = 0, hi = fe10_fn_count;
    while (lo < hi) {
        size_t m = (lo + hi) / 2;
        if ((uintptr_t)sFnByHost[m].fn < (uintptr_t)fn) lo = m + 1; else hi = m;
    }
    return lo < fe10_fn_count && sFnByHost[lo].fn == fn ? sFnByHost[lo].wii : 0;
}
void* fe10_wii2fn(uint32_t wii) {
    size_t lo = 0, hi = fe10_fn_count;
    while (lo < hi) {
        size_t m = (lo + hi) / 2;
        if (fe10_fn_table[m].wii < wii) lo = m + 1; else hi = m;
    }
    if (lo < fe10_fn_count && fe10_fn_table[lo].wii == wii) return fe10_fn_table[lo].fn;
    /* not a function: a bad pointer field read through fe10_p32. Once per address (it may be read every frame) */
    static uint32_t seen[16];
    static int nSeen;
    for (int i = 0; i < nSeen; i++) if (seen[i] == wii) return NULL;
    if (nSeen < 16) seen[nSeen++] = wii;
    fprintf(stderr, "fe10: no host function for Wii code address %#x (reported once)\n", wii);
#ifdef _WIN32
    void* bt[12];
    USHORT n = CaptureStackBackTrace(1, 12, bt, NULL);
    for (USHORT i = 0; i < n; i++) fprintf(stderr, "  #%u %p\n", (unsigned)i, bt[i]);
#endif
    return NULL;
}

void* fe10_alloc(size_t size, size_t align) {
    if (align < 32) align = 32;
    uintptr_t p = ((uintptr_t)sBump + align - 1) & ~(uintptr_t)(align - 1);
    if (p + size > (uintptr_t)sBumpEnd) { fprintf(stderr, "fe10: window full\n"); abort(); }
    sBump = (uint8_t*)(p + size + FE10_REDZONE);
    FE10_UNPOISON((void*)p, size);
    memset((void*)p, 0, size);
    return (void*)p;
}

/* ---- OS arenas (OSArena.c behaviour; values: docs/port/P3_BOOT.md 1) ---- */
static void* sMem1Lo = FE10_WII(FE10_MEM1_ARENA_LO);
static void* sMem1Hi = FE10_WII(FE10_MEM1_ARENA_HI);
static void* sMem2Lo = FE10_WII(FE10_MEM2_ARENA_LO);
static void* sMem2Hi = FE10_WII(FE10_MEM2_ARENA_HI);
void* OSGetMEM1ArenaLo(void) { return sMem1Lo; }
void* OSGetMEM1ArenaHi(void) { return sMem1Hi; }
void* OSGetMEM2ArenaLo(void) { return sMem2Lo; }
void* OSGetMEM2ArenaHi(void) { return sMem2Hi; }
void* OSGetArenaLo(void) { return sMem1Lo; }
void* OSGetArenaHi(void) { return sMem1Hi; }
void OSSetMEM1ArenaLo(void* p) { sMem1Lo = fe10_wptr(p); }
void OSSetMEM1ArenaHi(void* p) { sMem1Hi = fe10_wptr(p); }
void OSSetMEM2ArenaLo(void* p) { sMem2Lo = fe10_wptr(p); }
void OSSetMEM2ArenaHi(void* p) { sMem2Hi = fe10_wptr(p); }
void OSSetArenaLo(void* p) { sMem1Lo = fe10_wptr(p); }
void OSSetArenaHi(void* p) { sMem1Hi = fe10_wptr(p); }
/* OSAllocFromMEM1ArenaLo / ...Hi (OSArena.c) */
static void* arenaAlloc(void** lo, uint32_t size, uint32_t align, int fromHi, void** hi) {
    if (!align) align = 4;
    if (fromHi) {
        uintptr_t h = ((uintptr_t)*hi - size) & ~(uintptr_t)(align - 1);
        *hi = (void*)h;
        return (void*)h;
    }
    uintptr_t l = ((uintptr_t)*lo + align - 1) & ~(uintptr_t)(align - 1);
    *lo = (void*)(((l + size) + align - 1) & ~(uintptr_t)(align - 1));
    return (void*)l;
}
void* OSAllocFromMEM1ArenaLo(uint32_t size, uint32_t align) { return arenaAlloc(&sMem1Lo, size, align, 0, &sMem1Hi); }
void* OSAllocFromMEM1ArenaHi(uint32_t size, uint32_t align) { return arenaAlloc(&sMem1Lo, size, align, 1, &sMem1Hi); }
void* OSAllocFromMEM2ArenaLo(uint32_t size, uint32_t align) { return arenaAlloc(&sMem2Lo, size, align, 0, &sMem2Hi); }
void* OSAllocFromMEM2ArenaHi(uint32_t size, uint32_t align) { return arenaAlloc(&sMem2Lo, size, align, 1, &sMem2Hi); }

/* strcmp, strncpy (MSL) */
int fn_80291188(const char* a, const char* b) { return strcmp(a, b); }
char* fn_802910CC(char* d, const char* s, int n) { return strncpy(d, s, (size_t)n); }

/* ---- MEMGetNextListObject (NW4R copy at 0x802BC2A4) ---- */
struct HostMEMList { void* head; void* tail; uint16_t num; uint16_t offset; };
struct HostMEMLink { void* prev; void* next; };
/* weak: fe10_host's os_mem.c has the Wii-layout list (P3 round 2); M1 keeps this one */
__attribute__((weak)) void* sound_ut_list_get_next(void* list, void* obj) {
    HostMEMList* l = (HostMEMList*)fe10_wptr(list);
    obj = fe10_wptr(obj);
    if (!obj) return l->head;
    return ((HostMEMLink*)((uint8_t*)obj + l->offset))->next;
}

/* ---- __construct_new_array (MWCC runtime, NMWException.cpp) ----
   block layout: [0] element size, [1] count (16-byte header), elements follow. */
void* fn_8028BE18(void* block, void* (*ctor)(void*), void* dtor, uint32_t size, uint32_t n) {
    (void)dtor;
    if (!block) return NULL;
    ((uint32_t*)block)[0] = size;
    ((uint32_t*)block)[1] = n;
    uint8_t* p = (uint8_t*)block + 0x10;
    if (ctor)
        for (uint32_t i = 0; i < n; i++) ctor(p + i * size);
    return (uint8_t*)block + 0x10;
}

/* ---- __construct_array / __destroy_arr (MWCC runtime, NMWException.cpp) and
        __register_global_object (global_destructor_chain.c) ----
   MWCC constructor/destructor pointers take (object, flag): ctor flag 1, dtor flag -1. */
/* the flag is an int here: many game destructors take it as s32, and a Win64 caller leaves the upper
   bits of a short argument undefined (-1 arrived as 65535, "> 0": the destructor freed the element) */
typedef void* (*fe10_ctordtor)(void*, int);
void fn_8028BFD8(void* p, fe10_ctordtor ctor, fe10_ctordtor dtor, uint32_t size, uint32_t n) {
    (void)dtor;
    if (ctor)
        for (uint32_t i = 0; i < n; i++) ctor((uint8_t*)p + i * size, 1);
}
void fn_8028C0D0(void* p, fe10_ctordtor dtor, uint32_t size, uint32_t n) {
    if (dtor)
        for (uint32_t i = n; i-- > 0;) dtor((uint8_t*)p + i * size, -1);
}
/* static objects are never destroyed on the host (the Wii never runs the chain either) */
void fn_8028BDB8(void* obj, void* dtor, void* node) { (void)obj; (void)dtor; (void)node; }
/* the same three under their runtime names (some game files call them by name) */
void __construct_array(void* p, fe10_ctordtor ctor, fe10_ctordtor dtor, uint32_t size, uint32_t n) {
    fn_8028BFD8(p, ctor, dtor, size, n);
}
void __destroy_arr(void* p, fe10_ctordtor dtor, uint32_t size, uint32_t n) { fn_8028C0D0(p, dtor, size, n); }
void __register_global_object(void* obj, void* dtor, void* node) { fn_8028BDB8(obj, dtor, node); }

} /* extern "C" */

/* ---- lock objects ----
   Game code calls them through the vtable (slot 0 = lock, slot 2 = unlock, MWCC slot
   offsets 0x08/0x10). The Wii objects are constructed by static initialisers we do not
   run, so the host constructs its own object (host vptr) in the storage of the game
   symbol. */
struct HostLock {
    virtual int lock() { return 0; }
    virtual int slot1() { return 0; }
    virtual int unlock() { return 0; }
    uint8_t mutex[0x18];
};
extern "C" {
/* rO name table lock: `#define LOCK ((Lock*)lbl_803CD828)` in fn_80075AC0.cpp */
alignas(16) uint8_t lbl_803CD828[0x40];
/* rI file manager statics (fn_fe.h, host build: one shared copy, see M1_NOTES) */
alignas(16) uint8_t fe10_fe_sA[0x20];
alignas(16) uint8_t fe10_fe_sB[0x20];
alignas(16) uint8_t fe10_fe_sPad[0x20];
alignas(16) uint8_t fe10_fe_sLock[0x40];
alignas(16) uint8_t fe10_fe_sQ1[0x40];
alignas(16) uint8_t fe10_fe_sQ2[0x40];
alignas(16) uint8_t fe10_fe_sThread[0x400];
alignas(16) uint8_t fe10_fe_sStack[0x2000];

void fe10_locks_init(void) {
    static_assert(sizeof(HostLock) <= 0x40, "lock storage");
    new (lbl_803CD828) HostLock();
    new (fe10_fe_sLock) HostLock();
    /* empty MEMLists; offset of the link inside the entry is irrelevant while empty */
}
}

/* ---- MSL "C" locale (_current_locale, lbl_80393728) ----
   Game code (rI fn_802383F4.cpp up()/low()) follows lbl_80393728.c->cls / ->lower. The
   DOL object holds Wii pointers to MSL ctype tables, so the host defines a copy in the Wii
   layout (P3 round 3: the game's LocS/Loc are Wii layout, 32-bit pointer slots):
   LocS { u8 p[0x38]; u32 c; } and Loc { u8 p[8]; u32 cls; u8 pc[4]; u32 lower; }, slots =
   alias addresses of host globals, filled by fe10_locale_init() once the alias exists.
   Only the bits the game reads are filled (0x200 = upper case). */
namespace {
struct HostLoc { uint8_t p[8]; uint32_t cls; uint8_t pc[4]; uint32_t lower; };
struct HostLocS { uint8_t p[0x38]; uint32_t c; };
uint16_t sCls[256];
uint8_t sLower[256];
HostLoc sLoc;
}
extern "C" HostLocS lbl_80393728 = {{0}, 0};
static void fe10_locale_init(void) {
    for (int i = 0; i < 256; i++) {
        sLower[i] = (uint8_t)(i >= 'A' && i <= 'Z' ? i + 32 : i);
        sCls[i] = (uint16_t)(i >= 'A' && i <= 'Z' ? 0x200 : 0);
    }
#if defined(_WIN32) || defined(FE10_LINUX_X64)
    /* PE/ELF .bss lives inside [0, 4GB) at 0x40xxxxxx; no alias segment needed */
    sLoc.cls = (uint32_t)((uintptr_t)sCls - fe10_win);
    sLoc.lower = (uint32_t)((uintptr_t)sLower - fe10_win);
    lbl_80393728.c = (uint32_t)((uintptr_t)&sLoc - fe10_win);
#else
    sLoc.cls = fe10_c32_slow(sCls);
    sLoc.lower = fe10_c32_slow(sLower);
    lbl_80393728.c = fe10_c32_slow(&sLoc);
#endif
}

/* Pooled data access (MWCC addresses several objects of a unit through one base, base+off
   crossing into the next object): the window objects are placed separately, so map
   base+off through the Wii addresses (fe10_data_table, tools/port/gen_data.py). */
struct fe10_data_ent { unsigned wii, win, size; };
extern "C" const fe10_data_ent fe10_data_table[];
extern "C" const unsigned fe10_data_count;
extern "C" void* fe10_pool(const void* base, unsigned off) {
    const uint32_t w = (uint32_t)((uintptr_t)base - fe10_win);
    static std::unordered_map<uint32_t, uint32_t> byWin;   /* window -> wii */
    static std::once_flag once;
    std::call_once(once, [] { for (unsigned i = 0; i < fe10_data_count; i++) byWin[fe10_data_table[i].win] = fe10_data_table[i].wii; });
    auto it = byWin.find(w);
    if (it == byWin.end()) return (char*)base + off;
    const uint32_t a = it->second + off;
    size_t lo = 0, hi = fe10_data_count;
    while (lo < hi) {   /* last entry with wii <= a */
        size_t m = (lo + hi) / 2;
        if (fe10_data_table[m].wii <= a) lo = m + 1; else hi = m;
    }
    if (lo == 0) return (char*)base + off;
    const fe10_data_ent& e = fe10_data_table[lo - 1];
    if (a >= e.wii + e.size) return (char*)base + off;
    return (void*)(fe10_win + e.win + (a - e.wii));
}

#if (defined(_WIN32) || defined(FE10_LINUX_X64)) && !defined(FE10_AURORA)
/* Headless builds and fe10data_dump do not compile gx_aurora.cpp; provide a no-op default for this weak hook. */
extern "C" void fe10_trace_alloc(void*, int) {}
#endif
