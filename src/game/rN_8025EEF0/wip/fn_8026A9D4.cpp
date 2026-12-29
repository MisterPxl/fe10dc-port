#include "game/names.h"
/* introLoadResources and introAdvanceToNextEntry: 10-16 words. Registers want base r31, id r30, n r29, i r28, ofs r27. Inline return gives the right branch shape. */
static inline int introFind(int i, int id) {
    int n;
    int ofs;
    void* h;
    u8* t;
    h = residentDataFindByName(INTRO_NAME);
    n = (s16)bufReadBE16(&h);
    ofs = i * 0x40;
    for (; i < n; ofs += 0x40, i++) {
        t = residentDataFindByName(INTRO_NAME) + 4;
        if (id == t[ofs]) {
            return i;
        }
    }
    return -1;
}

#pragma push
#pragma use_lmw_stmw off
void introLoadResources(u8* q) {
    IntroProc* p = (IntroProc*)q;
    int m;
    int id;
    int i;
    fxDataLoadTables();
    residentFileLoadLinked(lbl_8037307C + 0x19);
    p->m6C = sheetLoad(lbl_8037307C + 0x27);
    p->m78 = residentFileLoadLinked(messageFilePathBuild(lbl_8037307C + 0x37));
    p->skip = 0;
    *(void**)(q + 0x7C) = procChildSpawn(p);
    gameControllerSetWord60(4);
    soundEnvVolumeRamp(0, 0.0f, 0.0f);
    soundSfxVolumeRamp(0, 0.7f, 0.0f);
    id = lbl_804CC038;
    *(u16*)(q + 0x5C) = id;
    *(s16*)(q + 0x5E) = introFind(0, id);
    optionsDefaultsFromSound(gameDataSettingsPtr(lbl_803CAB38));
    m = 2;
    ((GameCfg*)gameDataSettingsPtr(lbl_803CAB38))->mode = m;
    optionsApplyAll(gameDataSettingsPtr(lbl_803CAB38));
}
#pragma pop

void introAdvanceToNextEntry(u8* q) {
    int id;
    int i;
    i = *(s16*)(q + 0x5E) + 1;
    id = *(u16*)(q + 0x5C);
    i = introFind(i, id);
    *(s16*)(q + 0x5E) = i;
    if ((s16)i < 0) {
        procScriptGotoState(q, 4);
    }
}

