#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
typedef struct T3 { int a, b, c; } T3;
typedef struct O3 { u8 pad[0x44]; T3 x44; } O3;
void outfitIconPanelCallbackSet(O3* o, T3 v) { o->x44 = v; }
void iconButtonsCallbackSet(O3* o, T3 v) { o->x44 = v; }
void iconButtons3CallbackSet(O3* o, T3 v) { o->x44 = v; }
void iconButtons6CallbackSet(O3* o, T3 v) { o->x44 = v; }
}
