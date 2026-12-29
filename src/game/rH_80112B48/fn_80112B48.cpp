#include "game/names.h"
/* Item name getter with the recursion written out by hand, 80112B48. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(void*);
#else
extern int residentSymbolFind(void*);
#endif
extern char* messageTextResolve(void*);
extern int colourRecordHasOverride(void* s);
extern char* itemDisplayName(void*);
#if TARGET_PC
struct NmS { FE10_P32(char*) p; u8 b4; u8 r:5; u8 own:1; u8 pad:2; char buf[1]; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct NmS { char** p; u8 b4; u8 pad:2; u8 own:1; u8 r:5; char buf[1]; };
#endif
char* itemSlotForgedNameOrItemName(NmS* s);
#if TARGET_PC
/* host: s->p is an item record; its +0 and +4 are 32-bit name slots (lwz 0/4), not host pointers */
#define NMW(p, i) ((char*)fe10_p32(((const u32*)(const void*)(p))[i]))
#define LV(x) if (s->own) return s->buf; \
    p = s->p; if (p == 0) return 0; \
    if (!s->own) { \
        if (residentSymbolFind(NMW(p, 1))) return messageTextResolve(NMW(p, 1)); \
        return NMW(p, 0); \
    } \
    x
#else
#define LV(x) if (s->own) return s->buf; \
    p = s->p; if (p == 0) return 0; \
    if (!s->own) { \
        if (residentSymbolFind(p[1])) return messageTextResolve(p[1]); \
        return p[0]; \
    } \
    x
#endif
static inline char* L4(NmS* s) {
    char** p;
    if (s->own) return s->buf;
    p = s->p; if (p == 0) return 0;
    if (colourRecordHasOverride(s) == 0) return itemDisplayName(s->p);
    return itemSlotForgedNameOrItemName(s);
}
static inline char* L3(NmS* s) { char** p; LV(return L4(s);) }
static inline char* L2(NmS* s) { char** p; LV(return L3(s);) }
#pragma push
#pragma inline_max_size(600)
char* itemSlotForgedNameOrItemName(NmS* s) {
    char** p;
    LV(return L2(s);)
}
#pragma pop
}
