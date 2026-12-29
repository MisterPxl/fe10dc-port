#include "game/names.h"
/* wip near misses for fn_801EFF40.cpp (whole file kept so declarations stay together):
   procBaseItemListPageFlipSlideOldOut: 32 of 142 words differ
*/
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {

f32 easeValue(int, f32, f32, f32, f32);
void nodeUnblock(void*);
void* uiWindowTaskDestroy(void*, int);

typedef struct Tgt {
    u8 pad0[0x12];
    s16 x12, x14, x16, x18;
    u8 pad1a[0x50 - 0x1a];
    u8 x50;
    u8 pad51[0x70 - 0x51];
    s16 x70, x72;
    u8 pad74[0x7c - 0x74];
    s16 x7c, x7e;
    u8 pad80[0x84 - 0x80];
    s16 x84, x86;
} Tgt;

typedef struct Tw {
    u8 pad[0x34];
    RList list;
    s16 x40, x42;
    int x44;
    int x48;
} Tw;

static inline Tgt* twBack(Tw* o) {
    return o->list.size != 0 ? (Tgt*)o->list.prev->val : NULL;
}

static inline s16 tgtW(Tgt* t) { return t->x16 - t->x12; }
static inline s16 tgtH(Tgt* t) { return t->x18 - t->x14; }

void procBaseItemListPageFlipSlideOldOut(Tw* o) {
    s16 dur;
    int dy;
    Tgt* b;
    int dx;
    b = o->list.size != 0 ? (Tgt*)o->list.prev->val : NULL;
    dx = 0;
    dur = o->x42;
    dy = 0;
    switch (o->x48) {
    case 1:
        dx = tgtW(twBack(o));
        break;
    case 2:
        dx = -tgtW(twBack(o));
        break;
    case 8:
        dy = tgtH(twBack(o));
        break;
    case 4:
        dy = -tgtH(twBack(o));
        break;
    }
    if (o->x40 >= dur) {
        nodeUnblock(o);
    } else {
        int z = 0;
        int x = (int)easeValue(2, z, (s16)dx, ++o->x40, dur);
        int y = (int)easeValue(2, z, (s16)dy, o->x40, dur);
        b->x84 = x;
        b->x86 = y;
    }
}

void procBaseTabListPageFlipDtor(Tw* o) {
    Tgt* t = twBack(o);
    t->x50 = 0;
    t->x70 = 0;
    t->x72 = 0;
    if (o != NULL) {
        uiWindowTaskDestroy(o, 0);
    }
}

void procBaseTabListPageFlipReset(Tw* o) { o->x40 = 0; }

void procBasePageListPageFlipDtor(Tw* o) {
    Tgt* t = twBack(o);
    t->x50 = 0;
    t->x7c = 0;
    t->x7e = 0;
    if (o != NULL) {
        uiWindowTaskDestroy(o, 0);
    }
}

void procBasePageListPageFlipReset(Tw* o) { o->x40 = 0; }

}
