#include "game/names.h"
/* procCpPerformInit (round 18): other by one instruction: li r0,1 (b = 1) should come before addi r9 (the map base). Everything else matches. */
/* AI: unit flag setup, range marks. */
#include "game/rQ_80163178/common.h"
#define ABS(a) ((a) < 0 ? -(a) : (a))
extern "C" {
extern u8 lbl_80387438[];
extern u8 lbl_803CAB38[];
extern u8 lbl_804CB830;
extern SkillAct lbl_80387690[];
extern u32 lbl_804CA5C4;
void aiUpdateLowHpFlag(Unit*);
int unitCanUseStaffItem(Unit*, u8*);
int unitCanUseWeaponItem(Unit*, u8*);
int skillTableHasName(void*, u32);
u8* itemSlotAttrsPtr(Inv*);
void aiUpdateStaffFlags(Unit*);
void aiUpdateWeaponRangeFlags(Unit*);
int unitMoveStopStatusAny(void*);
void armyRelationTableBuild(u8*, int);
int aiWorkBufferGet(void);
void scoreTablePtrSet(Map*, int);
void mapPlaneFill(Map*, int, int);
void mapPlaneSelect(Map*, int);
void mapRangeFillFrom(Map*, int, int, u8, u8);
void mapRangeFillThroughObjects(Map*, int, int, u8, u8);
s8 unitEffectiveMovement(Unit*);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void mapCursorSetTilePos(u8*, f32, f32);
void moveSessionSetTile(AiAct*, int, int);
u8* fn_80081194_(void);
void unitEquipWeapon(Unit*, int);
u8 itemMinRangeBase(u8*, Unit*);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u8 itemSlotMight(Inv*);
void unitTurnTowardTile(Unit*, int, int, int, int, void*);

void procCpPutCursorStart(f32* p);

void procCpPerformInit(u8* p);

void aiRecomputeFlagsAll(void);

void aiRecomputeFlagsForUnit(Unit* u);

void aiMarkThreatRangeWithSkills(Unit* u, u8 a, u8 b);
void aiMarkThreatRangeNoSkills(Unit* u, u8 a, u8 b);
void aiEquipBestFlexRangeWeaponAfterMove(void);
}


static inline BOOL IsM() { BOOL b = 1; u8 m = lbl_804CB830; if (m != 1 && m != 2) b = 0; return b; }
static inline BOOL IsM2(u8 m) { BOOL b = 1; if (m != 1 && m != 2) b = 0; return b; }
/* ---- procCpPerformInit ---- */
extern "C" {
void procCpPerformInit(u8* p) {
    AiAct* a = &lbl_803CA870;
    Map* m = &lbl_803EC898;
    p[0x34] = 1;
    {
        BOOL b = IsM();
        if (b && lbl_803CAB38[0x11] == 1) {
            if (m->ter[2][a->x0 + a->y0 * 0x40] != 0 || m->ter[2][a->x + a->y * 0x40] != 0) {
                mapCursorSetTilePos(lbl_803CAB38, a->x0, a->y0);
            } else {
                p[0x34] = 0;
                if (a->action == 0x26) {
                    mapCursorSetTilePos(lbl_803CAB38, a->x0, a->y0);
                }
            }
        } else {
            mapCursorSetTilePos(lbl_803CAB38, a->x0, a->y0);
        }
    }
}
}
