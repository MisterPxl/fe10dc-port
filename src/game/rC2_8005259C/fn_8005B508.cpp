#include "game/names.h"
/* prepOutfitBackdropWindowBuild .. prepExtraSpawnSecondBackdropWindowBuild: fifteen identical sortie-menu commands: add the help bar (id -0x1000, second line
   on) to the proc, then end the proc (nodeUnblock).
   Exact (check_func.py --symbol-map prepOutfitBackdropWindowBuild.symbols.json --strict-references); help bar class in hb316.h. */
#include "game/helpbar.h"
#pragma auto_inline off
extern "C" {
extern char lbl_80361F9C[];
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void nodeUnblock(void*);
}

#define ADD_ITEM_FN(name) \
    extern "C" void name(void* proc) { \
        HbHelpBar* b = new HbHelpBar(0x316); \
        int one = 1; \
        b->id = -0x1000; \
        b->s.w[3] = one; \
        b->a64 = lbl_80361F9C + 0x6f; \
        b->flags |= 0x10; \
        b->a60 = 0; \
        b->a28 = 8; \
        uiSlideTaskInsertEntry(proc, b); \
        HbHelpBar* h = (HbHelpBar*)uiTaskWindowFindById(proc, -0x1000, 0); \
        if (h != 0) h->a60 = one; \
        nodeUnblock(proc); \
    }

ADD_ITEM_FN(prepOutfitBackdropWindowBuild)
ADD_ITEM_FN(prepConversationBackdropWindowBuild)
ADD_ITEM_FN(prepOutfitBackdropWindowBuildAlt)
ADD_ITEM_FN(prepWeaponShopBackdropWindowBuild)
ADD_ITEM_FN(prepItemShopBackdropWindowBuild)
ADD_ITEM_FN(prepSellShopBackdropWindowBuild)
ADD_ITEM_FN(prepForgeShopBackdropWindowBuild)
ADD_ITEM_FN(prepEduExpBackdropWindowBuild)
ADD_ITEM_FN(prepAssignSkillBackdropWindowBuild)
ADD_ITEM_FN(prepSupportBackdropWindowBuild)
ADD_ITEM_FN(prepConversationBackdropWindowBuildAlt)
ADD_ITEM_FN(prepResultReportBackdropWindowBuild)
ADD_ITEM_FN(prepSlideRemoveOnlyBackdropWindowBuild)
ADD_ITEM_FN(prepExtraSpawnFirstBackdropWindowBuild)
ADD_ITEM_FN(prepExtraSpawnSecondBackdropWindowBuild)
