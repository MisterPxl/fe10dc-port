#include "game/names.h"
/* Unit slot menu: start of the menu proc, fills the three groups */
#include "game/rN_8025EEF0/calls.h"

extern "C" {

#if TARGET_PC
struct Slot { FE10_P32(void) unit; s16 a; s16 b; };
#else
struct Slot { void* unit; s16 a; s16 b; };
#endif
extern Slot lbl_80430740[3][20];
extern u8* lbl_804CB814;
extern void* lbl_80391A10[][2];
extern u8 lbl_80391A48[];
extern u8 lbl_80391D78[];
extern char lbl_804CA380[8];
void tplLoadAndBind(void* p, void* q);
void faceTplLoadForAspect(void* p);
void wordFill(void* p, int v, int n);
void* textEffectCtor(void* p);
void captionPanelSetLabel(void* p, void* q);

#if TARGET_PC
struct Bar {
    u8 pad[0x31];
    u8 m31;
    int m34; int m38; FE10_P32(void) m3C;
    f32 m40, m44, m48, m4C, m50;
};
#else
struct Bar {
    u8 pad[0x31];
    u8 m31;
    int m34; int m38; void* m3C;
    f32 m40, m44, m48, m4C, m50;
};
#endif
#if TARGET_PC
struct Own { u8 pad[0x34]; FE10_P32(void) m34; FE10_P32(void) m38; FE10_P32(u8) m3C; FE10_P32(Bar) m40; FE10_P32(Bar) m44; u8 pad48[4]; s16 grp; s16 idx; };
#else
struct Own { u8 pad[0x34]; void* m34; void* m38; u8* m3C; Bar* m40; Bar* m44; u8 pad48[4]; s16 grp; s16 idx; };
#endif

#if TARGET_PC
struct UL { FE10_P32(u8) head; };
#else
struct UL { u8* head; };
#endif

static inline void fill(int g, int off) {
/*P*/
    u8* nx;
    int n;
    u8* nx2;
    u8* u2;
    Slot* row;
    u8* u;
/*E*/
    row = lbl_80430740[g];
    n = 0;
#if TARGET_PC
    u = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + off)));
#else
    u = *(u8**)(lbl_804CB814 + off);
#endif
    while (u != 0) {
#if TARGET_PC
        nx = ((u8*)fe10_p32(*(u32*)(u + 0xE8)));
#else
        nx = *(u8**)(u + 0xE8);
#endif
        if (*(u32*)(u + 0x10C) & 0x10000) {
#if TARGET_PC   /* 32-bit slots (Wii layout) */
            row[n++].unit = u;
#else
            ((u8**)row)[n++ * 2] = u;
#endif
        }
        u = nx;
    }
#if TARGET_PC
    u2 = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + off)));
#else
    u2 = *(u8**)(lbl_804CB814 + off);
#endif
    while (u2 != 0) {
#if TARGET_PC
        nx2 = ((u8*)fe10_p32(*(u32*)(u2 + 0xE8)));
#else
        nx2 = *(u8**)(u2 + 0xE8);
#endif
        if (!(*(u32*)(u2 + 0x10C) & 0x10000)) {
#if TARGET_PC   /* 32-bit slots (Wii layout) */
            row[n].unit = u2;
#else
            ((u8**)row)[n * 2] = u2;
#endif
            n++;
        }
        u2 = nx2;
    }
}

static inline Bar* newBar(Own* o) {
    Bar* b = (Bar*)procCreate(lbl_80391A48, o);
    if (b != 0) {
        b->m31 = 0;
        b->m34 = 0;
        b->m38 = 0;
        b->m3C = 0;
        b->m40 = 0.0f;
        b->m44 = 0.0f;
        b->m48 = 0.0f;
        b->m4C = 1.0f;
        b->m50 = 799.0f;
    }
    return b;
}

void procDivForceBuildScreen(Own* o) {
    int lang = (s8)saveSystemBlockAddress()[0x1BC8];
    tplLoadAndBind(&o->m34, lbl_80391A10[lang][widescreenFlagGet()]);
    faceTplLoadForAspect(&o->m38);
    wordFill(lbl_80430740, 0, 0x1E0);
    fill(0, 0x60);
    fill(1, 0x6C);
    fill(2, 0x78);
    {
        void* unit = lbl_80430740[o->grp][o->idx].unit;
        Bar* b = newBar(o);
        b->m3C = unit;
        b->m40 = 16.0f;
        b->m44 = 324.0f;
        o->m40 = b;
    }
    {
        Bar* b = newBar(o);
        b->m3C = 0;
        b->m40 = 306.0f;
        b->m44 = 324.0f;
        o->m44 = b;
        b->m31 = 1;
        o->m44->m4C = 0.0f;
    }
    {
        void* p = heapAllocActive(0x30, lbl_804CA380, 0);
        if (p != 0) {
            p = textEffectCtor(p);
        }
        o->m3C = (u8*)p;
        captionPanelSetLabel(p, lbl_80391D78);
        *(f32*)(o->m3C + 0x10) = 799.0f;
    }
}

}
