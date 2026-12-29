/* P4: resource handles written through an out-slot (rA tplLoadAndBind / tplLoadAndBindFlags, TPL
   archives). The game functions store a 32-bit handle (the Wii slot width): right for slots
   inside Wii-layout objects (`&o->res`, FE10_P32 / u32 fields), wrong for host pointer
   variables (`void* lbl_804CB580` statics are 8 bytes on the host, as are locals): the upper
   half kept its old content. In C++ these overloads take every `T**` argument (an exact match
   beats the game's `void*` prototype) and widen the handle. */
#ifndef FE10_RES_SLOT_H
#define FE10_RES_SLOT_H
#include "fe10/names.h"
#if defined(__cplusplus) && TARGET_PC
extern "C" void fe10_res_open(uint32_t* out, const void* src, uint32_t arg);
template <class T, class S>
inline void tplLoadAndBind(T** out, S src) {
    uint32_t v = 0;
    fe10_res_open(&v, (const void*)src, 0);
    *out = (T*)fe10_p32(v);
}
template <class T, class S, class A>
inline void tplLoadAndBindFlags(T** out, S src, A arg) {
    uint32_t v = 0;
    fe10_res_open(&v, (const void*)src, (uint32_t)arg);
    *out = (T*)fe10_p32(v);
}
/* the release tplRelease(void* slot) clears a 32-bit slot: for a host pointer variable the
   upper half stayed 0x5000 (non-null, window base) and later code used it as a header */
extern "C" void fe10_res_close(uint32_t* slot);
template <class T>
inline void tplRelease(T** slot) {
    uint32_t v = fe10_c32((const void*)*slot);
    fe10_res_close(&v);
    *slot = 0;
}
#endif
#endif
