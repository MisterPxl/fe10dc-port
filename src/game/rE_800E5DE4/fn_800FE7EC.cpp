#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

/* Map-unit movement process (guessed): walks a MapUnit along a path string of
 * direction bytes at +0x8C, 800FD7F0..800FFFDC. */
#if TARGET_PC
typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif

#if TARGET_PC   /* process (Proc pool): Wii layout, pointers in 32-bit slots */
typedef struct Mv {
    u8 pad0[0x18];
    FE10_P32(void) v18;      /* 0x18 */
    u8 pad1C[0x14];
    FE10_P32(MapUnit) unit;  /* 0x30 */
    u16 h34;        /* 0x34 */
    u16 h36;        /* 0x36 */
    u16 h38;        /* 0x38 */
    s8 f3A;         /* 0x3A */
    s8 f3B;         /* 0x3B */
    s8 f3C;         /* 0x3C */
    s8 f3D;         /* 0x3D */
    s16 h3E;        /* 0x3E */
    s16 h40;        /* 0x40 */
    u8 b42, b43;    /* 0x42 */
    union { struct { u8 b44, b45; }; struct { s8 s44, s45; }; }; /* 0x44 */
    u8 b46, b47;    /* 0x46 */
    u8 pad48[8];
    u8 b50, b51;    /* 0x50 */
    u16 h52;        /* 0x52 */
    u8 b54, b55, b56; /* 0x54 */
    u8 b57;         /* 0x57 */
    FE10_P32(void) v58;      /* 0x58 */
    f32 f5C[12];    /* 0x5C */
    FE10_P32(u8) path;       /* 0x8C */
    FE10_P32(u8) v90;        /* 0x90 */
} Mv;
static_assert(__builtin_offsetof(Mv, path) == 0x8C, "Mv");
#else
typedef struct Mv {
    u8 pad0[0x18];
    void* v18;      /* 0x18 */
    u8 pad1C[0x14];
    MapUnit* unit;  /* 0x30 */
    u16 h34;        /* 0x34 */
    u16 h36;        /* 0x36 */
    u16 h38;        /* 0x38 */
    s8 f3A;         /* 0x3A */
    s8 f3B;         /* 0x3B */
    s8 f3C;         /* 0x3C */
    s8 f3D;         /* 0x3D */
    s16 h3E;        /* 0x3E */
    s16 h40;        /* 0x40 */
    u8 b42, b43;    /* 0x42 */
    union { struct { u8 b44, b45; }; struct { s8 s44, s45; }; }; /* 0x44 */
    u8 b46, b47;    /* 0x46 */
    u8 pad48[8];
    u8 b50, b51;    /* 0x50 */
    u16 h52;        /* 0x52 */
    u8 b54, b55, b56; /* 0x54 */
    u8 b57;         /* 0x57 */
    void* v58;      /* 0x58 */
    f32 f5C[12];    /* 0x5C */
    u8* path;       /* 0x8C */
    u8* v90;        /* 0x90 */
} Mv;
#endif

#if TARGET_PC
typedef struct Spawn {
    u8 pad[0x30];
    FE10_P32(MapUnit) u;   /* 0x30 */
    u8 pad34[4];
    s32 dur;      /* 0x38 */
    f32 f;        /* 0x3C */
    u8 pad40[0x2C];
    u8 flag;      /* 0x6C */
} Spawn;
#else
typedef struct Spawn {
    u8 pad[0x30];
    MapUnit* u;   /* 0x30 */
    u8 pad34[4];
    s32 dur;      /* 0x38 */
    f32 f;        /* 0x3C */
    u8 pad40[0x2C];
    u8 flag;      /* 0x6C */
} Spawn;
#endif

#if TARGET_PC
typedef struct Opt { u8 pad[4]; u32 rest : 24; u32 mode : 2; u32 hi : 6; } Opt;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Opt { u8 pad[4]; u32 hi : 6; u32 mode : 2; u32 rest : 24; } Opt;
#endif

#if TARGET_PC
class Ev {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void Stop() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v7(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
    FE10_P32(void) vC_pad[2];
    FE10_P32(void) vC;
};
#else
class Ev {
public:
    virtual void v0();
    virtual void Stop();
    virtual int v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int);
    void* vC_pad[2];
    void* vC;
};
#endif
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 Held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
};
#else
class Pad {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual u32 Held();
};
#endif

typedef struct CharFlags { u8 pad0[0x14]; u8 b14; } CharFlags;
#if TARGET_PC
typedef struct CharDesc { u8 pad0[0x10]; FE10_BP32(CharFlags) sub; } CharDesc;
#else
typedef struct CharDesc { u8 pad0[0x10]; CharFlags* sub; } CharDesc;
#endif
#if TARGET_PC
typedef struct P46B0 { u8 pad[0x30]; FE10_P32(MapUnit) u; u16 b; u8 pad36[0x32]; s16 h; u8 pad6A[2]; u8 c; } P46B0;
#else
typedef struct P46B0 { u8 pad[0x30]; MapUnit* u; u16 b; u8 pad36[0x32]; s16 h; u8 pad6A[2]; u8 c; } P46B0;
#endif

extern "C" {
typedef struct MapData { u8 pad[0xD]; u8 g0[0x2000]; u8 g1[0x1000]; } MapData;
extern MapData lbl_803EC898;
extern const f32 lbl_804CDB4C;
extern u8 lbl_803CAB38[];
extern u8 lbl_80385090[];
extern u8 lbl_803850B0[];
extern u8 lbl_803851F0[];
extern u8 lbl_803855CC[];
extern u8 lbl_80367D50[];
extern u8* lbl_804CB810;
extern u8 lbl_804CB830;
extern Pad* lbl_804CB5B8;
extern int unitIsOffItsSquare(MapUnit*);
extern void cursorMoveToUnit(MapUnit*, int);
extern Opt* gameDataSettingsPtr(void*);
extern int unitFigureIsShown(MapUnit*);
extern void* procChildSpawnByPriority(void*, void*);
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
extern void* procCreate(void*, void*);
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void unitAnimFilesPreload(MapUnit*, int);
extern int unitAnimFilesReady(MapUnit*, int);
extern void procScriptGotoState(void*, int);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, int, int, int, p32arg);
extern FE10_PROTO void unitTurnAnimStart(MapUnit*, int, p32arg, f32, void*);
#else
extern void unitAnimRecordStart(MapUnit*, int, int, int, int);
extern void unitTurnAnimStart(MapUnit*, int, int, f32, void*);
#endif
extern void muWalkFootstepSound(Mv*, Vec*);
extern int animModeIndexByName(char*);
extern void mapCameraTargetSet(u8*, f32, f32);
extern CharDesc* unitAnimRecordForUnit(MapUnit*);

typedef struct T2 { u8 pad[7]; u8 b7; } T2;
#if TARGET_PC
typedef struct T1 { u8 pad[8]; FE10_BP32(T2) v8; } T1;
#else
typedef struct T1 { u8 pad[8]; T2* v8; } T1;
#endif
typedef struct CF1 { u8 pad[0x10]; u8 b10; } CF1;
#if TARGET_PC
typedef struct CD1 { u8 pad[0x10]; FE10_BP32(CF1) v10; } CD1;
#else
typedef struct CD1 { u8 pad[0x10]; CF1* v10; } CD1;
#endif
typedef struct E12 { f32 a; f32 f4; f32 b; } E12;
extern f32 muCornerAngle(int, int);
extern int muWalkNudgeUnitAhead(Mv*, int, int, f32);
extern CD1* unitCurrentAnimRecord(MapUnit*);
extern f32 mapSurfaceHeightAt(void*, f32, f32);
extern f32 mapHeightAt(void*, f32, f32);
#if TARGET_PC
extern FE10_PROTO void sceneryDamageAtTile(int, int, p32arg);
#else
extern void sceneryDamageAtTile(int, int, int);
#endif
extern T1* mapCellTerrainRecord(void*, int, int);
extern void unitModelSetAlpha(MapUnit*, int);
static inline BOOL Fast(Mv* p) {
    if ((p->h52 & 0x80) == 0) {
        switch (FE10_GAMESPEED(gameDataSettingsPtr(lbl_803CAB38)->mode)) {
        case 1:
            if (lbl_804CB5B8->Held() & 0xFFF0) return 1;
            break;
        case 2:
            return 1;
        }
    }
    return 0;
}
static inline BOOL CanFoot(Mv* p) {
    CD1* d = unitCurrentAnimRecord(p->unit);
    if (d == 0) return 0;
    if ((d->v10->b10 & 8) == 0) return 0;
    return animModeIndexByName((char*)lbl_80367D50 + 5) == p->f3A;
}

struct Ev2 { virtual void v0(); virtual void v1(); virtual int v2(); };
#if TARGET_PC
class Ev3 { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } int v2() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v19() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v21() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v22() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v23() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v25() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v26() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v27() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v29() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v31() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v32() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v33() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v35() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); } void v36() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); } void v37() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); } void v39() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8); } void v41() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xAC); } void Set(const Vec& a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xB0, &a0); }  /* reference: the address (EABI) */
    FE10_P32(void) p4; FE10_P32(void) p8; FE10_P32(void) vC;
};
#else
class Ev3 { public:
    virtual void v0(); virtual void v1(); virtual int v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void Set(const Vec&);
    void* p4; void* p8; void* vC;
};
#endif
struct V : Vec { V(const Vec& o) { x = o.x; y = o.y; z = o.z; } };
extern Ev3* soundSfxSlotGet(int);
extern void unitModelSetAnimSpeed(MapUnit*, f32);
extern void nodeUnblock(void*);
extern void splineTangentsBalance(Vec*, Vec*, Vec*, Vec*);
extern f32 splineCatmullRomFloat(f32, f32, f32, f32, f32);
extern f32 lerpFloat(f32, f32, f32, f32);
extern f32 angleBetween(f32, f32, f32, f32);
extern void fn_80312654(f32 (*)[4], int, f32);
extern void fn_80312DB4(f32 (*)[4], Vec*, Vec*);
#define F48 f5C[-5]
#define F4C f5C[-4]
#define CPY(n) *(Vec*)&a[n] = *(Vec*)&p->f5C[(n)*3];
#define S8(f) (*(s8*)&(f))
typedef struct W2 { u32 a, b; } W2; typedef struct WA { W2 ab; u32 c; } WA;
struct W : Vec { W(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
#define Mk(a, b, c) W(a, b, c)
void procMuWalkUpdate(Mv* p) {
/*P*/
    int st;
    int dur;
/*E*/
    f32 sp = 1.0f;
    st = 1;
    dur = p->h34;
    if (Fast(p)) {
        st = dur / 4;
        sp *= 2.0f;
    }
    if (p->h40 >= 0) sp *= p->h40 / 100.0f;
    if (p->h52 & 0x800) sp *= -1.0f;
    unitModelSetAnimSpeed(p->unit, sp);
    if (CanFoot(p)) {
        f32 f = 1.5f * (f32)__fabs(p->F4C - p->F48);
        if (f < 1.0f) f = 1.0f;
        dur = dur * f;
    }
    p->h38 += st;
    if ((u16)p->h38 >= dur) {
        p->h38 = dur;
        p->b54 += 1;
        nodeUnblock(p);
    }
    {
        Vec k[4] = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};
        *(WA*)&k[0] = *(WA*)&((Vec*)p->f5C)[0];
        *(WA*)&k[1] = *(WA*)&((Vec*)p->f5C)[1];
        *(WA*)&k[2] = *(WA*)&((Vec*)p->f5C)[2];
        *(WA*)&k[3] = *(WA*)&((Vec*)p->f5C)[3];
        splineTangentsBalance(&k[0], &k[1], &k[2], &k[3]);
        f32 t = (f32)(u16)p->h38 / dur;
        f32 x = 0.5f + splineCatmullRomFloat(k[0].x, k[1].x, k[2].x, k[3].x, t);
        f32 y = 0.5f + splineCatmullRomFloat(k[0].y, k[1].y, k[2].y, k[3].y, t);
        f32 z = lerpFloat(p->F48, p->F4C, 1.0f, t);
        {
            MapUnit* u = p->unit;
            u->x = x;
            u->y = y;
            u->z = z;
        }
        if (!(p->h52 & 0x100)) {
            f32 x2 = 0.5f + splineCatmullRomFloat(k[0].x, k[1].x, k[2].x, k[3].x, 0.01f + t);
            f32 y2 = 0.5f + splineCatmullRomFloat(k[0].y, k[1].y, k[2].y, k[3].y, 0.01f + t);
            f32 r = angleBetween(x, y, x2, y2);
            if (p->h52 & 0x800) r += 180.0f;
            unitTurnAnimStart(p->unit, 8, 0, r, 0);
        }
        if (p->h52 & 0x40) {
            u8* g = lbl_803CAB38;
            *(f32*)(g + 0x934) = x;
            *(f32*)(g + 0x938) = y;
            mapCameraTargetSet(g, x, y);
            *(f32*)(g + 0x944) = x;
            *(f32*)(g + 0x948) = y;
        }
        unitModelSetAlpha(p->unit, lerpFloat(p->b50, p->b51, dur, p->h38));
        {
            Vec q = Mk(x, y, z);
            if (S8(p->b57) >= 0 && p->v58) {
                Ev3* e = soundSfxSlotGet(S8(p->b57));
                if (e && e->v2()) {
                    if (p->v58 != e->vC) {
                        p->v58 = 0;
                        S8(p->b57) = -1;
                    } else {
                        e->Set(V(q));
                    }
                }
            }
        }
    }
}
}
