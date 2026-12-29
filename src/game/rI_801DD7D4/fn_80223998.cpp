#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
#if TARGET_PC
struct LN { FE10_P32(LN) prev; FE10_P32(LN) next; FE10_P32(void) val; };
#else
struct LN { LN* prev; LN* next; void* val; };
#endif
#if TARGET_PC
struct LO { u8 p[0x56]; s16 sel; u8 p58[0x1c]; u32 size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct LO { u8 p[0x56]; s16 sel; u8 p58[0x1c]; u32 size; LN* prev; LN* next; };
#endif
static inline LN* adv(LN* p, s16 n) {
    if (n >= 0) {
        for (s16 k = n; k > 0; k--) p = p->next;
    } else {
        for (s16 k = n; k < 0; k++) p = p->prev;
    }
    return p;
}

void* eduSkillListSelectedEntry(LO* o) {
    if (o->size == 0) return NULL;
    if (o->sel < 0 || o->size <= o->sel) return NULL;
    return adv(o->next, (int)o->sel)->val;
}
}
