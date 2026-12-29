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
    FE10_P32(u8) o; /* 0x78: a host pointer moved the fields below to 0x80.. (EvProc.unk7C reads them) */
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
void pool_707c() {
    const char* volatile s;
    s = "\x8f""\xf1"""; /* 0x0 */
    s = "SFX_BMP_MISS1"; /* 0x3 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x11 */
    s = "EID_HEALINGHAND"; /* 0x1a */
    s = "r_hand"; /* 0x2a */
    s = "EID_HEALINGHAND_HEAL"; /* 0x31 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0x46 */
    s = "EID_CHANT"; /* 0x4d */
    s = "EID_BLISS"; /* 0x57 */
    s = "EID_SORROW"; /* 0x61 */
    s = "EID_BRAVE"; /* 0x6c */
    s = "EID_HEAL"; /* 0x76 */
    s = "EID_BOON"; /* 0x7f */
    s = "EID_BLESSING"; /* 0x88 */
    s = "EID_CHANT_H"; /* 0x95 */
    s = "EID_BLISS_H"; /* 0xa1 */
    s = "EID_SORROW_H"; /* 0xad */
    s = "EID_BRAVE_H"; /* 0xba */
    s = "EID_HEAL_H"; /* 0xc6 */
    s = "EID_BLESSING_HEAL"; /* 0xd1 */
    s = "EID_BOON_CURE"; /* 0xe3 */
    s = "EID_EVILEYE_STONE"; /* 0xf1 */
    s = "EID_EVILEYE"; /* 0x103 */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0x10f */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x122 */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x139 */
    s = "EID_CURE"; /* 0x14e */
    s = "EID_POISON_H"; /* 0x157 */
    s = "EID_ATTK1"; /* 0x164 */
    s = "EID_LAVA01"; /* 0x16e */
    s = "EID_LAVA02"; /* 0x179 */
    s = "EID_STATE_RECOVER"; /* 0x184 */
    s = "EID_SHOOTER"; /* 0x196 */
    s = "\x8d""\\\x82""\xa6"""; /* 0x1a2 */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x1a7 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x1ac */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x1c3 */
    s = "SFX_BMP_ROCK_BREAK2"; /* 0x1db */
    s = "EID_ONAGER"; /* 0x1ef */
    s = "EID_ONAGERSTONES"; /* 0x1fa */
    s = ""; /* 0x20b */
}

void onagerSceneStart(EvZ* p) {
    char* s;
    int i;
    u8* c = lbl_803CA870;
    u8* o;
    p->x6C = c[0x11];
    p->y6C = c[0x12];
    p->o = o = sceneryFindAtFlagged(sceneryRootGet(), p->x6C, p->y6C, 0x8000, 0);
    if (o == 0) {
        procScriptGotoState(p, 0x63);
        return;
    }
    p->x0 = o[1];
    p->y0 = o[2];
    p->x1 = c[0x13];
    p->y1 = c[0x14];
    p->z0 = mapSurfaceHeightAt(lbl_803EC898, (f32)p->x0, (f32)p->y0);
    p->z1 = mapSurfaceHeightAt(lbl_803EC898, (f32)p->x1, (f32)p->y1);
    {
        effectRecordPreload("EID_ONAGER");
        effectRecordPreload("EID_ONAGERSTONES");
        effectRecordPreload("EID_ATTK1");
        for (i = 0; i < lbl_803E7320[0]; i++) {
            void* x = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i));
            if (x) {
                unitAnimFilesPreloadByName(x, "\x83""_\x83""\x81""\x81""[\x83""W");
            }
        }
    }
}

#pragma use_lmw_stmw off
void stoneSceneEffectUpdate(EvX* p) {
    if (p->h88 >= p->h8A - 4) {
        void* c = effectSpawnByName("EID_ONAGERSTONES", p);
        if (c) {
            effectSetPosition(c, 0.5f + (f32)p->b.unk7E, 0.5f + (f32)p->b.unk7F, p->f84);
        }
        {
            int i;
            for (i = 0; i < lbl_803E7320[0]; i++) {
                void* x = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, i));
                if (x) {
                    unitAnimRecordStartByName(x, "\x83""_\x83""\x81""\x81""[\x83""W", 8, 0, 0);
                    unitAnimWaitSpawn(x, -1, 0x10, 0);
                    unitFlashReplaceSpawn(x, 1, 2, 0);
                    c = effectNodeCreateByName("EID_ATTK1", p);
                    if (c) {
                        effectAimAtUnit(c, x);
                    }
                }
            }
        }
        nodeUnblock(p);
    }
}

