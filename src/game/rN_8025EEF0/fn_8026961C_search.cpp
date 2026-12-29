#include "game/names.h"
/* 6 words: third slot loop wants i r31, s r30; declaration orders that fix it break the first two loops. */
#include "game/rN_8025EEF0/calls.h"
#if TARGET_PC
struct Slot { FE10_P32(void) u; s16 a, b; };
#else
struct Slot { void* u; s16 a, b; };
#endif
extern "C" {
extern Slot lbl_80430740[3][20];
void faceTplRelease(void* p);
void textEffectDtor(void* p, int a);
void unitMoveToStateList(void* u, int a);
void procDivForceDtor(u8* p) {
    int i;
    Slot* s;
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p + 0x34))) != 0)
#else
    if (*(void**)(p + 0x34) != 0)
#endif
    {
        tplRelease(p + 0x34);
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p + 0x38))) != 0)
#else
    if (*(void**)(p + 0x38) != 0)
#endif
    {
        faceTplRelease(p + 0x38);
    }
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p + 0x3C))) != 0)
#else
    if (*(void**)(p + 0x3C) != 0)
#endif
    {
#if TARGET_PC
        textEffectDtor(((void*)fe10_p32(*(u32*)(p + 0x3C))), 1);
#else
        textEffectDtor(*(void**)(p + 0x3C), 1);
#endif
    }
    {
        Slot* s0 = lbl_80430740[0];
        int i0;
        for (i0 = 0; i0 < 0x14 && s0->u != 0; s0++, i0++) {
            unitMoveToStateList(s0->u, 8);
        }
    }
    {
        s = lbl_80430740[1];
        for (i = 0; i < 0x14 && s->u != 0; s++, i++) {
            unitMoveToStateList(s->u, 9);
        }
    }
    {
        Slot* s2;
        int i2;
        s2 = lbl_80430740[2];
        for (i2 = 0; i2 < 0x14 && s2->u != 0; s2++, i2++) {
            unitMoveToStateList(s2->u, 10);
        }
    }
}

}
