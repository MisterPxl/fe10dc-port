#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

struct Sprite { u8 pad[0x18]; u32 flags; };
#if TARGET_PC
struct Effect { u8 pad[0x30]; FE10_P32(Sprite) x30; };
#else
struct Effect { u8 pad[0x30]; Sprite* x30; };
#endif
struct MapUnit;
#if TARGET_PC
struct Ctx { u8 pad[0x40]; FE10_P32(void) x40; };
#else
struct Ctx { u8 pad[0x40]; void* x40; };
#endif

#if TARGET_PC
class Win {
public:
    u32 x0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void getPos(int* x, int* y, int* col) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, x, y, col); }
    FE10_P32(Effect) x8;
    FE10_P32(Effect) xc;
    FE10_P32(Effect) x10;
    FE10_P32(Effect) x14;
};
#else
class Win {
public:
    u32 x0;
    virtual void getPos(int* x, int* y, int* col);
    Effect* x8;
    Effect* xc;
    Effect* x10;
    Effect* x14;
};
#endif

extern "C" {
extern u8 lbl_803CA7C0[];
MapUnit* armyUnitRecordFromIndex(void* p);
void battleForecastWindowDraw(void* p, MapUnit* u, int a, int b, int c);

void forecastWindowBoxesRefresh(Win* self, Ctx* c)
{
    int x, y, col;
    self->x8->x30->flags |= 0x10;
    self->xc->x30->flags |= 0x10;
    self->x10->x30->flags |= 0x10;
    self->x14->x30->flags |= 0x10;
    if (c == 0) return;
    if (c->x40 == 0) return;
    if (armyUnitRecordFromIndex(c->x40) == 0) return;
    self->getPos(&x, &y, &col);
    battleForecastWindowDraw(lbl_803CA7C0, armyUnitRecordFromIndex(c->x40), x, y, col);
}
}
