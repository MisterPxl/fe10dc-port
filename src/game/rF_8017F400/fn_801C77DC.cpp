#include "game/names.h"
/* itemUseSkillRecordApply: use the current unit's equipped item (the command-state unit), flag 0x2000 in the battle state. */
#include "game/rF_8017F400/types.h"
extern "C" {
#if TARGET_PC
typedef struct UB { u8 pad[0xb4]; FE10_P32(void) xb4; } UB;
#else
typedef struct UB { u8 pad[0xb4]; void* xb4; } UB;
#endif
#if TARGET_PC
typedef struct Un { u8 pad[0xf0]; FE10_P32(UB) xf0; } Un;
#else
typedef struct Un { u8 pad[0xf0]; UB* xf0; } Un;
#endif
#if TARGET_PC
typedef struct CS { FE10_P32(Un) u; u8 pad[0xe - 4]; s8 xe; } CS;
#else
typedef struct CS { Un* u; u8 pad[0xe - 4]; s8 xe; } CS;
#endif
typedef struct SG { u8 pad[0x15ec]; u32 x15ec; } SG;
extern CS lbl_803CA870;
extern SG lbl_803C8E80;
extern void unitConsumeItemUse(void*, int);
extern u8* skillRecordByName(void*);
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
extern void skillTableStoreIfRoom(void* u, Ref r, void* proc);
int itemUseSkillRecordApply(void* proc) {
    Un* u = lbl_803CA870.u;
    unitConsumeItemUse(u, lbl_803CA870.xe);
    lbl_803C8E80.x15ec |= 0x2000;
    {
        u8* it = skillRecordByName(u->xf0->xb4);
        Ref r;
        r.p = it;
        r.flag = it[0x20] == 0;
        skillTableStoreIfRoom(u, r, proc);
    }
    return 1;
}
}
