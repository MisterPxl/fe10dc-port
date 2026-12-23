/* fe10/endian.h: big-endian file fields and 32-bit pointer fields for the native port.
 *
 * Two problems, one header:
 *
 *  1. Disc data is big-endian. Game code that reads it with plain loads (`*(u32*)p`,
 *     struct members over file data) needs a byte swap on the host.
 *  2. The game keeps pointers in 32-bit slots: relocated pointer fields inside loaded
 *     files, `u32`/`s32` struct fields and arguments, Wii-layout runtime structs that
 *     other code addresses by raw offset. A 64-bit pointer does not fit.
 *
 * Strategy chosen for M1 ("compressed pointers", see docs/port/M1_NOTES.md):
 *  - All game memory (heaps, loaded files) lives in one 4 GB-aligned window of the
 *    host address space starting at fe10_win (see port/rvl-extra/os_min.cpp).
 *  - A 32-bit pointer value is the offset inside that window. Because the window is
 *    4 GB-aligned, the game's own `(u32)ptr` truncation already yields that offset, so
 *    the IS-container relocation (`field += (u32)base`) keeps working unchanged.
 *  - Going back (u32 -> pointer) needs fe10_p32() on the host. 0 stays NULL (the first
 *    page of the window is never handed out).
 *
 * On MWCC (TARGET_PC undefined) every macro here reduces to the plain type or a plain
 * cast, so a header that uses them compiles to the same code as before.
 */
#ifndef FE10_ENDIAN_H
#define FE10_ENDIAN_H

#if TARGET_PC
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
extern uintptr_t fe10_win;              /* base of the 4 GB game window */
#if (defined(_WIN32) || (defined(__linux__) && defined(__x86_64__))) && !defined(FE10_LOWWIN)
#define FE10_LOWWIN 1   /* window at address 0, executable below 4 GB (fe10/host.h) */
#endif
#ifdef FE10_LOWWIN
extern uintptr_t fe10_text_lo, fe10_text_hi; /* PE/ELF .text bounds: function pointers map via fe10_fn2wii */
#endif
void fe10_p32_fail(const void* p);      /* aborts: pointer outside the window */
uint32_t fe10_fn2wii(const void* fn);   /* P3 handle table: host function -> Wii address */
void* fe10_wii2fn(uint32_t wii);        /* Wii text address -> host function */
uint32_t fe10_c32_slow(const void* p);  /* host global (data alias) or host function -> 32-bit; else abort */
void* fe10_pool(const void* base, unsigned off);   /* pooled base+off across window objects (os_min.cpp) */
#ifdef __cplusplus
}
#endif

/* u32 window offset -> pointer
   (P3: the value is the Wii address; Wii text addresses are code handles and map to the
   host function, docs/port/P3_BOOT.md 2) */
static inline void* fe10_p32(uint32_t v) {
    if (v - 0x80004000u < 0x0035C9A0u) return fe10_wii2fn(v);
    return v ? (void*)(fe10_win + v) : (void*)0;
}
/* integer that the code hands to a pointer parameter (tools/port/argptr.py --values): a Wii
   address (or the low half of a window pointer) -> the window pointer; small values (NULL,
   sentinels like 3 for "process layer 3") stay raw */
static inline void* fe10_i2p(uint32_t v) {
    return v < 0x10000u ? (void*)(uintptr_t)v : fe10_p32(v);
}
/* pointer -> u32 window offset (checked; host globals -> their alias in the window, host
   functions -> their Wii address: fe10_c32_slow, docs/port/P3_BOOT.md 2) */
static inline uint32_t fe10_c32(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a + 0x10000u < 0x20000u) return (uint32_t)a;   /* NULL and small integers (also -1 and
                                                         other small negative sentinels) kept in
                                                         pointer slots */
#ifdef FE10_LOWWIN
    if (a >= fe10_text_lo && a < fe10_text_hi) return fe10_c32_slow(p);
#endif
    if (a - fe10_win >= 0x100000000ull) return fe10_c32_slow(p);
    return (uint32_t)(a - fe10_win);
}
/* Wii absolute address in game code (`*(u32*)0x800000F8`, OS globals / low memory) -> its
   window address (P3 identity model, docs/port/P3_BOOT.md 1) */
#define FE10_ABS(a) (fe10_win + (uint32_t)(a))
#define FE10_POOL(base, off) ((u8*)fe10_pool((base), (off)))
/* pointer -> integer of pointer width, for alignment arithmetic like `(u32)p & ~3` */
#define FE10_PTRINT(p) ((uintptr_t)(p))

/* big-endian loads/stores from byte pointers */
static inline uint16_t fe10_ld16(const void* p) { const uint8_t* b = (const uint8_t*)p; return (uint16_t)(b[0] << 8 | b[1]); }
static inline uint32_t fe10_ld32(const void* p) {
    const uint8_t* b = (const uint8_t*)p;
    return (uint32_t)b[0] << 24 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 8 | b[3];
}
/* word of a table that is either game file data (big-endian) or its DOL default table
   (wii_data.txt: native words, e.g. the forge list lbl_803715F0): the word's own window
   offset (= Wii address) tells them apart */
static inline uint32_t fe10_ld32_fd(const void* p) {
    uint32_t a = (uint32_t)(uintptr_t)p;
    return a < 0x80430000u ? *(const uint32_t*)p : fe10_ld32(p);
}
static inline void fe10_st32(void* p, uint32_t v) {
    uint8_t* b = (uint8_t*)p; b[0] = (uint8_t)(v >> 24); b[1] = (uint8_t)(v >> 16); b[2] = (uint8_t)(v >> 8); b[3] = (uint8_t)v;
}
static inline void fe10_st16(void* p, uint16_t v) { uint8_t* b = (uint8_t*)p; b[0] = (uint8_t)(v >> 8); b[1] = (uint8_t)v; }

#ifdef __cplusplus
/* FE10_VARARG_SCAN (tools/port/varscan.py only, never in the build): the wrapper types get a
   user-provided destructor, so clang rejects every place that passes one through `...`
   (printf-style game functions read a pointer / int there, not the 4-byte wrapper object). */
#ifdef FE10_VARARG_SCAN
#define FE10_SCAN_DTOR(n) ~n() {}
#else
#define FE10_SCAN_DTOR(n)
#endif
/* Big-endian integer as a struct member over file data. */
struct alignas(4) be32 {
    FE10_SCAN_DTOR(be32)
    uint8_t b[4];
    operator uint32_t() const { return fe10_ld32(b); }
    be32& operator=(uint32_t v) { fe10_st32(b, v); return *this; }
    be32& operator+=(uint32_t v) { fe10_st32(b, fe10_ld32(b) + v); return *this; }
    be32& operator|=(uint32_t v) { fe10_st32(b, fe10_ld32(b) | v); return *this; }
};
struct alignas(2) be16 {
    FE10_SCAN_DTOR(be16)
    uint8_t b[2];
    operator uint16_t() const { return fe10_ld16(b); }
    be16& operator=(uint16_t v) { fe10_st16(b, v); return *this; }
};

/* Big-endian float field (file data) */
struct alignas(4) bef32 {
    FE10_SCAN_DTOR(bef32)
    uint8_t b[4];
    operator float() const { uint32_t u = fe10_ld32(b); float f; __builtin_memcpy(&f, &u, 4); return f; }
    bef32& operator=(float f) { uint32_t u; __builtin_memcpy(&u, &f, 4); fe10_st32(b, u); return *this; }
};
/* Big-endian 64-bit field (file data: save headers) */
struct alignas(8) be64 {
    FE10_SCAN_DTOR(be64)
    uint8_t b[8];
    operator uint64_t() const { return (uint64_t)fe10_ld32(b) << 32 | fe10_ld32(b + 4); }
    be64& operator=(uint64_t v) { fe10_st32(b, (uint32_t)(v >> 32)); fe10_st32(b + 4, (uint32_t)v); return *this; }
};
/* Signed big-endian 16-bit field (file data) */
struct alignas(2) bes16 {
    FE10_SCAN_DTOR(bes16)
    uint8_t b[2];
    operator int16_t() const { return (int16_t)fe10_ld16(b); }
    bes16& operator=(int16_t v) { fe10_st16(b, (uint16_t)v); return *this; }
};
/* Signed big-endian 32-bit field (data: AI script commands, opcode tables) */
struct alignas(4) bes32 {
    FE10_SCAN_DTOR(bes32)
    uint8_t b[4];
    operator int32_t() const { return (int32_t)fe10_ld32(b); }
    bes32& operator=(int32_t v) { fe10_st32(b, (uint32_t)v); return *this; }
};
/* Native-endian 32-bit pointer slot (runtime structs that keep the Wii layout). */
template <class T> struct ptr32 {
    uint32_t v;
    FE10_SCAN_DTOR(ptr32)
    ptr32() = default;
    ptr32(T* p) : v(fe10_c32((const void*)p)) {}
    template <class U> ptr32(const ptr32<U>& o) : v(o.v) {}   /* ptr32<T> -> ptr32<const void> */
    /* one conversion function (const volatile: also `volatile ptr32<T>` slots); two would make
       calls through function-pointer slots `p->fn(x)` ambiguous */
    operator T*() const volatile { return (T*)fe10_p32(v); }
    T* operator->() const { return (T*)fe10_p32(v); }
    T* operator->() const volatile { return (T*)fe10_p32(v); }
    ptr32& operator=(T* p) { v = fe10_c32((const void*)p); return *this; }
    void operator=(T* p) volatile { v = fe10_c32((const void*)p); }
    template <class U> ptr32& operator=(const ptr32<U>& o) { v = o.v; return *this; }  /* slot to slot */
    /* pointer arithmetic on the slot (script cursors: `p->cur++`, `p->cur += 2`) */
    T* operator++(int) { T* o = *this; *this = o + 1; return o; }
    ptr32& operator++() { *this = (T*)*this + 1; return *this; }
    T* operator--(int) { T* o = *this; *this = o - 1; return o; }
    ptr32& operator--() { *this = (T*)*this - 1; return *this; }
    ptr32& operator+=(long n) { *this = (T*)*this + n; return *this; }
    ptr32& operator-=(long n) { *this = (T*)*this - n; return *this; }
    /* C-style casts in game code: (OtherT*)slot, (u32)slot (= the window offset) */
    template <class U> explicit operator U*() const { return (U*)fe10_p32(v); }
    explicit operator uint32_t() const { return v; }
    explicit operator int32_t() const { return (int32_t)v; }
    explicit operator long() const { return (long)v; }
    explicit operator unsigned long() const { return v; }
    explicit operator bool() const { return v != 0; }
};
/* Pass a 32-bit slot to a function that takes `T**` (a cursor it advances, an out
   parameter): `fn(fe10_slot(&obj->cur))`. The callee works on a host copy; the temporary
   writes it back to the slot at the end of the full expression. */
template <class T> struct fe10_slotref {
    ptr32<T>* s;
    T* t;
    ~fe10_slotref() { *s = t; }
    operator T**() { return &t; }
    operator T*&() { return t; }   /* `T*&` parameters (swap helpers) */
    template <class U> explicit operator U**() { return (U**)&t; }
};
template <class T> static inline fe10_slotref<T> fe10_slot(ptr32<T>* p) { return fe10_slotref<T>{p, (T*)*p}; }
template <class T> static inline fe10_slotref<T> fe10_ref(ptr32<T>& p) { return fe10_slotref<T>{&p, (T*)p}; }
/* Big-endian 32-bit pointer slot (relocated pointer fields inside loaded files). */
template <class T> struct alignas(4) bptr32 {
    FE10_SCAN_DTOR(bptr32)
    uint8_t b[4];
    operator T*() const { return (T*)fe10_p32(fe10_ld32(b)); }
    T* operator->() const { return (T*)fe10_p32(fe10_ld32(b)); }
    bptr32& operator=(T* p) { fe10_st32(b, fe10_c32(p)); return *this; }
    template <class U> explicit operator U*() const { return (U*)fe10_p32(fe10_ld32(b)); }
    explicit operator uint32_t() const { return fe10_ld32(b); }
};
/* Parameter type for prototypes that declare a pointer argument as u32/s32.
   Callers keep passing the 32-bit value; the callee (defined with a real pointer
   parameter) receives the expanded pointer. One pointer member -> passed in x0..x7
   exactly like a pointer under AAPCS64. */
struct p32arg {
    void* p;
    p32arg(uint32_t v) : p(fe10_p32(v)) {}
    p32arg(const void* q) : p((void*)q) {}
    p32arg(const be32& b) : p(fe10_p32(fe10_ld32(b.b))) {}   /* big-endian data word holding a Wii address */
    /* exact matches, so that `0`, `s32`, `u16`, LP64 `long`, LLP64 `long long` arguments are not ambiguous */
    p32arg(int v) : p(fe10_p32((uint32_t)v)) {}
    p32arg(long v) : p(fe10_p32((uint32_t)v)) {}
    p32arg(unsigned long v) : p(fe10_p32((uint32_t)v)) {}
#ifdef _WIN32
    p32arg(long long v) : p(fe10_p32((uint32_t)v)) {}
    p32arg(unsigned long long v) : p(fe10_p32((uint32_t)v)) {}
#endif
    /* callbacks passed where a 32-bit value was declared */
    template <class R, class... A> p32arg(R (*f)(A...)) : p((void*)f) {}
    template <class R, class... A> p32arg(R (*f)(A..., ...)) : p((void*)f) {}
};
/* Return type for C++ prototypes whose caller code treats a returned pointer as a 32-bit
   integer (`int h = fn_X(); ... (T*)h`): the callee returns a real pointer (x0); the caller
   converts it to the window offset (checked) where it needs an integer, or uses it as a
   pointer. One pointer member -> returned in x0 exactly like a pointer under AAPCS64. */
struct p32ret {
    FE10_SCAN_DTOR(p32ret)
    void* p;
    operator uint32_t() const { return fe10_c32(p); }
    template <class T> operator T*() const { return (T*)p; }
};
/* Parameter type for C++ prototypes where the callee is defined with a 32-bit integer that
   holds a pointer (slot model: it stores or compares the window offset) and the callers pass
   pointers or integers. One 32-bit member -> passed in a GPR like a u32. */
struct i32arg {
    uint32_t v;
    i32arg(uint32_t x) : v(x) {}
    i32arg(int x) : v((uint32_t)x) {}
    i32arg(long x) : v((uint32_t)x) {}
    i32arg(unsigned long x) : v((uint32_t)x) {}
#ifdef _WIN32
    i32arg(long long x) : v((uint32_t)x) {}
    i32arg(unsigned long long x) : v((uint32_t)x) {}
#endif
    i32arg(const void* q) : v(fe10_c32(q)) {}
    template <class T> i32arg(const ptr32<T>& q) : v(q.v) {}
};
/* One word of a process script written in C++ as `static void* s[] = { (void*)0x2003, lbl_X,
   (void*)fn_Y, ... }` (P3 round 2): 32-bit on the host, integers kept, addresses as window
   addresses (code: Wii text address).  Dynamic initialisation (host static init). */
struct fe10_sw {
    uint32_t v;
    fe10_sw(int x) : v((uint32_t)x) {}
    fe10_sw(long x) : v((uint32_t)x) {}
#ifdef FE10_LOWWIN
#ifdef _WIN32
    fe10_sw(long long x) : v((uint32_t)x) {}
    fe10_sw(unsigned long long x) : v((uint32_t)x) {}
#endif
    fe10_sw(const void* p)
        : v(((uintptr_t)p >= fe10_text_lo && (uintptr_t)p < fe10_text_hi)
                ? fe10_c32(p)
                : ((uintptr_t)p < 0x100000000ull ? (uint32_t)(uintptr_t)p : fe10_c32(p))) {}
#else
    fe10_sw(const void* p) : v((uintptr_t)p < 0x100000000ull ? (uint32_t)(uintptr_t)p : fe10_c32(p)) {}
#endif
    template <class R, class... A> fe10_sw(R (*f)(A...)) : v(fe10_c32((const void*)f)) {}
};
#define FE10_SW fe10_sw
/* A u64 field of a Wii-layout object that other code also reads as two u32 words (item flags
   at +0x38, unit flags at +0x108: `*(u32*)(p + 4) & 0x11`). Stored as two native words in Wii
   order (high word first), so both views agree; the u64 view converts. */
struct fe10_wii_u64 {
    FE10_SCAN_DTOR(fe10_wii_u64)
    uint32_t h, l;
    operator uint64_t() const { return ((uint64_t)h << 32) | l; }
    fe10_wii_u64& operator=(uint64_t v) { h = (uint32_t)(v >> 32); l = (uint32_t)v; return *this; }
    fe10_wii_u64& operator|=(uint64_t v) { h |= (uint32_t)(v >> 32); l |= (uint32_t)v; return *this; }
    fe10_wii_u64& operator&=(uint64_t v) { h &= (uint32_t)(v >> 32); l &= (uint32_t)v; return *this; }
    fe10_wii_u64& operator^=(uint64_t v) { h ^= (uint32_t)(v >> 32); l ^= (uint32_t)v; return *this; }
};
/* a void* result that converts to any object pointer (C code compiled as C++: `T* p = alloc()`) */
struct fe10_anyptr {
    void* p;
    template <class T> operator T*() const { return (T*)p; }
};
/* field of a Wii-layout object at a byte offset, `F(p, T, off)` in hand-written code: pointer
   fields are 32-bit slots (ptr32), everything else is the type itself */
template <class T> struct fe10_field_s { using type = T; };
template <class T> struct fe10_field_s<T*> { using type = ptr32<T>; };
template <class T> using fe10_field_t = typename fe10_field_s<T>::type;
/* `*(T**)&obj->field` in decomp code: the field is a 32-bit slot (ptr32 / u32) or a host
   pointer; FE10_SLOT(T, field) reads and writes it as T* either way */
template <class T, class F> struct fe10_slot_ref {
    F& f;
    T* get() const {
        if constexpr (sizeof(F) == 4) return (T*)fe10_p32(*(const uint32_t*)(const void*)&f);
        else return *(T* const*)(const void*)&f;
    }
    operator T*() const { return get(); }
    T* operator->() const { return get(); }
    const fe10_slot_ref& operator=(T* p) const {
        if constexpr (sizeof(F) == 4) *(uint32_t*)(void*)&f = fe10_c32((const void*)p);
        else *(T**)(void*)&f = p;
        return *this;
    }
};
template <class T, class F> static inline fe10_slot_ref<T, F> fe10_slot(F& f) { return fe10_slot_ref<T, F>{f}; }
#define FE10_SLOT(T, lv) fe10_slot<T>(lv)
#define FE10_P32(T) ptr32<T>
#define FE10_BP32(T) bptr32<T>
#define FE10_BE32 be32
#define FE10_BE16 be16
#define FE10_BES16 bes16
#define FE10_BES32 bes32
#define FE10_BEF32 bef32
#define FE10_BE64 be64
#define FE10_P32ARG p32arg
#endif /* __cplusplus */

#else /* MWCC: plain types, unchanged code generation */
#define fe10_p32(v) ((void*)(v))
#define fe10_c32(p) ((u32)(p))
#define FE10_PTRINT(p) ((u32)(p))
#define FE10_P32(T) T*
#define FE10_SLOT(T, lv) *(T**)&lv
#define FE10_BP32(T) T*
#define FE10_BE32 u32
#define FE10_BE16 u16
#define FE10_BES16 s16
#define FE10_BES32 s32
#define FE10_BEF32 f32
#define FE10_BE64 u64
#define FE10_P32ARG u32
#endif

#endif /* FE10_ENDIAN_H */
