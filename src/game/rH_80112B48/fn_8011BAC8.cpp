#include "game/names.h"
/* Skill list save and load, 8011BAC8, 8011BC50. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off

extern "C" {
#if TARGET_PC
struct Sl {
    FE10_P32(u8) item;
    u8 uses;
    u8 flags;
    void clear();
};
#else
struct Sl {
    u8* item;
    u8 uses;
    u8 flags;
    void clear();
};
#endif
typedef void (Sl::*SlMF)();
struct SlFn {
    SlMF f;
    SlFn() {}
    SlFn(SlMF x) : f(x) {}
};
extern SlMF lbl_80385CD4;
extern void streamWriteU8(void*, u8);
extern void streamWriteU16(void*, u16);
extern u8 streamReadU8(void*);
extern void skillSlotReadStream(Sl*, void*);
extern void skillTableCompact(Sl*);

static inline SlFn SlEach(Sl* a, Sl* e, SlFn f) {
    while (a != e) {
        (a->*f.f)();
        a++;
    }
    return f;
}

static inline u8 SlCount(Sl* p) {
    Sl* q = p;
    u8 n = 0;
    int i;
    for (i = 0; i < 18; i++) {
        if (q && q->item) {
            n++;
        }
        q++;
    }
    return n;
}

static inline void SlSave(Sl* p, void* s) {
    if (p->item == 0) {
        streamWriteU16(s, (int)0xffff);
        streamWriteU16(s, 0);
    } else {
        streamWriteU16(s, p->item[0x1c]);
        streamWriteU8(s, p->uses);
        streamWriteU8(s, p->flags);
    }
}

void skillTableWriteStream(Sl* list, void* s) {
    int i;
    streamWriteU8(s, SlCount(list));
    for (i = 0; i < 18; i++) {
        if (list && list->item) {
            SlSave(list, s);
        }
        list++;
    }
}

void skillTableReadStream(Sl* list, void* s) {
    {
        SlFn g(lbl_80385CD4);
        SlEach(list, list + 18, g);
    }
    {
        int i;
        u32 n = streamReadU8(s);
        for (i = 0; (u8)i < n; i++) {
            skillSlotReadStream(&list[(u8)i], s);
        }
    }
    skillTableCompact(list);
}
}
