#include "game/names.h"
/* AI: unit flag setup, range marks. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
extern u8 lbl_80387438[];
extern u8 lbl_803CAB38[];
extern u8 lbl_804CB830;
extern SkillAct lbl_80387690[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C4;
#else
extern u32 lbl_804CA5C4;
#endif
void aiUpdateLowHpFlag(Unit*);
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
void armyRelationTableBuild(u8*, int);
int aiWorkBufferGet(void);
#if TARGET_PC
FE10_PROTO void scoreTablePtrSet(Map*, p32arg);
#else
void scoreTablePtrSet(Map*, int);
#endif
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
void mapRangeFillFrom(Map*, int, int, u8, u8);
#if TARGET_PC
FE10_PROTO void mapRangeFillThroughObjects(Map*, int, int, p32arg, p32arg);
#else
void mapRangeFillThroughObjects(Map*, int, int, u8, u8);
#endif
s8 unitEffectiveMovement(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void mapCursorSetTilePos(u8*, f32, f32);
void moveSessionSetTile(AiAct*, int, int);
u8* fn_80081194_(void);
void unitEquipWeapon(Unit*, int);
u8 itemMinRangeBase(u8*, Unit*);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u8 itemSlotMight(Inv*);
#if TARGET_PC
FE10_PROTO void unitTurnTowardTile(Unit*, int, int, int, int, p32arg);
#else
void unitTurnTowardTile(Unit*, int, int, int, int, void*);
#endif

void procCpPutCursorStart(f32* p);

void procCpPerformInit(u8* p);

void aiRecomputeFlagsAll(void) {
    u8 tbl[0xB];
    Inv* base;
    int id;
    armyRelationTableBuild(tbl, 3);
    for (id = 1; id <= 0xFE; id++) {
        Unit* u = UnitGet(id);
        if (u->person && tbl[u->team[8]]) {
            int i;
            Inv* p;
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
            {
                Inv* q = base;
                int j;
                for (j = 0; j < 7; j++, q++) {
                    if (!q || !q->item) break;
                    if (unitCanUseStaffItem(u, q->item) && (u8)(q->item ? q->item[0x14] : 0x13) == 0x86) {
                        u->w3B4 |= 0x10;
                    }
                }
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
    }
}

void aiRecomputeFlagsForUnit(Unit* u);

void aiMarkThreatRangeWithSkills(Unit* u, u8 a, u8 b) {
    Map* m = &lbl_803EC898;
    int ux, uy, r, x0, y0, x1, y1, yy;
    scoreTablePtrSet(m, aiWorkBufferGet());
    mapPlaneFill(m, 9, 0);
    ux = u->x;
    uy = u->y;
    r = unitEffectiveMovement(u);
    x0 = ux - r;
    if (x0 < m->x0) {
        x0 = m->x0;
    }
    y0 = uy - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = ux + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(ux - xx) + ABS(uy - yy)) {
                if (lbl_803EC898.costS[(s8)xx + (s8)yy * 0x40] >= 0 && lbl_803EC898.b5S[(s8)xx + (s8)yy * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)xx, (s8)yy) && lbl_803EC898.ter[0][(s8)xx + (s8)yy * 0x40] == 0) {
                    mapRangeFillFrom(m, (s8)xx, (s8)yy, a, b);
                }
            }
        }
    }
    mapPlaneSelect(m, 6);
}
void aiMarkThreatRangeNoSkills(Unit* u, u8 a, u8 b) {
    Map* m = &lbl_803EC898;
    int ux, uy, r, x0, y0, x1, y1, yy;
    scoreTablePtrSet(m, aiWorkBufferGet());
    mapPlaneFill(m, 9, 0);
    ux = u->x;
    uy = u->y;
    r = unitEffectiveMovement(u);
    x0 = ux - r;
    if (x0 < m->x0) {
        x0 = m->x0;
    }
    y0 = uy - r;
    if (y0 < lbl_803EC898.y0) {
        y0 = lbl_803EC898.y0;
    }
    x1 = ux + r;
    if (x1 > lbl_803EC898.x1 - 1) {
        x1 = lbl_803EC898.x1 - 1;
    }
    y1 = uy + r;
    if (y1 > lbl_803EC898.y1 - 1) {
        y1 = lbl_803EC898.y1 - 1;
    }
    for (yy = y0; yy <= y1; yy++) {
        int xx;
        for (xx = x0; xx <= x1; xx++) {
            if (r >= ABS(ux - xx) + ABS(uy - yy)) {
                if (lbl_803EC898.costS[(s8)xx + (s8)yy * 0x40] >= 0 && lbl_803EC898.b5S[(s8)xx + (s8)yy * 0x40] == 0 && !aiTileClosedToArmy2Unit(u, (s8)xx, (s8)yy) && lbl_803EC898.ter[0][(s8)xx + (s8)yy * 0x40] == 0) {
                    mapRangeFillFrom(m, (s8)xx, (s8)yy, a, b);
                }
            }
        }
    }
    mapPlaneSelect(m, 6);
}
void aiEquipBestFlexRangeWeaponAfterMove(void) {
    Inv* p;
    Unit* u = lbl_803CA870.unit;
    BOOL ok;
    if ((s8)lbl_803CA870.b16 != 0) {
        ok = 0;
    } else if (lbl_804183F0.flags & 4) {
        ok = 0;
    } else if (u->flags10C & 0x18) {
        ok = 0;
    } else {
        switch (lbl_803CA870.action) {
        case 0xF:
        case 0x10:
        case 0x15:
        case 0x16:
        case 0x28:
        case 0x3A:
        case 0x41:
            ok = 0;
            break;
        default:
            ok = 1;
            break;
        }
    }
    if (ok) {
        int best = -1;
        int m = -0x80;
        BOOL any = 0;
        int i;
        p = u->inv;
        for (i = 0; i < 7; i++, p++) {
            if (!p->item) break;
            if (unitCanUseWeaponItem(u, p->item)) {
                any = 1;
                if ((u8)(p->item ? itemMinRangeBase(p->item, u) : 0) <= 1 && (u8)(p->item ? itemMaxRangeWithSkill(p->item, u) : 0) > 1 && m < (int)itemSlotMight(p)) {
                    m = (s8)itemSlotMight(p);
                    best = i;
                }
            }
        }
        if (any) {
            unitEquipWeapon(u, (s8)best);
        }
    }
}
}
