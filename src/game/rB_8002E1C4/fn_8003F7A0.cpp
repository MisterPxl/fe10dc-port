#include "game/names.h"
extern "C" {
#include "game/rB_8002E1C4/statefn.h"
}

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 buttons() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual u32 buttons(); /* +0x48 */
};
#endif

struct GameState {
    u32 x0;
    u8 pad4[0x11 - 4];
    u8 x11;
    u8 pad12[0x934 - 0x12];
    f32 x934; /* cursor x */
    f32 x938; /* cursor y */
};
struct MapState {
    u8 pad[0xd];
    u8 grid[64 * 64];
    u8 pad100d[0xd18e - 0x100d];
    u16 xd18e[64 * 64];
};

#if TARGET_PC
struct ChapterFlags {
    u32 x0_rest : 22;
    u32 x0_8 : 2;
    u32 x0_0 : 8;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct ChapterFlags {
    u32 x0_0 : 8;
    u32 x0_8 : 2;
    u32 x0_rest : 22;
};
#endif


struct BState {
    u8 pad[0x448];
    s16 x448;
    u8 pad44a[0x8ea - 0x44a];
    s16 x8ea;
};

extern "C" {
extern Pad* lbl_804CB5B8;
extern GameState lbl_803CAB38;
extern MapState lbl_803EC898;
extern u8 lbl_804CB728;
extern u8* lbl_804CB810;
void soundSfxStart(const char* name, f32 v);  /* play sound */
void procScriptGotoState(void* proc, int n);

static inline u16 tileD18E(s8 x, s8 y)
{
    return lbl_803EC898.xd18e[x + (y << 6)];
}

void ballistaTargetConfirm(void* a)
{
    u32 k = lbl_804CB5B8->buttons();
    if ((k & 0x400) && tileD18E(lbl_803CAB38.x934, lbl_803CAB38.x938) != 0) {
        soundSfxStart(lbl_803615A8 + 0xb, 0.0f);
        lbl_804CB728 = 5;
        procScriptGotoState(a, 0x63);
    } else if (k & 0x800) {
        soundSfxStart(lbl_803615A8 + 0x58, 0.0f);
        lbl_804CB728 = 9;
        procScriptGotoState(a, 0x63);
    }
}

#if TARGET_PC
FE10_PROTO void ballistaTargetScan(MapUnit* u, p32arg);
#else
void ballistaTargetScan(MapUnit* u, int n);
#endif
void* recordListAt(void* layer, int n);
void* armyUnitRecordFromIndex(void* cell);
void mapCursorSetTile(GameState* g, void* u);
void pathBuildLanguage(const char* a, const char* b, void* out);
void filePreloadByName(void* p, int n);
extern int lbl_803E7320[];

void reachScanShowFirst(void)
{
    u8 buf[0x68];
    ballistaTargetScan(lbl_803CA870.unit, 0);
    if (lbl_803E7320[0] == 0) return;
    void* c = recordListAt(lbl_803E7320, 0);
    mapCursorSetTile(&lbl_803CAB38, armyUnitRecordFromIndex(c));
    pathBuildLanguage(lbl_803615A8 + 0x2f, lbl_803615A8 + 0x46, buf);
    filePreloadByName(buf, 0);
}

static inline u8* GetUnit(u8 id)
{
    if (id != 0) {
        return lbl_804CB810 + (id - 1) * 0x3f0;
    }
    return 0;
}

typedef struct ItemTmp { u8 pad[0x28]; } ItemTmp;
void itemSlotClearReturnSelf(ItemTmp* p);
void itemSlotDtor(ItemTmp* p, int n);
void itemSlotInitByName(ItemTmp* p, const char* name);
int armyRelationById(u8 a, u8 b);
extern BState lbl_803C8E80;
void battleInitDuelFromTemplates(BState* b, MapUnit* a, u8* d);
void equipFlagsCheckAndSet(BState* b, ItemTmp* it);
void battleSequenceRunWithVantageRoll(BState* b, int n);
ChapterFlags* gameDataSettingsPtr(GameState* g);
void battleForecastWindowDraw(void* p, u8* u, int a, int b, int c);
extern u8 lbl_803CA7C0[];

void battleForecastShowAtCursor(void)
{
    u8* u;
    s8 x = lbl_803CAB38.x934;
    s8 y = lbl_803CAB38.x938;
    int idx = x + (y << 6);
    if (lbl_803EC898.xd18e[idx] == 0) return;
    u = GetUnit(lbl_803EC898.grid[idx]);
    if (u == 0) return;
#if TARGET_PC   /* 32-bit team slot */
    if ((u8)armyRelationById(((u8*)fe10_p32(*(u32*)(u + 0xf4)))[8], lbl_803CAB38.x11) != 1) return;
#else
    if ((u8)armyRelationById(((u8*)*(void**)(u + 0xf4))[8], lbl_803CAB38.x11) != 1) return;
#endif
    {
        ItemTmp it;
        itemSlotClearReturnSelf(&it);
        itemSlotInitByName(&it, lbl_803615A8 + 0x68);
        battleInitDuelFromTemplates(&lbl_803C8E80, lbl_803CA870.unit, u);
        equipFlagsCheckAndSet(&lbl_803C8E80, &it);
        battleSequenceRunWithVantageRoll(&lbl_803C8E80, 0xf);
        if (gameDataSettingsPtr(&lbl_803CAB38)->x0_8 == 0) {
            if (lbl_803C8E80.x448 <= lbl_803C8E80.x8ea)
                lbl_803C8E80.x8ea = lbl_803C8E80.x448 - 1;
        }
        battleForecastWindowDraw(lbl_803CA7C0, u, 0, 0, 0xff);
        itemSlotDtor(&it, -1);
    }
}

void moveLimitViewStart(void);
void spriteCreateActive(void* a, void* b);
extern u8 lbl_80379760[];
extern s8 lbl_804CB2A0;
#if TARGET_PC
typedef struct StateObj18 { u32 x0; FE10_P32(void) desc; u8 pad[0x10]; } StateObj18;
#else
typedef struct StateObj18 { u32 x0; void* desc; u8 pad[0x10]; } StateObj18;
#endif
extern StateObj18 lbl_803CA828;
extern u8 lbl_80379850[];

void actionEnterBallistaTargets(void* a)
{
    if (((u8*)&lbl_803CA870)[0xc] == 0x32) {
        moveLimitViewStart();
        spriteCreateActive(lbl_80379760, a);
    } else {
        ballistaTargetScan(lbl_803CA870.unit, 0);
        if (!lbl_804CB2A0) INIT_GC(lbl_804CB2A0, lbl_803CA828, lbl_80379850);
        cursorProcSpawn(&lbl_803CA828, a);
    }
}

void* itemRecordByName(const char* name);
void weaponRangeUnitsVisit(MapUnit* u, void* t);
extern s8 lbl_804CB2A1;
extern StateObj18 lbl_803CA840;
extern u8 lbl_80379818[];

void actionEnterFlutterRangeUnits(void* a)
{
    MapUnit* u = lbl_803CA870.unit;
    weaponRangeUnitsVisit(u, itemRecordByName(lbl_803615A8 + 0x73));
    if (!lbl_804CB2A1) INIT_GC(lbl_804CB2A1, lbl_803CA840, lbl_80379818);
    cursorProcSpawn(&lbl_803CA840, a);
}

void reachScanFromCell(MapUnit* u, int n);
extern u8 lbl_80383AF0[];

#define SIMPLE_FN(name, guard, obj, n) \
    extern s8 guard; \
    extern StateObj obj; \
    void name(void* a) \
    { \
        reachScanFromCell(lbl_803CA870.unit, n); \
        if (!guard) { \
            obj.desc = lbl_80383AF0; \
            guard = 1; \
        } \
        cursorProcSpawn(&obj, a); \
    }

SIMPLE_FN(actionEnterBarrierReachScan, lbl_804CB2A2, lbl_804CB2A8, 0xc)
SIMPLE_FN(actionEnterFreyrBombSquares, lbl_804CB2B0, lbl_804CB2B8, 0xd)
}
