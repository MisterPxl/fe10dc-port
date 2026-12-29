#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif
#if TARGET_PC
typedef struct Opt { u8 pad[4]; u32 rest : 24; u32 mode : 2; u32 hi : 6; } Opt;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Opt { u8 pad[4]; u32 hi : 6; u32 mode : 2; u32 rest : 24; } Opt;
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
    void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    void v19() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); }
    void v21() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); }
    void v22() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); }
    void v23() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); }
    void v25() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); }
    void v26() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); }
    void v27() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); }
    void v29() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); }
    void v31() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); }
    void v32() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); }
    void v33() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); }
    void v35() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); }
    void v36() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x98); }
    void v37() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x9C); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA0); }
    void v39() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA4); }
    void Rumble(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0xA8, a0); }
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void Rumble(int);
};
#endif

#if TARGET_PC
typedef struct R1E38 { u8 pad[0x30]; FE10_P32(MapUnit) u; u16 h34; u8 pad36[2]; s32 x; s32 y; } R1E38;
#else
typedef struct R1E38 { u8 pad[0x30]; MapUnit* u; u16 h34; u8 pad36[2]; s32 x; s32 y; } R1E38;
#endif
#if TARGET_PC
typedef struct R2438 { u8 pad[0x30]; FE10_P32(MapUnit) u; u8 b34; u8 b35; u8 b36; } R2438;
#else
typedef struct R2438 { u8 pad[0x30]; MapUnit* u; u8 b34; u8 b35; u8 b36; } R2438;
#endif
#if TARGET_PC
typedef struct R2CD8 { u8 pad[0x30]; FE10_P32(MapUnit) u; FE10_P32(void) a; FE10_P32(void) b; u8 pad3C[4]; s16 h40; } R2CD8;
#else
typedef struct R2CD8 { u8 pad[0x30]; MapUnit* u; void* a; void* b; u8 pad3C[4]; s16 h40; } R2CD8;
#endif

extern "C" {
extern u8 lbl_803CAB38[];
extern u8 lbl_80385070[];
extern Pad* lbl_804CB5B8;
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
extern void* procCreate(void*, void*);
extern void mapPositionSet(MapUnit*, f32, f32);
extern void unitModelSetAlpha(MapUnit*, int);
extern void unitModelSetAnimSpeed(MapUnit*, f32);
extern void effectsClearUnkept(void);
extern int unitAnimIsIdleOrBlocked(MapUnit*);
extern void nodeUnblock(void*);
extern Opt* gameDataSettingsPtr(void*);
extern void unitModelRestartIfChanged(MapUnit*, int);
extern void unitMapPositionRefresh(MapUnit*);
#if TARGET_PC
extern FE10_PROTO ptr32<void> animModeIndexByName(char*);
#else
extern void* animModeIndexByName(char*);
#endif
#if TARGET_PC
extern FE10_PROTO void * unitTurnAnimStart(MapUnit*, ptr32<const void>, void*, f32, void*);
#else
extern int unitTurnAnimStart(MapUnit*, void*, void*, f32, void*);
#endif



static inline BOOL Boost(R2438* p) {
    if (p->b36) {
        if (lbl_804CB5B8->Held() & 0xFFF0) return 1;
        if (FE10_GAMESPEED(gameDataSettingsPtr(lbl_803CAB38)->mode) == 2) return 1;
    }
    return 0;
}




static inline void* Make2CD8(MapUnit* u, void* a, void* b, void* parent) {
    Probe s;
    R2CD8* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385070, unitProcNodeSameUnitDestroy, &s);
    if (parent == 0) parent = (void*)3;
    q = (R2CD8*)procCreate(lbl_80385070, parent);
    q->u = u;
    q->a = a;
    q->b = b;
    q->h40 = 0x20;
    return q;
}



static inline int DirAngle(u8 c) {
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


extern u8 lbl_80367D50[];
extern u8 lbl_8038536C[];
extern u8 lbl_803EC898[];
extern void* procChildSpawnByPriority(void*, void*);
extern int gActorHasEventId(void*, int);
extern f32 unitHeadingToUnit(MapUnit*, MapUnit*);
extern f32 mapHeightAt(void*, f32, f32);
extern f32 angleBetween(f32, f32, f32, f32);
extern int fn_8028DB44(int);
extern void* effectNodeCreateByName(char*, void*);
extern void effectSetPosition(void*, f32, f32, f32);
extern void effectSetAngleYOrRandom(void*, f32);
extern void soundSfxStartAt(char*, const Vec&, f32);
extern void procMapQuakeSpawn(int, int, void*, f32);

#if TARGET_PC
typedef struct R0C70 {
    u8 pad[0x30];
    FE10_P32(MapUnit) u;   FE10_P32(MapUnit) q;   /* 0x34 */
    s32 x0, y0;   /* 0x38 */
    s32 x1, y1;   /* 0x40 */
    u8 b48;
    u8 pad49[3];
    FE10_P32(void(void*)) cb; FE10_P32(void) arg;    /* 0x50 */
    u8 pad54;
    u8 b55;
} R0C70;
#else
typedef struct R0C70 {
    u8 pad[0x30];
    MapUnit* u;   /* 0x30 */
    MapUnit* q;   /* 0x34 */
    s32 x0, y0;   /* 0x38 */
    s32 x1, y1;   /* 0x40 */
    u8 b48;
    u8 pad49[3];
    void (*cb)(void*); /* 0x4C */
    void* arg;    /* 0x50 */
    u8 pad54;
    u8 b55;
} R0C70;
#endif

static inline f32 AngTo(MapUnit* u, f32 x, f32 y) {
    return angleBetween(u->x, u->y, x, y);
}
void procMuTackleUpdate(R0C70* p) {
    if (gActorHasEventId((u8*)p->u + 0x28, 0)) {
        f32 x, y, z, ang;
        s32 a, b;
        MapUnit* m = p->q;
        void* c;
        if (m) {
            b = p->y1;
            a = p->x1;
            R0C70* n = (R0C70*)procChildSpawnByPriority(lbl_8038536C, p);
            n->u = m;
            n->x1 = a;
            n->y1 = b;
            n->b48 = 0;
            x = p->q->x;
            y = p->q->y;
            z = p->q->z;
            ang = unitHeadingToUnit(p->u, p->q);
        } else {
            x = 0.5f + (f32)p->x1;
            y = 0.5f + (f32)p->y1;
            {
                z = mapHeightAt(lbl_803EC898, x, y);
                {
                    MapUnit* u = p->u;
                    f32 ux = u->x;
                    ang = angleBetween(ux, u->y, x, y);
                }
            }
        }
        {
            int dx = fn_8028DB44(p->x1 - p->x0);
            int d = dx + fn_8028DB44(p->y1 - p->y0);
            char* b = (char*)lbl_80367D50;
            char* n;
            n = b + 0x28;
            if (d >= 2) n = b + 0x1E;
            c = effectNodeCreateByName(n, p);
        }
        if (c) {
            effectSetPosition(c, x, y, z);
            effectSetAngleYOrRandom(c, ang);
            if (p->cb) {
                p->cb(p->arg);
                p->b55 = 1;
            }
        }
        {
            Vec w; Vec v; v.x=x; v.y=y; v.z=z; w=v;
            soundSfxStartAt((char*)lbl_80367D50 + 0x3C, w, 0.0f);
        }
        procMapQuakeSpawn(6, 2, p, 15.0f);
        lbl_804CB5B8->Rumble(8);
        nodeUnblock(p);
    } else if (unitAnimIsIdleOrBlocked(p->u)) {
        nodeUnblock(p);
    }
}

}
