#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#if TARGET_PC   /* a 32-bit pointer slot read through a host pointer type (side lists lbl_804CB814) */
#define FE10_SL(T, ...) ((T*)fe10_p32(*(u32*)&(__VA_ARGS__)))
#else
#define FE10_SL(T, ...) __VA_ARGS__
#endif
#pragma use_lmw_stmw on
extern "C" {
void armyListInit(void* l, int n);
void armyListRemove(void* a, void* u);
void armyListAddBack(void* l, void* u);
}
#if TARGET_PC
typedef struct UFull2 { u8 pad[0xe8]; FE10_P32(struct UFull2) nextE8; u8 padec[8]; FE10_P32(UnitSub) f4; u8 padf8[0x10c-0xf8]; u32 flags; } UFull2;
#else
typedef struct UFull2 { u8 pad[0xe8]; struct UFull2* nextE8; u8 padec[8]; UnitSub* f4; u8 padf8[0x10c-0xf8]; u32 flags; } UFull2;
#endif
extern "C" void armyListMoveFlaggedLast(void) {
#if TARGET_PC   /* a team list {head, tail, n} as the rH code sees it: 32-bit slots */
    u32 l[6];
#else
    UFull2* l[6];
#endif
        UFull2* nx;
    UFull2* n3;
    UFull2* u;
    UFull2* u2;
    UFull2* n2;
    u32 f;
    UFull2* u3;

    armyListInit(l, 0);
#if TARGET_PC
    for (u = ((UFull2*)fe10_p32(*(u32*)(lbl_804CB814))); u; u = nx)
#else
    for (u = FE10_SL(UFull2, *(UFull2**)lbl_804CB814); u; u = nx)
#endif
    {
        nx = u->nextE8;
        if (!(u->flags & 0x10000dcULL)) {
            armyListRemove(u->f4, u);
            armyListAddBack(l, u);
        }
    }
#if TARGET_PC
    for (u2 = ((UFull2*)fe10_p32(*(u32*)(lbl_804CB814))); u2; u2 = n2)
#else
    for (u2 = FE10_SL(UFull2, *(UFull2**)lbl_804CB814); u2; u2 = n2)
#endif
    {
        n2 = u2->nextE8;
        if (!(u2->flags & 0x10000dcULL)) break;
        armyListRemove(u2->f4, u2);
        armyListAddBack(l, u2);
        u2->flags |= 0x10000dcULL;
    }
#if TARGET_PC
    for (u3 = (UFull2*)fe10_p32(l[0]); u3; u3 = n3) {
#else
    for (u3 = l[0]; u3; u3 = n3) {
#endif
        f = u3->flags & 0x10000dcULL;
        n3 = u3->nextE8;
        armyListRemove(u3->f4, u3);
        armyListAddBack(lbl_804CB814, u3);
        if (f) {
            u3->flags |= 0x10000dcULL;
        }
    }
}
