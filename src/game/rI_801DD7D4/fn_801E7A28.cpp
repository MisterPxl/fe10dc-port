#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#if TARGET_PC
struct LN { FE10_P32(LN) prev; FE10_P32(LN) next; FE10_P32(void) val; };
#else
struct LN { LN* prev; LN* next; void* val; };
#endif
#if TARGET_PC
struct O { u8 p[0x52]; s16 cur; u8 p54[0x1c]; u32 size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct O { u8 p[0x52]; s16 cur; u8 p54[0x1c]; u32 size; LN* prev; LN* next; };
#endif
static inline LN* adv(LN* p, int n) {
    if (n >= 0) {
        for (s16 k = n; k > 0; k--) p = p->next;
    } else {
        for (s16 k = n; k < 0; k++) p = p->prev;
    }
    return p;
}
extern "C" void* unitListWindowEntryAtCursor(O* o) {
    if (o->size == 0) return 0;
    if (o->cur < 0 || !(o->size > o->cur)) return 0;
    return adv(o->next, o->cur)->val;
}
