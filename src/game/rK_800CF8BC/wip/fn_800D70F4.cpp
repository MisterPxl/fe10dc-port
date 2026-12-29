#include "game/names.h"
/* triangleAttackEffectStart: 2 words: li of the counter schedules after addi r31; see fn_800D6EE4.cpp for declarations. */
static inline int fn_800D70F4_i(void* p) {
    Glob* g = (Glob*)lbl_803C8E80;
    u32 u[4];
    /*P*/
    u32 u3;
    int i;
    const char* s;
    u32* q;
/*E*/
    if (!(g->fl & 0x1000)) {
        return 0;
    }
    u[0] = g->u3F0;
    u[1] = g->u15F0;
    u[2] = g->u15F4;
    u3 = g->u890;
    u[3] = u3;
    if (u[0] == 0) {
        return 0;
    }
    if (u[1] == 0) {
        return 0;
    }
    if (u[2] == 0) {
        return 0;
    }
    if (u3 == 0) {
        return 0;
    }
    for (i = 0, q = u; i < 3; i++, q++) {
        void* m;
        unitTurnTowardUnit(*q, u3, 0x18, 0, p);
        m = effectSpawnByName(lbl_8036651C + 0x3A, p);
        if (m) {
            effectAimAtPair(m, *q, u3);
        }
    }
    s = messageTextResolve(lbl_8036651C + 0x47);
    ChatMsg((Glob*)lbl_803C8E80, s);
    triangleAttackTalkOpen(p);
    return 1;
}
int triangleAttackEffectStart(void* p) { return fn_800D70F4_i(p); }
