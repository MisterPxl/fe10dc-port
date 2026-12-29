#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
struct W3 { u32 a, b, c; };
struct Ctl2 { u8 pad[0x10]; u8 x10; };
#if TARGET_PC
struct Eff { u8 pad[0x10]; FE10_BP32(Ctl2) c; };   /* character data file: big-endian */
#else
struct Eff { u8 pad[0x10]; Ctl2* c; };
#endif
struct MU {
    u8 pad0[4];
    f32 x4, x8;
    u8 padc[0x28 - 0xc];
    u8 x28[0xc4 - 0x28];
    s16 xc4;
    u8 padc6[0xd4 - 0xc6];
    s8 xd4[4];
};
#if TARGET_PC
struct UP { u8 pad[0x30]; FE10_P32(MU) m; };
#else
struct UP { u8 pad[0x30]; MU* m; };
#endif
#if TARGET_PC
struct Cls { u8 pad[8]; FE10_BP32(const char) x8; };   /* TerrainData: big-endian file data */
#else
struct Cls { u8 pad[8]; const char* x8; };
#endif
#if TARGET_PC
struct Eg { u8 pad[8]; FE10_BP32(Cls) x8; };   /* terrain record (lbl_804CB7B0): big-endian */
#else
struct Eg { u8 pad[8]; Cls* x8; };
#endif
struct Cam { u8 pad[0x78]; f32 x78; };
struct Cmd;
extern u8 lbl_803EC898[];
extern "C" {
Eff* unitCurrentAnimRecord(MU*);
int gActorHasEventId(void*, int);
int mapCellTerrainId(void*, s8, s8);
int terrainTypeGroupBase(int);
Eg* terrainRecordById(int);
#if TARGET_PC
Vec gActorBoneWorldPosition(void*, int);  /* by value on the host (tools/port/sretfix.py) */
#define fn_800076E8(o, ...) ((void)(*(o) = gActorBoneWorldPosition(__VA_ARGS__)))
#else
void gActorBoneWorldPosition(Vec*, void*, int);
#endif
void unitShadowBlobAdd(s16, f32, f32);
int muEffectProcCount(void);
f32 mapHeightAt(void*, f32, f32);
Cam* sceneryRootGet(void);
void* procBMapVisualizeFind(void);
Cmd* effectNodeCreateByName(const char*, void*);
void effectSetPosition(Cmd*, f32, f32, f32);
void effectSetAngleYOrRandom(Cmd*, f32);
static inline void Pl3(Cmd* c, f32 x, f32 y, f32 z) { effectSetPosition(c, x, y, z); }
#pragma inline_max_size(4000)
static inline void body(UP* p0) {
    /*P*/
    int y;
    Cmd* c;
    f32 z;
    MU* m;
    Eff* e;
    int k;
    int x;
    int ii;
    int kind;
    Eg* eg;
    const char* nm;
    void* mdl;
    UP* pp;
/*E*/
    Vec v;
    W3 q;
    pp = p0;
    m = pp->m;
    mdl = m->x28;
    e = unitCurrentAnimRecord(m);
    if (!e) return;
    if (e->c->x10 & 8) return;
    if (!gActorHasEventId(mdl, 0x32)) return;
    {
        f32 my;
        f32 mx;
        mx = pp->m->x4;
        my = pp->m->x8;
        x = (int)mx;
        y = (int)my;
    }
    k = (u8)mapCellTerrainId(lbl_803EC898, (s8)x, (s8)y);
    kind = terrainTypeGroupBase(k);
    eg = terrainRecordById(k);
    switch (kind) {
    case 0x39:
    case 0x10:
        for (ii = 0; ii < 4; ii++) {
            int j = pp->m->xd4[ii];
            if (j >= 0) {
                gActorBoneWorldPosition(&v, mdl, j);
                *(W3*)&q = *(W3*)&v;
                f32 an = 0.015625f * (f32)pp->m->xc4;
                unitShadowBlobAdd(360.0f - an, ((Vec*)&q)->x, ((Vec*)&q)->y);
            }
        }
        break;
    }
    if (!eg->x8->x8) return;
    if (muEffectProcCount() >= 0x20) return;
    z = mapHeightAt(lbl_803EC898, (f32)x, (f32)y);
    if (kind == 0x60) {
        if (z > sceneryRootGet()->x78) z = sceneryRootGet()->x78;
    }
    nm = eg->x8->x8;
    c = effectNodeCreateByName(nm, procBMapVisualizeFind());
    Pl3(c, pp->m->x4, pp->m->x8, z);
    effectSetAngleYOrRandom(c, 0.015625f * (f32)pp->m->xc4);
}
void procUnitAnimEffectUpdate(UP* p0) { body(p0); }
}
