#include "game/names.h"
#include "game/rB_8002E1C4/actwin.h"

extern "C" {
void unitInfoCardTransformGaugePanelDraw(MapUnit* u);

TILE_FN(previewHurtOrStatusSlot0CMarkInit)
DRAW8_FN(previewValiantTargetsSlot2CFrameDraw, unitInfoCardTransformGaugePanelDraw)
}
