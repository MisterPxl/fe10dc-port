#include "game/names.h"
/*
 * chapterAffinityIndex: 2 of 10 words differ. The original schedules `lwz r3, 0x90(r3)` before `stw r0,
 * 0x14(r1)`. Tried every installed compiler, other -O and -proc flags, an inline wrapper, bool
 * and int callee returns. The callee returns wider than u8: declare int affinityIndexFromName(void*).
 * Uses struct Obj90 { u8 pad[0x90]; void* p90; }.
 */
u8 chapterAffinityIndex(Obj90* p)
{
    return affinityIndexFromName(p->p90);
}

/*
 * scriptRegist: 8 of 68 words differ, all a swap of r4/r5 (want counter r4, slot pointer r5).
 * Same flag helpers as scriptGlobal in ../fn_80092D04.cpp.
 */
int scriptRegist(char* name)
{
    int i;
    if (flagFind(&lbl_803CAB38, name) < 0) {
        for (i = 0x7f; i >= 0; i--) {
            if (!flagSlotUsed(&lbl_803CAB38, i)) {
                lbl_803CAB38.names[i] = name;
                lbl_803CAB38.hashes[i] = stringHash(name);
                break;
            }
        }
    }
    return 1;
}

/*
 * scriptFlagTest: 7 of 62 words differ. The original loads name[0] after the register saves; ours
 * loads it right after stw r0. Tried a flagGet inline. Needs flagFind and flagGetBit from
 * ../fn_80092D04.cpp.
 */
BOOL scriptFlagTest(const char* name)
{
    if (*name == '\0') {
        return 0;
    }
    return flagGetBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, name));
}

