#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct EvX {
    EvProc b;
    f32 f84;   /* 0x84 */
    s16 h88;   /* 0x88 */
    s16 h8A;   /* 0x8A */
} EvX;

typedef struct Seq2 {
    u8 pad[0xB];
    u8 bB;     /* 0x0B */
    u8 bC;     /* 0x0C */
    u8 padD;
    u16 ids[1]; /* 0x0E */
} Seq2;

typedef struct BP2 {
    u8 pad[0x30];
#if TARGET_PC   /* compiled as C++ (host_cxx_c.txt) */
    FE10_P32(Seq2) seq; /* 0x30 */
#else
    Seq2* seq; /* 0x30 */
#endif
    u8 pad34[0x10];
    u8 b44;    /* 0x44 */
} BP2;

typedef struct Gauge {
    u8 pad[0x3C];
#if TARGET_PC
    FE10_P32(void) tex; /* 0x3C */
#else
    void* tex; /* 0x3C */
#endif
    u8 pad40[7];
    u8 b47;    /* 0x47 */
} Gauge;

extern u8 lbl_8036707C[];
extern u8 lbl_803672A0[];
extern s32 lbl_803E7320[];
extern const f32 lbl_804CD9B8;
extern const f32 lbl_804CD9C0;
extern f32 angleBetween(f32, f32, f32, f32);
extern void procBuildRotateSpawn(void*, void*, int, f32);
#if TARGET_PC
extern FE10_PROTO void unitTurnTowardTile(void*, int, int, int, int, void *);
#else
extern void unitTurnTowardTile(void*, int, int, int, int, int);
#endif
extern void* effectSpawnByName(char*, void*);
extern void* effectNodeCreateByName(char*, void*);
extern void effectSetPosition(void*, f32, f32, f32);
extern void* recordListAt(void*, int);
extern void* armyUnitRecordFromIndex(void*);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStartByName(void*, const char*, int, int, const void*);   /* last: Wii address in the low word */
extern FE10_PROTO void unitAnimWaitSpawn(void*, intptr_t, intptr_t, intptr_t);
extern FE10_PROTO void unitFlashReplaceSpawn(void*, int, int, void *);
#else
extern void unitAnimRecordStartByName(void*, char*, int, int, void*);
extern void unitAnimWaitSpawn(void*, int, int, int);
extern void unitFlashReplaceSpawn(void*, int, int, int);
#endif
extern void effectAimAtUnit(void*, void*);
extern void nodeUnblock(void*);
extern Handle* battleFighterSlotAddress(void*, int);
#if TARGET_PC
extern FE10_PROTO void unitTurnTowardUnit(void*, void*, int, int, void *);
#else
extern void unitTurnTowardUnit(void*, void*, int, int, void*);
#endif
extern int battleEventCodeInSetB(Seq2*, int);
extern void unitActionEffectSpawnForSkill(BP2*, int);
extern int battleEventCodeFighterSide(Seq2*, int);
extern int battleEventCodeIsSkill(Seq2*, int);
extern int battleEventCodeHasName(Seq2*, int);
extern void* battleEventNameHandleForId(Seq2*, int);
extern int sceneryMapProcGet(void);
extern void effectNameBannerSpawn(void*, int, int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, void *, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);




#pragma use_lmw_stmw on
#pragma use_lmw_stmw off



static inline void Rect(f32 a, f32 b, f32 c, f32 d, int w, int h) {
    gfxSetQuadRectOffset(a, b, c, d, (f32)w, (f32)h);
}
#if TARGET_PC
static inline void Tex(void* t, int n, int f) { gfxStateLoadSheetTexture(t, (void*)(intptr_t)n, f); }
#else
static inline void Tex(void* t, int n, int f) { gfxStateLoadSheetTexture(t, n, f); }
#endif

typedef struct EvY {
    EvProc b;
    f32 f84;
} EvY;
typedef struct EvZ {
    u8 pad[0x6C];
    s8 x6C, y6C;
    u8 pad6E[0xA];
#if TARGET_PC
    FE10_P32(u8) o; /* 0x78 */
#else
    u8* o;     /* 0x78 */
#endif
    s8 x0, y0, x1, y1; /* 0x7C */
    f32 z0;    /* 0x80 */
    f32 z1;    /* 0x84 */
} EvZ;
extern u8 lbl_803CA870[];
extern u8 lbl_803EC898[];
extern const f32 lbl_804CD928;
extern const f32 lbl_804CD92C;
extern void* sceneryRootGet(void);
extern u8* sceneryFindAtFlagged(void*, int, int, int, int);
extern void procScriptGotoState(void*, int);
extern f32 mapSurfaceHeightAt(void*, f32, f32);
extern void effectRecordPreload(char*);
extern void unitAnimFilesPreloadByName(void*, char*);
extern f32 fn_80313508(Vec*);
extern void effectSetUniformSize(EvCmd*, f32);
extern void effectSetAngleYOrRandom(EvCmd*, f32);
void ballistaArrowTrailColourSet(EvCmd*);
void ballistaArrowFly(EvCmd*);



#pragma pool_strings on
void pool_72a0() {
    const char* volatile s;
    s = "SFX_BMP_DAMAGE_DOOR_FINISH1"; /* 0x0 */
    s = "SFX_BMP_DAMAGE_DOOR1"; /* 0x1c */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x31 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x48 */
    s = "SFX_BMP_DAMAGE_UP1"; /* 0x5f */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x72 */
    s = "SFX_BMP_DAMAGE_SPECIAL2"; /* 0x87 */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x9f */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0xb7 */
    s = "\x8d""\\\x82""\xa6"""; /* 0xca */
    s = "SFX_BMP_MISS1"; /* 0xcf */
    s = "\x89""\x9c""\x8b""`\x82""P"; /* 0xdd */
    s = "\x89""\x9c""\x8b""`\x82""Q"; /* 0xe4 */
    s = "\x89""\x9c""\x8b""`\x82""R"; /* 0xeb */
    s = "\x89""\x9c""\x8b""`\x82""S"; /* 0xf2 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0xf9 */
    s = "\x8f""\xe3""\x8d""U\x8c""\x82""\x82""P"; /* 0x100 */
    s = "\x89""\xba""\x8d""U\x8c""\x82""\x82""P"; /* 0x109 */
    s = "\x8d""U\x8c""\x82""\x82""P"; /* 0x112 */
    s = "\x8f""\xe3""\x96""\x82""\x96""@\x82""P"; /* 0x119 */
    s = "\x89""\xba""\x96""\x82""\x96""@\x82""P"; /* 0x122 */
    s = "\x96""\x82""\x96""@\x82""P"; /* 0x12b */
    s = "\x83""K\x81""[\x83""h"; /* 0x132 */
    s = "\x92""e\x82""\xa9""\x82""\xea""\x82""P"; /* 0x139 */
    s = "\x92""e\x82""\xa9""\x82""\xea""\x82""Q"; /* 0x142 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x14b */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x154 */
    s = "magic"; /* 0x159 */
    s = ""; /* 0x15f */
}

#pragma use_lmw_stmw on
void battleSeqFightersFaceAndGuard(BP2* p) {
    void* a = HandleActor(battleFighterSlotAddress(p->seq, 0));
    void* b = HandleActor(battleFighterSlotAddress(p->seq, 1));
    void* c = HandleActor(battleFighterSlotAddress(p->seq, 2));
    unitAnimRecordStartByName(a, "\x8d""\\\x82""\xa6""", 0x10, 0, p);
    if (b) {
        unitTurnTowardUnit(a, b, 0x18, 0, p);
        unitTurnTowardUnit(b, a, 0x18, 0, p);
        unitAnimRecordStartByName(b, "\x8d""\\\x82""\xa6""", 0x10, 0, p);
        if (c) {
            unitTurnTowardUnit(c, b, 0x18, 0, p);
            unitAnimRecordStartByName(c, "\x8d""\\\x82""\xa6""", 0x10, 0, p);
        }
    }
}

