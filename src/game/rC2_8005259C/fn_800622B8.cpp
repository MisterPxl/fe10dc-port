#include "game/names.h"
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" Vec3 mapShownPointWithHeight(GameData* g) {
    Vec3 v;
    v.x = g->f944;
    v.y = g->f948;
    v.z = mapSurfaceHeightAt(lbl_803EC898, v.x, v.y);
    return v;
}

extern "C" void chapterWinTermSet(NameTable* t, int i, const char* s) {
    if (s) {
        fn_802910CC(t->a30[i], s, 0xc);
    }
}

extern "C" const char* chapterWinTermText(NameTable* t, int i) {
    return messageTextResolve(t->a30[i]);
}

extern "C" void chapterLoseTermSet(NameTable* t, int i, const char* s) {
    if (s) {
        fn_802910CC(t->a54[i], s, 0xc);
    }
}

extern "C" const char* chapterLoseTermText(NameTable* t, int i) {
    return messageTextResolve(t->a54[i]);
}
