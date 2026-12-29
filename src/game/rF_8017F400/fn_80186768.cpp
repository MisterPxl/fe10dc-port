#include "game/names.h"
/* classChangeActorDtor: class change event teardown; the three unit destructors are inlined. */
#include "game/rF_8017F400/types.h"
extern "C" {
#if TARGET_PC
typedef struct Ev { u8 pad[0x58]; FE10_P32(u8) x58; } Ev;
#else
typedef struct Ev { u8 pad[0x58]; u8* x58; } Ev;
#endif
extern u8 lbl_803C8E80[];
extern void battleSceneCleanup(Ev*);
extern void battleStateAssign(void*, void*);
#if TARGET_PC
extern FE10_PROTO void battleFieldsReset(void*);
#else
extern void* battleFieldsReset(void*);
#endif
extern void itemSlotDtor(void*, int);
extern void fn_8028C0D0(void*, void*, u32, u32);
extern void fn_80079210(void*);
extern void effectsClearUnkept(void);
static inline void Dtor(u8* u) {
    if (u) {
        battleFieldsReset(u);
        itemSlotDtor(u + 0x41c, -1);
        itemSlotDtor(u + 0x3f4, -1);
        if (u) if (u) if (u) if (u) if (u) if (u) if (u) {
            fn_8028C0D0(u + 0x1bc, (void*)itemSlotDtor, 0x28, 7);
        }
    }
}
void classChangeActorDtor(Ev* p) {
    u8* m;
    battleSceneCleanup(p);
    battleStateAssign(lbl_803C8E80, p->x58);
    m = p->x58;
    if (m) {
        if (m) {
            Dtor(m + 0x940);
            Dtor(m + 0x4a0);
            Dtor(m);
            fn_80079210(m);
        }
        p->x58 = 0;
    }
    effectsClearUnkept();
}
}
