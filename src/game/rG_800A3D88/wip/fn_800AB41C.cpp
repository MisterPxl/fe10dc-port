#include "game/names.h"
// Near misses, see NOTES.md. Needs declarations from ../fn_800ABFB8.cpp.
// 200 vs 198 words: two registers too many; the rest of the shape is right.
int battleSceneCombatantsInit(Bat* b) {
    for (int i = 0; i < 2; i++) {
        Ch* c = At(b, i);
        int k = battleSlotIndexForSide(b->m88, i);
        c->m55 = k;
        UP* p = battleFighterSlotAddress(b->m88, k);
        if (p != NULL && UnitOf(p) != NULL) {
            void* d;
            if (IsR(b)) d = battleUnitRecordForUnit(UnitOf(p), 1);
            else d = battleUnitRecordForUnit(UnitOf(p), 0);
            if (d == NULL) return 0;
            c->data = d;
            fxEntityLoad(c);
            fxEntityPaletteApplyForUnit(c, p->u);
            fxEntityHandEffectsSet(c, fighterWeaponSlot(p), 0);
            for (int j = 0; j < 2; j++) {
                if (lbl_803C8E80.m15f0[j != 0] != NULL) {
                    b->m8c[j] = battleUnitRecordForUnit((Un*)lbl_803C8E80.m15f0[j != 0], 0);
                }
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        Ch* c = At(b, i);
        if (fxEntityHasModel(c)) {
            Un* u = battleFighterSlotAddress(b->m88, c->m55)->u;
            fxEntityFlagsFromUnit(c, u);
            c->m57 = b->m78;
            fxEntityChildModelLoad(c, -1);
            if (fxEntryHasNamedFlag(c->data, STR(0x1D)) != NULL) {
                b->m82 = 1;
                b->m85 = 0;
            }
            if (skillTableHasName((u8*)u + 300, lbl_804CA5A0)) fxEntityEffectReplace(c);
            if (skillTableHasName((u8*)u + 300, lbl_804CA5AC)) {
                fxEntityEffectReplace(c);
                if (battleWeaponByName(STR(0x2A))) handEffectsRebuild(c, battleWeaponIndexOf(), 0);
            }
        }
    }
    b->m70 = battleSceneCombatantById(b, battleSideIndexOrNone(b->m88));
    b->m74 = battleSceneCombatantById(b, battleOtherSideIndex(b->m88));
    if (b->m81 != 0) {
        if (fxEntityHasVariantKey(b->m70, STR(0x3B)) == 0) b->m81 = 0;
        if (b->m82 != 0) b->m81 = 0;
        if (b->m88->mC != 0) b->m81 = 0;
    }
    return 1;
}
