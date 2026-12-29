#include "game/names.h"
/* unitParamNumberDraw: 6 of 22 words differ */
void unitParamNumberDraw(int x, int y, int a) {
    f32 fx;
    f32 fy;
    fy = y;
    fx = x;
    numberReadoutDrawThunk(a, 0, fx, fy);
}

/* shopLoadItemTable: 18 of 60 words differ */
void shopLoadItemTable(TitleP* p) {
    char buf[0x40];
    switch (*(u8*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x11)) {
    case 3:
    case 0:
        strcpy(buf, lbl_8038C0EC);
        break;
    case 1:
        strcpy(buf, lbl_8038C0D8);
        break;
    case 2:
        strcpy(buf, lbl_8038C0C4);
        break;
    }
    if (baseCardSheetsAreReady() == 0) return;
    if (fileTableIsReady(basesRectFileNameByLanguage()) == 0) return;
    if (!fileTableIsReady(buf)) goto end;
    goto load;
load:
    baseCardLoadSheets();
    p->s44 = residentFileLoadLinkedFlags(basesRectFileNameByLanguage(), 0x80);
    p->s48 = residentFileLoadLinkedFlags(buf, 0x80);
    nodeUnblock(p);
end:
    return;
}

