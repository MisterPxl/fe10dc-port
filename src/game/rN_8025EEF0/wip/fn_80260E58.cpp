#include "game/names.h"
/* NEAR MISS: 22 lines, registers only: the last two page moves want q r30 and the zero in r31. */
/* Dictionary: input on the chapter list */
#pragma inline_max_size(4000)
#include "game/rN_8025EEF0/calls.h"

#if TARGET_PC
struct DS {
    u8 pad[4];
    int mode;
    u8 pad8[8];
    FE10_P32(u32) list;   /* 32-bit slots -> dictionary.bin entries (big-endian) */
    int count;
    s16 page;
    s16 x, y, sx, sy, ex, ey, t;
    s16 sel;
    u8 pad2A[0x46];
    u8 m70;
    u8 pad71[3];
    FE10_P32(void) m74;
    u8 pad78[4];
    FE10_P32(u8) m7C;
};
#else
struct DS {
    u8 pad[4];
    int mode;
    u8 pad8[8];
    void*** list;
    int count;
    s16 page;
    s16 x, y, sx, sy, ex, ey, t;
    s16 sel;
    u8 pad2A[0x46];
    u8 m70;
    u8 pad71[3];
    void* m74;
    u8 pad78[4];
    u8* m7C;
};
#endif

extern "C" {

extern DS* lbl_804CC004;
extern void* lbl_804CC000;
extern char lbl_80372C90[];
void faceRelease(void* p);
void* residentSymbolFind(void* s);
#if TARGET_PC
FE10_PROTO void * faceIdDummy(void* p);
#else
int faceIdDummy(void* p);
#endif
void* faceCreateInFreeSlot(void* a, int b, int c, int d, void* e);
void* menuObjectSpawn(const char* s, void* p);
void soundSfxStart(const char* s, f32 v);
void glossaryEntriesFilterLoad(void);
int fadeOverlayIsRunning(void);

#if TARGET_PC   /* list entries point into dictionary.bin (big-endian words) */
static inline u8* dsEnt(int i) { return (u8*)fe10_p32(((u32*)lbl_804CC004->list)[i]); }
static inline char* dsName(int i) { return (char*)fe10_p32(fe10_ld32(dsEnt(i))); }
static inline u32 dsWord(int i, int k) { return fe10_ld32(dsEnt(i) + 4 * k); }
static inline void sync(void) {
    char buf[0x40];
    u8* q = (u8*)lbl_804CC004 + lbl_804CC004->page * 0x24;
    if (lbl_804CC004->m74 != 0) {
        faceRelease(lbl_804CC004->m74);
        lbl_804CC004->m74 = 0;
    }
    if (lbl_804CC004->page == 0 && lbl_804CC004->mode == 1) {
        u8* u = (u8*)residentSymbolFind(dsName(*(s16*)(q + 0x28)));
        if (u != 0) {
#if TARGET_PC
            faceIdDummy(((void*)fe10_p32(*(u32*)(u + 0x10))));
#else
            faceIdDummy(*(void**)(u + 0x10));
#endif
#if TARGET_PC
            lbl_804CC004->m74 = faceCreateInFreeSlot(((void*)fe10_p32(*(u32*)(u + 0x10))), 0, 0, 0x640E, lbl_804CC000);
#else
            lbl_804CC004->m74 = faceCreateInFreeSlot(*(void**)(u + 0x10), 0, 0, 0x640E, lbl_804CC000);
#endif
        }
    }
    q = (u8*)lbl_804CC004 + lbl_804CC004->page * 0x24;
    {
        u8* v = lbl_804CC004->m7C;
        if (v != 0) {
            nodeDestroy(v);
            lbl_804CC004->m7C = 0;
        }
    }
    if (lbl_804CC004->page == 1 && lbl_804CC004->mode == 1 && dsWord(*(s16*)(q + 0x28), 3) != 0) {
        fn_80290DDC(buf, lbl_80372C90 + 0x11C, (const char*)fe10_p32(dsWord(*(s16*)(q + 0x28), 3)));
        lbl_804CC004->m7C = (u8*)menuObjectSpawn(buf, lbl_804CC000);
        {
            u8* m = lbl_804CC004->m7C;
            *(f32*)(m + 0x40) = 230.0f;
            *(f32*)(m + 0x44) = 256.0f;
        }
        lbl_804CC004->m7C[100] = 0;
    }
    lbl_804CC004->m70 = 0xC;
}
#else
static inline void sync(void) {
    char buf[0x40];
    u8* q = (u8*)lbl_804CC004 + lbl_804CC004->page * 0x24;
    if (lbl_804CC004->m74 != 0) {
        faceRelease(lbl_804CC004->m74);
        lbl_804CC004->m74 = 0;
    }
    if (lbl_804CC004->page == 0 && lbl_804CC004->mode == 1) {
        u8* u = (u8*)residentSymbolFind(*lbl_804CC004->list[*(s16*)(q + 0x28)]);
        if (u != 0) {
#if TARGET_PC
            faceIdDummy(((void*)fe10_p32(*(u32*)(u + 0x10))));
#else
            faceIdDummy(*(void**)(u + 0x10));
#endif
#if TARGET_PC
            lbl_804CC004->m74 = faceCreateInFreeSlot(((void*)fe10_p32(*(u32*)(u + 0x10))), 0, 0, 0x640E, lbl_804CC000);
#else
            lbl_804CC004->m74 = faceCreateInFreeSlot(*(void**)(u + 0x10), 0, 0, 0x640E, lbl_804CC000);
#endif
        }
    }
    q = (u8*)lbl_804CC004 + lbl_804CC004->page * 0x24;
    {
        u8* v = lbl_804CC004->m7C;
        if (v != 0) {
            nodeDestroy(v);
            lbl_804CC004->m7C = 0;
        }
    }
    if (lbl_804CC004->page == 1 && lbl_804CC004->mode == 1 && lbl_804CC004->list[*(s16*)(q + 0x28)][3] != 0) {
        fn_80290DDC(buf, lbl_80372C90 + 0x11C, lbl_804CC004->list[*(s16*)(q + 0x28)][3]);
        lbl_804CC004->m7C = (u8*)menuObjectSpawn(buf, lbl_804CC000);
        {
            u8* m = lbl_804CC004->m7C;
            *(f32*)(m + 0x40) = 230.0f;
            *(f32*)(m + 0x44) = 256.0f;
        }
        lbl_804CC004->m7C[100] = 0;
    }
    lbl_804CC004->m70 = 0xC;
}
#endif
static inline void moveTo(DS* d, int ey, int page) {
    d->sx = d->x;
    d->sy = d->y;
    d->ex = 0x46;
    d->ey = ey;
    d->t = 4;
    d->page = page;
    glossaryEntriesFilterLoad();
    sync();
}

static inline void moves(u32 pr, u32 held, DS* d) {
    s16 old;
    old = lbl_804CC004->page;
    if (old == 0) {
        if (pr & 0x800008) moveTo(d, 0x5A, 1);
    } else if (held & 0x800008) {
        moveTo(d, (old - 1) * 0x18 + 0x42, old - 1);
    }
    if (d->page == 1) {
        if (pr & 0x400004) moveTo(lbl_804CC004, 0x42, 0);
    } else if (held & 0x400004) {
        int k = d->page + 1;
        moveTo(lbl_804CC004, k * 0x18 + 0x42, k);
    }
    if (old != d->page) soundSfxStart(lbl_80372C90 + 0x143, 0.0f);
}

void glossaryTabInput(void) {
/*P*/
    u32 pr;
    u32 held;
    DS* d;
/*E*/
    pr = lbl_804CB5B8->v48();
    held = lbl_804CB5B8->v3C();
    d = lbl_804CC004;
    if ((pr & 0x400) && lbl_804CC004->count > 0) {
        lbl_804CC004->mode = 1;
        sync();
        soundSfxStart(lbl_80372C90 + 0x123, 0.0f);
        return;
    }
    if (pr & 0x800) {
        if (fadeOverlayIsRunning() == 0) {
            procScriptGotoState(lbl_804CC000, 3);
            soundSfxStart(lbl_80372C90 + 0x133, 0.0f);
        }
        return;
    }
    moves(pr, held, d);
}

}
