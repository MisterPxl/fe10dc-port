#include "game/names.h"
/* Ending the children of a process; both inline Proc_End. */
#include "game/rJ_800799AC/proc_pm.h"

extern "C" {

#pragma use_lmw_stmw on

/* Proc_EndChildren */
void nodeDestroyChildren(Proc* parent) {
    Proc* q;
    if (parent == 0) {
        return;
    }
    q = parent->child;
    while (q != 0) {
        Proc* n = q->prev;
        if (q != 0 && q->script != 0 && !(q->flags & PROC_ENDED)) {
            ((ProcM*)q)->endBody();
        }
        q = n;
    }
}

/* Proc_EndChildrenOfClass */
void nodeDestroyChildrenWithScript(Proc* parent, void* script) {
    Proc* q;
    if (parent == 0) {
        return;
    }
    q = parent->child;
    while (q != 0) {
        Proc* n = q->prev;
#if TARGET_PC   /* compare 32-bit forms: a script in the host image is reached through its window alias */
        if (q->script.v == fe10_c32((const void*)script)) {
#else
        if (q->script == script) {
#endif
            if (q != 0 && q->script != 0 && !(q->flags & PROC_ENDED)) {
                ((ProcM*)q)->endBody();
            }
        }
        q = n;
    }
}

#pragma use_lmw_stmw off

}
