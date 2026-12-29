#include "game/names.h"
/*
 * chapterAffinityIndex (round 22, exact). Returns the u8 result of affinityIndexFromName on the string at +0x90.
 * The parameter is `const`: that is what lets the `lwz r3,0x90(r3)` schedule before
 * `stw r0,0x14(r1)` (the old wip in wip/fn_80092E10.cpp had a plain pointer, 2 words off).
 */
#include "game/rD_8008E3B4/types.h"

extern "C" {

int affinityIndexFromName(char* s);

#if TARGET_PC
typedef struct Obj90 {
    u8 pad[0x90];
    FE10_BP32(char) p90; /* 0x90: chapter record (FE10Data), big-endian */
} Obj90;
#else
typedef struct Obj90 {
    u8 pad[0x90];
    char* p90; /* 0x90 */
} Obj90;
#endif

u8 chapterAffinityIndex(const Obj90* p)
{
    return affinityIndexFromName(p->p90);
}

}
