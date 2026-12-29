#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#ifndef FE10_SLOT   /* MWCC: the plain slot read (fe10/endian.h has the host one) */
#define FE10_SLOT(T, lv) *(T**)&lv
#endif
#pragma auto_inline off
extern "C" {
#if TARGET_PC
FE10_PROTO void* spriteCreateActive(void*, p32arg);
FE10_PROTO void* procCreate(void*, p32arg);
#else
void* spriteCreateActive(void*, int);
void* procCreate(void*, int);
#endif
struct A44 { u8 p[0x44]; f32 a44; };
#if TARGET_PC
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; FE10_P32(A44) a40; };
#else
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; A44* a40; };
#endif
extern void* lbl_8038F7BC[];
void procFlipForgeCardSpawn(u8* t, s8 k, int n, void* par, int mode) {
    S44* o;
    if (mode != 0) {
        o = (S44*)spriteCreateActive(lbl_8038F7BC, (int)par);
    } else {
        o = (S44*)procCreate(lbl_8038F7BC, (int)par);
    }
    o->a30 = k;
    n = n > 0 ? n : *(s16*)(t + 0x28);
    o->a34 = n;
    f32 v; v=*(f32*)(t + 0x44); o->a38=v; v=*(f32*)(t + 0x44); o->a3c=180.0f+v;
    FE10_SLOT(u8, o->a40) = t;
    o->a28 = n;
}
}
