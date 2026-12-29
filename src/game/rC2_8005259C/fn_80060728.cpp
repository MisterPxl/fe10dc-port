#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" Opt44* gameDataSettingsPtr(GameData* g) {
    return (Opt44*)((u8*)saveGameBlockAddress() + 0x44);
}

extern "C" NamedThing* gameDataCurrentChapterRecord(GameData* g) {
    return chapterDataFind(g->b10);
}

extern "C" int gameDataHasConvoy(void* p) {
    return convoyListForCurrentArmy(p) != 0;
}

extern "C" int gameDataChapterNotMainStory(GameData* g) {
    return g->b10 >= 4 || g->b10 == 0;
}

extern "C" int gameDataChapterNamePrefixCheckA(GameData* g) {
    return fn_802912A4(chapterDataFind(g->b10)->name, lbl_803620E4 + 4, 3) == 0;
}

extern "C" int gameDataChapterNamePrefixCheckB(GameData* g) {
    return fn_802912A4(chapterDataFind(g->b10)->name, lbl_803620E4 + 0xc, 3) == 0;
}
