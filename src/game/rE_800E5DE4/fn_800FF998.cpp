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
    s16 h36;        /* 0x36 */
    s16 h38;        /* 0x38 */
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
    s16 h36;        /* 0x36 */
    s16 h38;        /* 0x38 */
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

static inline MapUnit* UnitAt(s8 x, s8 y) {
    u8 id = lbl_803EC898.g0[x + y * 0x40];
    return id ? (MapUnit*)(lbl_804CB810 + (id - 1) * 0x3F0) : 0;
}



static inline void* Fx(u8* cls, MapUnit* u, void* parent) {
    Probe s;
    Mv* q;
    s.a = u;
    nodeTableFirstResultForScript(cls, unitProcNodeSameUnitDestroy, &s);
    if (parent == 0) parent = (void*)3;
    q = (Mv*)procCreate(cls, parent);
    q->unit = u;
    return q;
}






static inline int DirAngle(int c) {
    int n;
    switch (c) {
    case 4: n = 0; break;
    case 6: n = 0x2D; break;
    case 2: n = 0x5A; break;
    case 10: n = 0x87; break;
    case 8: n = 0xB4; break;
    case 9: n = 0xE1; break;
    case 1: n = 0x10E; break;
    case 5: n = 0x13B; break;
    default: n = 0; break;
    }
    return n;
}


static inline BOOL G12() { return lbl_804CB830 == 1 || lbl_804CB830 == 2; }



static inline P46B0* Step(MapUnit* u, int c, int fast, void* parent) {
    P46B0* q = (P46B0*)procChildSpawnByPriority(lbl_803855CC, parent);
    CharDesc* d = unitAnimRecordForUnit(u);
    q->u = u;
    q->b = c;
    q->c = fast;
    q->h = d->sub->b14 * 10;
    if (fast) q->h = 0x42;
    return q;
}


static inline void PA(MapUnit* u, char* name) {
    unitAnimRecordStart(u, animModeIndexByName(name), 4, 0x20, 0);
}




#if TARGET_PC
typedef struct CD2 { u8 pad0[0xC]; FE10_BP32(void) vC; u8 b10; } CD2;
#else
typedef struct CD2 { u8 pad0[0xC]; void* vC; u8 b10; } CD2;
#endif
#if TARGET_PC
typedef struct CD1 { u8 pad0[0x10]; FE10_BP32(CD2) v10; } CD1;
#else
typedef struct CD1 { u8 pad0[0x10]; CD2* v10; } CD1;
#endif
extern CD1* unitCurrentAnimRecord(MapUnit*);
#if TARGET_PC
extern FE10_PROTO s32 soundSfxStartWithArgAndLevels(void*, const void*, f32, f32);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80254F28(a0, a1, a2, a3) soundSfxStartWithArgAndLevels(a0, FE10_ADDR(a1), a2, a3)  /* FE10_PROTO */
#else
extern s32 soundSfxStartWithArgAndLevels(void*, Vec, f32, f32);
#endif
extern Ev* soundSfxSlotGet(s8);
extern double fn_80295CF0(double);

static inline BOOL CanFoot(Mv* p) {
    CD1* d = unitCurrentAnimRecord(p->unit);
    if (d == 0) return 0;
    if ((d->v10->b10 & 8) == 0) return 0;
    return animModeIndexByName((char*)lbl_80367D50 + 5) == p->f3A;
}
static inline void MkVec(Vec* o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}


extern s8 scriptUnitWalkAnimGet(void);
extern s8 scriptUnitWaitAnimGet(void);
extern s16 scriptUnitWalkTimeGet(void);
extern s16 scriptUnitWalkSpeedGet(void);
extern int unitAnimRecordHasSlot(MapUnit*, int);
extern s8 unitAnimLowHpModeCheck(MapUnit*);
extern u8* heapAllocFileCacheMode(int, char*, int);
extern void unitModelSetAlpha(MapUnit*, int);
extern void unitMapPositionRefresh(MapUnit*);
extern void unitAnimModeApply(MapUnit*, int);
extern int unitIsHiddenInFog(MapUnit*);
extern void unitModelSetAnimSpeed(MapUnit*, f32);
extern void gameHeapFree(u8*);




typedef struct Node { s32 i; f32 z; f32 h; } Node;
typedef struct T2 { u8 pad[7]; u8 b7; } T2;
#if TARGET_PC
typedef struct T1 { u8 pad[8]; FE10_BP32(T2) v8; } T1;
#else
typedef struct T1 { u8 pad[8]; T2* v8; } T1;
#endif
extern int mapRouteLength(u8*);
extern T1* mapCellTerrainRecord(void*, int, int);
extern f32 mapHeightAt(void*, f32, f32);
extern f32 mapSurfaceHeightAt(void*, f32, f32);
extern f32 lerpFloat(f32, f32, f32, f32);

static inline int DX(int c) {
    switch (c) {
    case 1: return -1;
    case 2: return 1;
    }
    return 0;
}
static inline int DY(int c) {
    switch (c) {
    case 4: return 1;
    case 8: return -1;
    }
    return 0;
}
static inline void Flip(Mv* p) {
    int r;
    switch (p->b56) {
    case 1: r = 2; break;
    case 2: r = 1; break;
    case 4: r = 8; break;
    case 8: r = 4; break;
    default: r = 0x40; break;
    }
    p->b56 = r;
}

static inline void Tail(Mv* p) {
    if ((p->h52 & 0x400) == 0 && !CanFoot(p)) {
        int dx, dy;
        u8* q;
        int x, y;
        char* b;
        y = (s8)p->b43;
        x = (s8)p->b42;
        b = (char*)lbl_80367D50;
        q = p->path;
        for (; *q != 0x40; q++) {
            int c = *q;
            dx = DX(c);
            dy = DY(c);
            if (mapCellTerrainRecord(&lbl_803EC898, (s8)(x + dx), (s8)(y + dy))->v8->b7 & 8) {
                f32 z = mapHeightAt(&lbl_803EC898, (f32)x, (f32)y);
                if (mapHeightAt(&lbl_803EC898, (f32)(x + dx * 2), (f32)(y + dy * 2)) < z) {
                    p->f3C = animModeIndexByName(b + 0xB);
                } else {
                    p->f3D = animModeIndexByName(b + 0x10);
                }
            }
            x += dx;
            y += dy;
        }
    }
}



static inline void SetV(f32* o, s8 x, s8 y, f32 k){ o[0]=(f32)x; o[1]=(f32)y; o[2]=k; }
void muWalkProcSetup(Mv* p, MapUnit* u, int fl) {
    {
        char* s = (char*)lbl_80367D50;
        p->unit = u;
        p->h52 = fl;
        p->h3E = -1;
        p->h40 = -1;
        p->f3B = -1;
        p->f3A = -1;
        p->f3C = animModeIndexByName(s + 5);
        p->f3D = animModeIndexByName(s + 5);
    }
    if (fl & 0x80) {
        p->f3A = scriptUnitWalkAnimGet();
        p->f3B = scriptUnitWaitAnimGet();
        p->h3E = scriptUnitWalkTimeGet();
        p->h40 = scriptUnitWalkSpeedGet();
    }
    if (p->f3A < 0 || !unitAnimRecordHasSlot(u, p->f3A)) {
        p->f3A = animModeIndexByName((char*)lbl_80367D50 + 5);
    }
    if (p->f3B < 0 || !unitAnimRecordHasSlot(u, p->f3B)) {
        p->f3B = unitAnimLowHpModeCheck(u);
    }
    if (p->h3E < 0) {
        u16 t = unitAnimRecordForUnit(u)->sub->b14 * 10;
        p->h3E = t;
        if ((int)u->unkC6 > 0) {
            p->h3E = (s16)t * 100 / u->unkC6;
        }
    }
    {
        char* s = (char*)lbl_80367D50;
        p->path = heapAllocFileCacheMode(-0x100, s + 0xA, 0);
        p->b55 = 0;
        p->b56 = 0x40;
        *(s8*)&p->b57 = -1;
        p->v58 = 0;
        p->v90 = heapAllocFileCacheMode(-0xC00, s + 0xA, 0);
    }
    if (fl & 0x10) {
        unitModelSetAlpha(u, 0);
        u->flags2 |= 0x2000000000ULL;
    }
    if (fl & 0x20) {
        u->flags2 |= 0x4000000000ULL;
    }
    {
        u8 x = (int)u->x;
        u8 y;
        p->b42 = x;
        p->b44 = x;
        y = (int)u->y;
        p->b43 = y;
        p->b45 = y;
SetV(&p->f5C[0],x,y,0.0f); SetV(&p->f5C[3],x,y,0.0f); SetV(&p->f5C[6],x,y,0.0f); SetV(&p->f5C[9],x,y,0.0f);    }
    u->flags |= 0x4000;
}

}
