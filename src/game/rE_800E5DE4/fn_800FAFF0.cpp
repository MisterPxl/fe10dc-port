#include "game/names.h"
// Update the map position unless either of the two blocking flags is set.
extern "C" {
struct MapObject {
    int pad;
    float x, y;
    unsigned char gap[0x100];
    unsigned int flags;
};
extern unsigned char lbl_803CAB38[0x988];
void mapCursorSetTilePos(float x, float y, void* state);
void cameraSnapFocusToTarget(void);

void cursorMoveToUnit(MapObject* object, int refresh) {
    if (!(object->flags & 0x18)) {
        // Load both floats before narrowing them; their order matches the
        // original conversion and stack-store sequence.
        float y = object->y;
        float x = object->x;
        mapCursorSetTilePos((int)x, (int)y, lbl_803CAB38);
        if (refresh) {
            cameraSnapFocusToTarget();
        }
    }
}
}
