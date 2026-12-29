#include "game/names.h"
#include "game/rQ_80163178/common.h"
extern "C" {
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C4;
#else
extern u32 lbl_804CA5C4;
#endif
int aiUpdateLowHpFlag(Unit*);
int unitCanUseStaffItem(Unit*, u8*);
int unitCanUseWeaponItem(Unit*, u8*);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
u8* itemSlotAttrsPtr(Inv*);
void aiUpdateStaffFlags(Unit*);
void aiUpdateWeaponRangeFlags(Unit*);
int unitMoveStopStatusAny(void*);
}
extern "C" void aiRecomputeFlagsForUnit(Unit* u) {
    int k;
    int i;
    Inv* p;
    Inv* base;
    Inv* q;
    u->w3B4 &= 0xFAFFC02B;
    aiUpdateLowHpFlag(u);
    base = u->inv;
    p = base;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (unitCanUseStaffItem(u, p->item)) {
            u8* it = p->item;
            if ((u8)(it ? it[0x14] : 0x13) == 0x81 || (u8)(it ? it[0x14] : 0x13) == 0x82) {
                u->w3B4 |= 4;
            }
        }
    }
    k = 0;
    q = base;
    while (k < 7) {
        if (!q || !q->item) break;
        if (unitCanUseStaffItem(u, q->item) && (u8)(q->item ? q->item[0x14] : 0x13) == 0x86) {
            u->w3B4 |= 0x10;
        }
        k++;
        q++;
    }
    if (skillTableHasName(u->skills, lbl_804CA5C4)) {
        u->w3B4 |= 0x2000;
    }
    for (i = 0; i < 7; i++, base++) {
        if (!base || !base->item) break;
        if (unitCanUseWeaponItem(u, base->item) && (*(u32*)(itemSlotAttrsPtr(base) + 4) & 2)) {
            u->w3B4 |= 0x40;
            break;
        }
    }
    aiUpdateStaffFlags(u);
    aiUpdateWeaponRangeFlags(u);
    if (unitMoveStopStatusAny((u8*)u + 0x110)) {
        u->w3B4 |= 0x1000000;
    }
}
