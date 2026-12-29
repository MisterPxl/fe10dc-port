#ifndef FE10_EXTRAS_TABLES_H
#define FE10_EXTRAS_TABLES_H
/* Tables of the Extras screens (conversationroom.bin, soundroom.bin, CONV_INFO_DATA). The screens
   read them with native ints and ptr32 slots, but the files stay big-endian after loading (their
   relocated pointers too, residentDataLink). The setup functions convert them once, here. */
#include <stddef.h>
#include "fe10/endian.h"
extern "C" void* fe10_alloc(size_t size, size_t align);

static inline void fe10_native32(void* p) { *(uint32_t*)p = fe10_ld32(p); }
static inline void fe10_native16(void* p) { *(uint16_t*)p = fe10_ld16(p); }

/* In place, for a file that only one screen reads: u32 count, then records. A count that is already
   small as a native number was converted on an earlier visit (the file was still loaded). */
static inline bool fe10_table_is_native(const void* count) { return *(const uint32_t*)count < 0x10000; }

/* For data that other code reads big-endian: a native copy of COUNT records of WORDS u32 each. BUF
   keeps the copy (one per screen) and grows when needed. */
struct Fe10TableCopy { uint32_t* p; uint32_t words; };
static inline void* fe10_table_copy(Fe10TableCopy& buf, const void* records, uint32_t count, uint32_t words) {
    const uint32_t n = count * words;
    if (buf.words < n) {
        buf.p = (uint32_t*)fe10_alloc(n * 4, 4);
        buf.words = n;
    }
    for (uint32_t i = 0; i < n; i++) buf.p[i] = fe10_ld32((const uint8_t*)records + i * 4);
    return buf.p;
}
#endif
