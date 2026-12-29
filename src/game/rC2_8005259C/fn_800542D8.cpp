#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

typedef struct UnitVisitor {
    void* vt;
    Unit2* u;
} UnitVisitor;
extern "C" int supportPointsAdjacencyAward(void) {
    UnitVisitor v;
    Unit2* u;
    v.vt = lbl_8037E0F8;
#if TARGET_PC
    u = ((Unit2*)fe10_p32(*(u32*)(lbl_804CB814 + lbl_803CAB38.b11 * 0xc)));
#else
    u = *(Unit2**)(lbl_804CB814 + lbl_803CAB38.b11 * 0xc);
#endif
    while (u) {
        if (u->pers->wdc) {
            v.u = u;
            if (!((u32)u->flags108 & 4)) {
                neighbourUnitsOpenVisit(&v, u->x102, u->y103);
            }
            unitPartnerNotifyIfPresent(&v, u);
        }
        u = u->next;
    }
    return 0;
}
