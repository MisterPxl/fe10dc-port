#include "game/names.h"
/* near misses; take the declarations from ../fn_801CAE88.cpp */
void modelRampUpdate(PZ2* p) {
    int v;
    p->x34++;
    if (p->x3C > p->x3D) {
        v = easeOutCurve(2, p->x3C, p->x3D, p->x38, p->x34);
    } else {
        v = easeInCurve(2, p->x3C, p->x3D, p->x38, p->x34);
    }
    gActorSetAlpha(p->m->x14, (u8)v);
    if (p->x38 == p->x34) nodeUnblock(p);
}
