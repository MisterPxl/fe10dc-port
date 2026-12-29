#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
typedef struct Vec2f { f32 x, y; } Vec2f;
struct KBase { u8 pad[0x44]; };
#if TARGET_PC
class KVt : public KBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void Play(void* a0, void* a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    void Play2(void* a0, void* a1, int a2, int a3, int a4, int a5) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0, a1, a2, a3, a4, a5); }
};
#else
class KVt : public KBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Play(void*, void*, int);
    virtual void Play2(void*, void*, int, int, int, int);
};
#endif
typedef struct OptB { u8 pad[0x11]; u8 b11; } OptB;
#if TARGET_PC
typedef struct UProcM { u8 pad[0x30]; FE10_P32(MapUnit) u; } UProcM;
#else
typedef struct UProcM { u8 pad[0x30]; MapUnit* u; } UProcM;
#endif
#if TARGET_PC
typedef struct CD2 { u8 pad0[4]; FE10_P32(void) v4; FE10_P32(void) v8; FE10_P32(void) vC; FE10_P32(void) v10_; } CD2;
#else
typedef struct CD2 { u8 pad0[4]; void* v4; void* v8; void* vC; void* v10_; } CD2;
#endif
#if TARGET_PC
typedef struct Tile2 { u8 pad[7]; u8 b7; FE10_BP32(void) v8; FE10_BP32(void) vC; FE10_BP32(void) v10; } Tile2;   /* big-endian file data */
#else
typedef struct Tile2 { u8 pad[7]; u8 b7; void* v8; void* vC; void* v10; } Tile2;
#endif
#if TARGET_PC
typedef struct Tile { u8 pad[8]; FE10_BP32(Tile2) v8; } Tile;   /* TerrainData record: big-endian file data */
#else
typedef struct Tile { u8 pad[8]; Tile2* v8; } Tile;
#endif
#if TARGET_PC   /* character data file (unitCurrentAnimRecord): big-endian 32-bit pointers */
typedef struct CDI { u8 pad[4]; FE10_BP32(void) v4; FE10_BP32(void) v8; FE10_BP32(void) vC; u8 b10; } CDI;
typedef struct CD1 { u8 pad0[0x10]; FE10_BP32(CDI) v10; } CD1;
#else
typedef struct CD1 { u8 pad0[0x10]; struct { u8 pad[4]; void* v4; void* v8; void* vC; u8 b10; }* v10; } CD1;
#endif

extern "C" {
extern u8 lbl_803CAB38[];
extern KVt lbl_803E7290_obj;
extern u8 lbl_803E7290[];
extern u8 lbl_804CB740;
extern u8 lbl_804CA4AC;
extern Vec2f lbl_803E8FD8;
extern Vec2f lbl_803E8FE4;
extern u8 lbl_803EC898[];
extern void fn_80313460(Vec*, Vec*, Vec*);
#if TARGET_PC
extern FE10_PROTO void gCameraProjectPoint(p32arg, Vec*, Vec*);
#else
extern void gCameraProjectPoint(int, Vec*, Vec*);
#endif
extern void fn_80312654(Mtx34*, int, f32);
extern void fn_8031292C(Mtx34*, f32, f32, f32);
extern void fn_803128AC(Mtx34*, f32, f32, f32);
extern void fn_80312378(Mtx34*, Mtx34*, void*);
extern int affinityIconIndex(u8);
extern OptB* gameDataSettingsPtr(void*);
extern CD1* unitCurrentAnimRecord(MapUnit*);
extern int gActorHasEventId(void*, int);
extern int mapCellTerrainId(void*, int, int);
extern int terrainTypeGroupBase(u8);
extern Tile* terrainRecordById(u8);
extern Vec gActorBoneWorldPosition(void*, s8);
extern void unitShadowBlobAdd(s16, f32, f32);
extern int muEffectProcCount(void);
extern f32 mapHeightAt(void*, f32, f32);
extern u8* sceneryRootGet(void);
#if TARGET_PC
extern FE10_PROTO unsigned char * procBMapVisualizeFind(void);
extern FE10_PROTO void* effectNodeCreateByName(void*, p32arg);
#else
extern int procBMapVisualizeFind(void);
extern void* effectNodeCreateByName(void*, int);
#endif
extern void effectSetPosition(void*, f32, f32, f32);
extern void effectSetAngleYOrRandom(void*, f32);
extern int gActorHasAnyEvent(void*);
extern Vec unitModelCentrePosition(MapUnit*);
extern Tile* mapCellTerrainRecord(void*, s8, s8);
extern void soundSfxStartAt(void*, const Vec&, f32);
extern void soundSfxStartWithArgAndLevels(void*, const Vec&, f32, f32);
extern void animEventSoundPlayVec(void*, Vec*);
extern void animEventSlotValueCheck(void*);
extern void procMapQuakeSpawn(int, int, void*, f32);

static inline BOOL InRect(Vec v, f32 f) {
    f32 a = -f;
    if (v.x > a && v.x < 608.0f + f && v.y > 1.25f * a && v.y < 1.5f * f + 448.0f) return 1;
    return 0;
}
static inline void Grow(Vec v) {
    if (lbl_803E8FD8.x > v.x) lbl_803E8FD8.x = v.x;
    if (lbl_803E8FD8.y > v.y) lbl_803E8FD8.y = v.y;
    if (lbl_803E8FE4.x < v.x) lbl_803E8FE4.x = v.x;
    if (lbl_803E8FE4.y < v.y) lbl_803E8FE4.y = v.y;
}

static inline u8 Kind(MapUnit* m) {
    u8 k = *((u8*)m + 0x118);
#if TARGET_PC
    if ((s8)k == -1) k = *(((u8*)fe10_p32(*(u32*)((u8*)m + 0xEC))) + 0xE1);
#else
    if ((s8)k == -1) k = *(*(u8**)((u8*)m + 0xEC) + 0xE1);
#endif
    return k;
}




static inline void S1(void* o,const Vec& v){Vec w;w=v;soundSfxStartAt(o, w, 0.0f);}
static inline void S2(void* o,const Vec& v,f32 k){Vec w;w=v;soundSfxStartWithArgAndLevels(o, w, k, 0.0f);}
static inline void S3(void* m,const Vec& v){Vec w=v;animEventSoundPlayVec(m, &w);}
#define fn_801181E8S mapCellTerrainRecord
void procUnitAnimEventUpdate(UProcM* p) {
    u8* m = (u8*)p->u + 0x28;
    if (gActorHasAnyEvent(m)) {
        Vec v = unitModelCentrePosition(p->u);
        if (gActorHasEventId(m, 0x32)) {
            Tile* t = fn_801181E8S(lbl_803EC898, v.x, v.y);
            CD1* d = unitCurrentAnimRecord(p->u);
            f32 k = 100.0f;
            if (d) {
                u8 fl = d->v10->b10;
                if (!(fl & 8)) {
                    void* o;
                    if (fl & 0x20) {
                        o = t->v8->v10;
                    } else {
                        o = t->v8->vC;
                    }
                    if (o) {
                        S1(o,v);
                        k *= 0.7f;
                    }
                }
            }
            {
                void* o2;
                if (t->v8->b7 & 0x80) {
                    o2 = d->v10->v8;
                } else {
                    o2 = d->v10->v4;
                }
                if (o2) {
                    S2(o2,v,k);
                }
            }
        }
        {
S3(m,v);        }
        animEventSlotValueCheck(m);
        if (gActorHasEventId(m, 9)) {
            procMapQuakeSpawn(6, 2, p, 30.0f);
        }
    }
}

}
