#include "game/names.h"
/* Round 21 draft of battleUnitsStaticInit (static constructor of the battle context
   lbl_803C8E80, three combatants), level `other`: 251 instructions against
   252. Change over wip/fn_8002DDD4.cpp: the context is declared as a typed
   global and the first combatant is constructed through `&lbl_803C8E80.c[0]`
   passed by value, which gives the original's `lis r3; addi r31,r3; sth
   lo(r3)` head (the old draft had sthu). Left: in the first block the
   original keeps the end of the skill-slot array in r0 and forms
   `addi r3,r31,0x1bc` again for __construct_array; here r3 is shared (one
   instruction short, `li r7,7` one slot off). Blocks 2 and 3 match. */
/* Static constructor of the battle context lbl_803C8E80 (three combatants). */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned long u32;
typedef signed long s32;
typedef unsigned long long u64;
typedef float f32;

extern "C" {
extern void itemSlotClearReturnSelf(void*);
extern void itemSlotDtor(void*, int);
extern void fn_8028BFD8(void*, void*, void*, u32, u32);
extern void unitEffectHandleClear(void*);
extern void battleFieldsReset(void*);
extern void battleUnitsDtor(void*, int);
extern void __register_global_object(void*, void*, void*);
extern u8 lbl_80379438[];
extern u8 lbl_803C8E70[];

#if TARGET_PC
struct SSlot {
    FE10_P32(u8) item;
    u8 uses;
    u8 flags;
    u8 pad[2];
    void init() {
        item = 0;
        uses = 2;
        flags = 0;
        if (item) {
            flags |= item[0x20] == 0 ? 1 : 0;
        }
    }
};
#else
struct SSlot {
    u8* item;
    u8 uses;
    u8 flags;
    u8 pad[2];
    void init() {
        item = 0;
        uses = 2;
        flags = 0;
        if (item) {
            flags |= item[0x20] == 0 ? 1 : 0;
        }
    }
};
#endif

struct CUnit {
    u16 h0;
    u8 pad2[0x108 - 2];
    u64 flags;
    u8 pad110[0x119 - 0x110];
    s8 stat[8];
    s8 pad121[8];
    u8 pad129[3];
    SSlot skills[18];
    u8 inv[7][0x28];
    u8 pad2d4[0x4a0 - 0x2d4];
};

static inline void unitCtor(CUnit* const& u) {
    u32 z = 0;
    *(u16*)u = z;
    u->flags = z;
    u->stat[7] = z;
    u->stat[6] = z;
    u->stat[5] = z;
    u->stat[4] = z;
    u->stat[3] = z;
    u->stat[2] = z;
    u->stat[1] = z;
    u->stat[0] = z;
    u->pad121[7] = z;
    u->pad121[6] = z;
    u->pad121[5] = z;
    u->pad121[4] = z;
    u->pad121[3] = z;
    u->pad121[2] = z;
    u->pad121[1] = z;
    u->pad121[0] = z;
    {
        SSlot* s = u->skills;
        do {
            s->init();
            s++;
        } while (s < (SSlot*)u->inv);
    }
    fn_8028BFD8(u->inv, (void*)itemSlotClearReturnSelf, (void*)itemSlotDtor, 0x28, 7);
    *(u16*)((u8*)u + 0x382) = 0;
#if TARGET_PC
    *(u32*)((u8*)u + 0x2ec) = fe10_c32((const void*)(lbl_80379438));
#else
    *(u8**)((u8*)u + 0x2ec) = lbl_80379438;
#endif
#if TARGET_PC
    *(u32*)((u8*)u + 0x348) = fe10_c32((const void*)(lbl_80379438));
#else
    *(u8**)((u8*)u + 0x348) = lbl_80379438;
#endif
#if TARGET_PC
    *(u32*)((u8*)u + 0x358) = fe10_c32((const void*)(lbl_80379438));
#else
    *(u8**)((u8*)u + 0x358) = lbl_80379438;
#endif
#if TARGET_PC
    *(u32*)((u8*)u + 0x368) = fe10_c32((const void*)(lbl_80379438));
#else
    *(u8**)((u8*)u + 0x368) = lbl_80379438;
#endif
    *(u16*)((u8*)u + 0x384) = 0;
    *(u16*)((u8*)u + 0x386) = 0;
    *(u16*)((u8*)u + 0x388) = 0;
    *(u16*)((u8*)u + 0x38a) = 0;
    *(u16*)((u8*)u + 0x38c) = 0;
    *((u8*)u + 0x38e) = 0;
    *((u8*)u + 0x38f) = 0;
    unitEffectHandleClear((u8*)u + 0x3c4);
}

static inline void combCtor(CUnit* const& c) {
    unitCtor(c);
    itemSlotClearReturnSelf((u8*)c + 0x3f4);
    itemSlotClearReturnSelf((u8*)c + 0x41c);
    *(u16*)((u8*)c + 0x45e) = 0;
    *((u8*)c + 0x49a) = 0;
    *((u8*)c + 0x499) = 0;
    *((u8*)c + 0x498) = 0;
    *((u8*)c + 0x497) = 0;
    *((u8*)c + 0x496) = 0;
    *((u8*)c + 0x495) = 0;
    *((u8*)c + 0x494) = 0;
    *((u8*)c + 0x493) = 0;
    battleFieldsReset(c);
}

static inline void combCtorV(CUnit* c) {
    unitCtor(c);
    itemSlotClearReturnSelf((u8*)c + 0x3f4);
    itemSlotClearReturnSelf((u8*)c + 0x41c);
    *(u16*)((u8*)c + 0x45e) = 0;
    *((u8*)c + 0x49a) = 0;
    *((u8*)c + 0x499) = 0;
    *((u8*)c + 0x498) = 0;
    *((u8*)c + 0x497) = 0;
    *((u8*)c + 0x496) = 0;
    *((u8*)c + 0x495) = 0;
    *((u8*)c + 0x494) = 0;
    *((u8*)c + 0x493) = 0;
    battleFieldsReset(c);
}

struct BattleCtx {
    CUnit c[3];
    u8 padDE0[0x15ec - 0xde0];
    u32 f15ec;
};

extern BattleCtx lbl_803C8E80;

void battleUnitsStaticInit(void) {
    BattleCtx* b = &lbl_803C8E80;
    combCtorV(&lbl_803C8E80.c[0]);
    CUnit* c1 = &b->c[1]; combCtor(c1);
    CUnit* c2 = &b->c[2]; combCtor(c2);
    b->f15ec = 0;
    __register_global_object(&lbl_803C8E80, (void*)battleUnitsDtor, lbl_803C8E70);
}
}
