#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

struct Sprite {
    u8 pad[8];
    s16 x8;
    u8 pada[0xc - 0xa];
    u8 xc;
    u8 padd[0x18 - 0xd];
    u32 flags;
};
#if TARGET_PC
struct Effect {
    u8 pad[0x30];
    FE10_P32(Sprite) x30;
};
#else
struct Effect {
    u8 pad[0x30];
    Sprite* x30;
};
#endif
struct MapUnit;
struct Spot {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    u32 x4;
};
#if TARGET_PC
struct Ctx {
    u8 pad[0x3e];
    s8 x3e;
    s8 x3f;
    FE10_P32(Spot) x40;
};
#else
struct Ctx {
    u8 pad[0x3e];
    s8 x3e;
    s8 x3f;
    Spot* x40;
};
#endif
#if TARGET_PC
struct RangeState {
    FE10_P32(MapUnit) unit;
    u32 x4;
    u8 pad8[4];
    u8 xc;
    u8 padd[0x13 - 0xd];
    u8 x13;
    u8 x14;
    u8 pad[0x130 - 0x15];
};
#else
struct RangeState {
    MapUnit* unit;
    u32 x4;
    u8 pad8[4];
    u8 xc;
    u8 padd[0x13 - 0xd];
    u8 x13;
    u8 x14;
    u8 pad[0x130 - 0x15];
};
#endif

#if TARGET_PC
class Win {
public:
    u32 x0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void* item() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x34); } /* +0x34 */
    FE10_P32(Effect) x8[2];
    FE10_P32(Effect) x10[2];
};
#else
class Win {
public:
    u32 x0;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void* item(); /* +0x34 */
    Effect* x8[2];
    Effect* x10[2];
};
#endif

struct BState;

extern "C" {
extern RangeState lbl_803CA870;
extern BState lbl_803C8E80;
extern char lbl_80379E9C[0x17];
extern char lbl_804CA088[5];
extern char lbl_80379E90[0xb];
extern char lbl_80379E84[0xb];
void moveLimitViewStart(void);
void pathBuildLanguage(const char* a, const char* b, void* out);
void filePreloadByName(void* p, int n);
Effect* effectNodeCreateByNameOnScreen(const char* name, void* p);
MapUnit* armyUnitRecordFromIndex(Spot* p);
int targetCursorConfirm(Win* self, Ctx* c);
#if TARGET_PC
FE10_PROTO void unitTurnTowardTile(MapUnit* u, int x, int y, int a, int b, p32arg);
FE10_PROTO void unitTurnTowardUnit(MapUnit* a, MapUnit* b, int c, int d, p32arg);
#else
void unitTurnTowardTile(MapUnit* u, int x, int y, int a, int b, int c);
void unitTurnTowardUnit(MapUnit* a, MapUnit* b, int c, int d, int e);
#endif
void battleInitDuelFromTemplates(BState* b, MapUnit* a, MapUnit* d);
void equipFlagsCheckAndSet(BState* b, void* it);
void battleSequenceRunWithVantageRoll(BState* b, int n);

#pragma use_lmw_stmw on
void battleForecastWindowOpen(Win* self, void* a)
{
    u8 buf[0x68];
    int i;
    moveLimitViewStart();
    pathBuildLanguage(lbl_80379E9C, lbl_804CA088, buf);
    filePreloadByName(buf, 0);
    for (i = 0; i < 2; i++) {
        self->x8[i] = effectNodeCreateByNameOnScreen(lbl_80379E90, a);
        self->x8[i]->x30->flags |= 0x1004;
        self->x8[i]->x30->x8 = 0x5a;
        self->x8[i]->x30->xc = 1;
    }
    for (i = 0; i < 2; i++) {
        self->x10[i] = effectNodeCreateByNameOnScreen(lbl_80379E84, a);
        self->x10[i]->x30->flags |= 0x1004;
        self->x10[i]->x30->x8 = 0x5a;
        self->x10[i]->x30->xc = 1;
    }
}
#pragma use_lmw_stmw reset

static inline void setPos(RangeState* s, u8 x, u8 y)
{
    s->x13 = x;
    s->x14 = y;
}

int cursorStoreSelectionUnitOrSquare(Win* self, Ctx* c)
{
    Spot* t = c->x40;
    if (t == 0) return 0x10;
    if (armyUnitRecordFromIndex(t) != 0) return targetCursorConfirm(self, c);
    if (t->x4 != 0) {
        setPos(&lbl_803CA870, t->x0, t->x1);
        lbl_803CA870.x4 = 0;
        return 5;
    }
    return 0;
}

void battleForecastTargetSelect(Win* self, Ctx* c)
{
    Spot* t;
    MapUnit* u;
    u8 k;
    unitTurnTowardTile(lbl_803CA870.unit, c->x3e, c->x3f, 8, 0, 0);
    t = c->x40;
    if (t == 0) return;
    if (armyUnitRecordFromIndex(t) == 0) return;
    unitTurnTowardUnit(armyUnitRecordFromIndex(t), lbl_803CA870.unit, 8, 0, 0);
    u = lbl_803CA870.unit;
    battleInitDuelFromTemplates(&lbl_803C8E80, u, armyUnitRecordFromIndex(t));
    equipFlagsCheckAndSet(&lbl_803C8E80, self->item());
    k = lbl_803CA870.xc;
    switch (k) {
    case 0x15:
    case 0x16:
    case 0x41:
        battleSequenceRunWithVantageRoll(&lbl_803C8E80, k);
        break;
    default:
        battleSequenceRunWithVantageRoll(&lbl_803C8E80, 0xf);
        break;
    }
}
}
