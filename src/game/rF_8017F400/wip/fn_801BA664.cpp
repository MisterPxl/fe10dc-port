#include "game/names.h"
/* near misses; take the declarations from ../fn_801BA664.cpp */
int helpListSkillSortKey(void* self, Row* e, int col) {
    int r = 0;
    U* u = e->u;
    switch (col) {
    case 0:
        return SortKey(u);
    case 1: {
Slot* s; int i; SkillD* d;
        for (i = 0, s = u->x12C; i < 18; i++, s++) { if (s && (d = s->p) && d->x1F) r++; }
        return r; }
    case 2:
        return Aff(u);
    case 3: {
        U* o = unitFindSupportTargetUnit(u);
        if (o) return unitGetSupportPoints(o, unitSupportIndexOfUnit(o, u));
    }
    }
    return 0;
}

void helpListSkillCellDraw(void* self, Row* e, int r5, f32 x, f32 y) {
    Slot* out[6];
    U* o;
    int k;
    Slot* s;
    int i2;
    SkillD* d;
    int n;
    U* u;
    int i;

    gfxStateBegin();
    transformSetTranslateScale(x, y, 300.0f, 1.0f);
    gfxSetStateCallback((void*)unitListSetScissorRightPane, 0);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    u = e->u;
    {
        n = 0;
        for (i = 0, s = u->x12C; i < 18; s++, i++) { if (s && (d = s->p) && d->x1F && n < 6) out[n++] = s; }
        if (n > 0) {
            for (i2 = n - 1; i2 >= 0; i2--) {
                int xp = 0xEA + i2 * 20; ICONS2->v4(xp, 0, out[i2]->p->x1F);
            }
        }
    }
    ICONS->v4(0x174, 0, affinityIconIndex((u8)Aff(u)));
    o = unitFindSupportTargetUnit(u);
    k = 0x1A6;
    if (o) {
        ICONS->v4(k, 0, affinityIconIndex((u8)Aff(o)));
        unitListTextDrawShaded(2, r5, (void*)personDisplayName(o->ec), 32.0f + (x + (f32)k), y);
    } else {
        unitListTextDrawShaded(2, r5, lbl_80389CD8, 32.0f + (x + (f32)k), y);
    }
}
