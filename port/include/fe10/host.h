/* fe10/host.h: host-side services of port/rvl-extra (not seen by game code). */
#ifndef FE10_HOST_H
#define FE10_HOST_H
#include <stddef.h>
#include <stdint.h>

/* P3 memory model (docs/port/P3_BOOT.md 1): the 4 GB game window is at a fixed host
   address, and a 32-bit game pointer is the Wii virtual address itself:
   host pointer = FE10_WIN_BASE + wii address. The generated data objects are absolute
   symbols in it (tools/port/gen_data.py WIN_BASE must match: both follow the CMake option
   FE10_WIN_BASE). iOS devices cannot map anything this high: their build moves the window
   below their address-space ceiling (docs/port/IOS.md "Real devices"). */
/* FE10_LOWWIN: the window starts at address 0 and the executable is linked below 4 GB
   (Windows x64 and Linux x86-64, docs/port/WINDOWS.md 3.2, docs/port/LINUX.md) */
#if defined(_WIN32) || (defined(__linux__) && defined(__x86_64__))
#define FE10_LOWWIN 1
#endif
#ifndef FE10_WIN_BASE
#ifdef FE10_LOWWIN
#define FE10_WIN_BASE 0ull
#else
#define FE10_WIN_BASE 0x500000000000ull
#endif
#endif
#define FE10_MEM1_LO 0x80000000u
#define FE10_MEM1_HI 0x81800000u
#define FE10_MEM2_LO 0x90000000u
#define FE10_MEM2_HI 0x94000000u
#define FE10_MEM1_ARENA_LO 0x804F0000u
#define FE10_MEM1_ARENA_HI 0x81780000u
#define FE10_MEM2_ARENA_LO 0x90000800u
#define FE10_MEM2_ARENA_HI 0x933E0000u
#define FE10_WIDE_LO 0x84000000u   /* widened static data (gen_data.py WIDE_BASE) */
#define FE10_WIDE_HI 0x88000000u
#define FE10_HOSTMEM_LO 0x10000000u /* fe10_alloc: host-only allocations, stacks */
#define FE10_HOSTMEM_HI 0x30000000u
#define FE10_ALIAS_LO 0x60000000u   /* alias of the host image's __DATA_CONST/__DATA segments */
#define FE10_ALIAS_HI 0x80000000u
#define FE10_WII(a) ((void*)(uintptr_t)(FE10_WIN_BASE + (uint32_t)(a)))
/* Pointer arguments that reach the SDK layer as truncated 32-bit values (m2c / draft code
   passes `u32 lo = OSGetMEM1ArenaLo()` on): under the identity model the low 32 bits are the
   Wii address, so a value below 4 GB or sign-extended from 32 bits is rebased into the
   window. Real host pointers pass unchanged. */
static inline void* fe10_wptr(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a && ((a >> 32) == 0 || (a >> 32) == 0xFFFFFFFFu)) return FE10_WII(a);
    return (void*)p;
}

#ifdef __cplusplus
extern "C" {
#endif
extern uintptr_t fe10_win;
#ifdef FE10_LOWWIN
extern uintptr_t fe10_text_lo, fe10_text_hi;
#endif
void fe10_host_init(void);                 /* window, arena, lock objects, static data */
void fe10_locks_init(void);
void* fe10_alloc(size_t size, size_t align); /* zeroed memory inside the window */
__attribute__((noreturn)) void fe10_exit_now(void);   /* end the process at once, no unload code (exit_now.cpp) */
__attribute__((noreturn)) void fe10_exit_with(int code);   /* the same with an exit code */
void fe10_stub_called(const char* name);   /* abort-on-call stubs (generated) */
void fe10_stub_inert(const char* name);    /* log-once stubs of SDK groups not needed to boot */
void fe10_set_files_root(const char* dir); /* dvd_folder.cpp */
void fe10_data_from_disc(const char* files); /* os_min.cpp: game data bytes from <files>/../sys/main.dol */
void fe10_irq_post(void (*fn)(void*), void* arg); /* os_rvl.cpp: run fn(arg) as an interrupt handler */
uint32_t fe10_fn2wii(const void* fn);      /* handle table: host function -> Wii address (0: none) */
void* fe10_wii2fn(uint32_t wii);           /* Wii function address -> host function (NULL: none) */
#ifdef __cplusplus
}
#endif
#endif
