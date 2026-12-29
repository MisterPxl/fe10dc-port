#include "game/names.h"
/* unitExpUntilLevelCap (round m29): exact. The dead `b` after the second switch's compare chain comes from a case-4 body
 * with a test CW folds away (`if (u) break; break;`; u was already dereferenced). `case 4: break; break;`, `if (1)`,
 * goto and default variants keep the right tree but drop the dead branch; adding `case 0` changes the tree. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern u8* gameDataSettingsPtr(void*);
extern u8 lbl_803CAB38[];
extern u8 unitGetExperience(Unit*);
extern void* lbl_804CA4E8; extern void* lbl_804CA594;
#if TARGET_PC   /* set for a campaign that promotes by items alone (port/editor/campaign_host.cpp): the last level is the last */
int fe10_promotion_by_item = 0;
#endif
static inline BOOL CanPromote(Unit* u) {
#if TARGET_PC
    if (fe10_promotion_by_item) return 0;
#endif
    if (skillTableHasName(u->skills, lbl_804CA4E8)) return 0;
    if (skillTableHasName(u->skills, lbl_804CA594)) return 0;
    return u->job->p14 != 0;
}
int unitExpUntilLevelCap(Unit* u) {
    switch (*(u32*)gameDataSettingsPtr(lbl_803CAB38) & 3) {
    case 1:
        return 0;
    case 2:
        return 0x64;
    }
    if (u->hp == 0) {
        return 0;
    }
    switch (u->team[8]) { case 4: if (u) break; break; case 1: return 0; case 2: case 3: return 0x64; }
    if (unitGetExperience(u) == 0xff) {
        return 0;
    }
    {
        /*P*/
        s8 g;
        int m;
        int v;
        /*E*/
        m = (u->job->fb - 1) * 100;
        if (CanPromote(u)) {
            m += 100;
        }
        g = u->gauge;
        {int e = unitGetExperience(u); v = m - (e + (g - 1) * 100);}
        if (v < 0) {
            v = 0;
        }
        return v;
    }
}
}
