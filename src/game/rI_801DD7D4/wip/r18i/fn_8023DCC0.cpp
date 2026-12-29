#include "game/names.h"
/* WIP (round 18): class `other`, 113 of 113 instructions, 3 words: `li`/`addi` scheduling in the
   prologue; the original also uses the saved zero of `f` (r30) for name[0] and hash. Needs
   fileTableFindByName.symbols.json ({"...bss.0": "lbl_80425478"}). */
/* fileTableFindByName: find a loaded archive/file entry by name (hash, then string compare) in both lists. */
#include "game/rI_801DD7D4/fn_fe.h"
extern "C" {
extern u8 lbl_80390C58[];
FE* sound_ut_list_get_next(void*, FE*);
void fileNodeSetName(FE*, const char*);
int fn_80291188(const char*, const char*);
}
static inline void feInit(FE* e) {
    e->flags = 0;
    e->vt = lbl_80390C58;
    e->name[0] = 0;
    e->a4b = -1;
    e->hash = 0;
    e->rc = 0;
    e->a56 = 2;
    e->parent = 0;
    e->data = 0;
    e->size = 0;
    e->pos = 0;
    e->a4 = 0;
    e->a8 = 0;
}
struct Key { FE e; Key() { feInit(&e); } ~Key() { feInit(&e); } };
extern "C" FE* fileTableFindByName(const char* name) {
    FE* f = NULL;
    Key k;
    VO0N* l;
    FE* a;
    fileNodeSetName(&k.e, name);
    l = (VO0N*)sLock;
    l->v08();
    for (a = sound_ut_list_get_next(sA, NULL); a != NULL; a = sound_ut_list_get_next(sA, a)) {
        if (k.e.hash == a->hash && fn_80291188(k.e.name, a->name) == 0) { f = a; goto done; }
    }
    for (a = sound_ut_list_get_next(sB, NULL); a != NULL; a = sound_ut_list_get_next(sB, a)) {
        if (k.e.hash == a->hash && fn_80291188(k.e.name, a->name) == 0) { f = a; goto done; }
    }
done:
    l->v10();
    return f;
}
