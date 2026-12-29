/* fe10/vcall.h: MWCC-layout virtual dispatch for the host (P3, docs/port/P3_BOOT.md 3).
 *
 * For class families whose code mixes clang-compiled virtual calls with raw-offset code
 * written against the MWCC layout (vptr = one 32-bit word, members right after it), the host
 * declaration (TARGET_PC branch of the class header) drops `virtual`: the vptr becomes an
 * explicit `u32` member at its MWCC offset, holding the 32-bit window address of the
 * generated vtable (gen_data.py: host slot array, MWCC 8-byte header dropped, host function
 * pointers), and each virtual method becomes an inline dispatcher through that table.
 * Hand-written vtable stores (`*(void***)p = lbl_X`) become FE10_SETVT (4-byte store).
 * Only included under TARGET_PC.
 */
#ifndef FE10_VCALL_H
#define FE10_VCALL_H
#include <stdint.h>
#include "fe10/endian.h"

/* the generated vtable at window address `vt`; MWCC slot offset `slot` (0x08 = first) */
static inline void* fe10_vslot(uint32_t vt, unsigned slot) {
    return ((void* const*)fe10_p32(vt))[(slot - 8) / 4];
}
#ifdef __cplusplus
/* Type an argument is passed as. The declared slot type can be narrower than the parameter of the
   function behind the slot (u8 here, int there). PowerPC and arm64 macOS callers extend a narrow
   argument; Win64 leaves the rest of the register or stack slot undefined, so it is passed as int there. */
template <class A, bool Narrow> struct Fe10VArg { typedef A T; };
#ifdef _WIN32
template <class A> struct Fe10VArg<A, true> { typedef int T; };
#endif
#define FE10_VARG(A) typename Fe10VArg<A, (__is_integral(A) && sizeof(A) < sizeof(int))>::T
template <class R, class T, class... A>
static inline R fe10_vcall(T* obj, unsigned vptrOff, unsigned slot, A... a) {
    uint32_t vt = *(const uint32_t*)((const char*)obj + vptrOff);
    return ((R(*)(T*, FE10_VARG(A)...))fe10_vslot(vt, slot))(obj, a...);
}
/* same, with the vptr word passed directly (classes converted by tools/port/vconv.py
   declare it as the member `fe10_vt` at the MWCC position) */
template <class R, class T, class... A>
static inline R fe10_vcall_vt(T* obj, uint32_t vt, unsigned slot, A... a) {
    if constexpr (__is_pointer(R)) {
        /* the implementation may be declared with a 32-bit result (u32 / int holding a Wii-layout
           pointer, e.g. menuNodeSlot44EntryAt): a value without the upper half is a window offset */
        uintptr_t r = ((uintptr_t(*)(T*, FE10_VARG(A)...))fe10_vslot(vt, slot))(obj, a...);
        if (r >> 32 == 0 && r >= 0x10000) return (R)fe10_p32((uint32_t)r);
        return (R)r;
    } else {
        return ((R(*)(T*, FE10_VARG(A)...))fe10_vslot(vt, slot))(obj, a...);
    }
}
#endif
#ifdef __cplusplus
/* `delete p` of an MWCC-layout object: its virtual deleting destructor (this, 1) at MWCC slot
   `slot`, vptr word at byte `vptrOff` (a host `delete` would free() game heap memory) */
template <class T>
static inline void fe10_vdelete(T* obj, unsigned vptrOff, unsigned slot) {
    if (obj) fe10_vcall<void>(obj, vptrOff, slot, 1);
}
#endif
/* store a vtable address into the 32-bit vptr word at `p` */
#define FE10_SETVT(p, vtbl) (*(uint32_t*)(void*)(p) = fe10_c32((const void*)(vtbl)))
#endif
