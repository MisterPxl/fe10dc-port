#include "game/names.h"
/*
 * getSkillShowingGiveSkill (round 22, exact): hands the item at proc+0x58 to skillTableStoreIfRoom for the unit at
 * proc+0x54. Ref is the 8-byte item reference (pointer, kind, flag) that skillTableStoreIfRoom takes;
 * its definition in rT_80026898/fn_8004A70C.cpp declares it as `ItemRef*`, which is the same
 * call (a by-value struct is passed as a pointer to a caller-made copy).
 * The dead `b; stb r0,0x15(r1)` after the constructor stores is the constructor's
 * `if (p) flag = 1;` after `p = 0` (same Ref as rF_8017F400/fn_801C77DC.cpp).
 */
#include "game/rD_8008E3B4/types.h"
extern "C" {
#if TARGET_PC
/* host: ItemRef of skillTableStoreIfRoom (rT fn_8004A70C.cpp): the item is a 32-bit slot, 8 bytes in all.
   A host `void* p` made Ref 16 bytes, passed in two registers, so the callee got kind/flag as
   its `proc` argument and the pointer's high half as kind/flag. */
struct Ref {
    FE10_P32(void) p;
    u8 kind;
    u8 flag;
    Ref() { p = 0; kind = 2; flag = 0; if (p) flag = 1; }
};
#else
struct Ref {
    void* p;
    u8 kind;
    u8 flag;
    Ref() { p = 0; kind = 2; flag = 0; if (p) flag = 1; }
};
#endif
#if TARGET_PC
typedef struct UnitProc {
    u8 pad0[0x54];
    FE10_P32(void) unit;  FE10_P32(u8) data;    /* 0x58 */
} UnitProc;
#else
typedef struct UnitProc {
    u8 pad0[0x54];
    void* unit;  /* 0x54 */
    u8* data;    /* 0x58 */
} UnitProc;
#endif
void skillTableStoreIfRoom(void* u, Ref r, void* proc);
void getSkillShowingGiveSkill(UnitProc* proc)
{
    Ref r;
    r.p = proc->data;
    r.flag = proc->data[0x20] == 0;
    skillTableStoreIfRoom(proc->unit, r, proc);
}
}
