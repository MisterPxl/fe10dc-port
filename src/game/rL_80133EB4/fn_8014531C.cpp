#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_80386540[];
extern u8 lbl_803864B4[];
#if TARGET_PC
struct WeatherP {
    u8 pad0[0x30];
    u8 x30, x31, x32, x33, x34, pad35;
    s16 x36;
    f32 x38, x3c, x40;
    u8 pad44[4];
    Vec dir;      /* 0x48 */
    Vec lo;       /* 0x54 */
    Vec hi;       /* 0x60 */
    f32 x6c, x70;
    u8 pad74[4];
    u8 x78, x79, x7a, pad7b;
    FE10_P32(void) x7c;
};
#else
struct WeatherP {
    u8 pad0[0x30];
    u8 x30, x31, x32, x33, x34, pad35;
    s16 x36;
    f32 x38, x3c, x40;
    u8 pad44[4];
    Vec dir;      /* 0x48 */
    Vec lo;       /* 0x54 */
    Vec hi;       /* 0x60 */
    f32 x6c, x70;
    u8 pad74[4];
    u8 x78, x79, x7a, pad7b;
    void* x7c;
};
#endif
#if TARGET_PC
struct Layer {
    u8 pad0[0x30];
    f32 x30;
    f32 x34;
    FE10_P32(void) x38;
};
#else
struct Layer {
    u8 pad0[0x30];
    f32 x30;
    f32 x34;
    void* x38;
};
#endif
#if TARGET_PC
struct Particle { FE10_P32(void) n; FE10_P32(void) p; u8 pad[0x18]; };
#else
struct Particle { void* n; void* p; u8 pad[0x18]; };
#endif
#if TARGET_PC
struct ParticleList { FE10_P32(Particle) a; FE10_P32(Particle*) b; FE10_P32(Particle*) c; FE10_P32(void) d; FE10_P32(void) e; int f; int g; };
#else
struct ParticleList { Particle* a; Particle** b; Particle** c; void* d; void* e; int f; int g; };
#endif
#if TARGET_PC
struct RainP {
    u8 pad0[0x30];
    u8 x30; s8 x31; u8 x32, pad33;
    f32 x34;
    FE10_P32(void) x38;
    FE10_P32(ParticleList) x3c;
};
#else
struct RainP {
    u8 pad0[0x30];
    u8 x30; s8 x31; u8 x32, pad33;
    f32 x34;
    void* x38;
    ParticleList* x3c;
};
#endif
extern u8 lbl_80369AF8[];
extern char lbl_80369B0D[];
extern char lbl_804CA72C[8];
extern char lbl_804CA728[4];
extern char lbl_804CA724[4];
extern void* procFindByScript(void*);
extern void* procCreate(void*, void*);
extern void* sheetLoad(void*);
extern void nodeDestroyChildren(void*);
extern MapModel* sceneryRootGet(void);
#if TARGET_PC
extern FE10_PROTO void sceneryEntriesSetHookByFlags(MapModel*, p32arg, void*, int, int, p32arg);
#else
extern void sceneryEntriesSetHookByFlags(MapModel*, int, void*, int, int, int);
#endif
extern void mapCloudDraw(void);
extern void rainEffectSetup(void*);
extern void particlePoolCreateForKind(RainP*);
extern void sandStormLayersInit(void*);
extern void* effectNodeCreateByNameFlagged(const char*, void*);
extern int sceneryLampsLitPercent(MapModel*);
extern void* heapAllocActive(int, const char*, int);
extern void DCFlushRange(void*, u32);
extern void fn_803134A8(f32, Vec*, Vec*);

#if TARGET_PC
struct W1 { u8 pad0[0x30]; f32 x30; f32 x34; FE10_P32(void) x38; };
#else
struct W1 { u8 pad0[0x30]; f32 x30; f32 x34; void* x38; };
#endif
struct WD { u8 pad0[0x30]; u8 x30; };
#if TARGET_PC
struct WF { u8 pad0[0x30]; FE10_P32(u8) x30; };
#else
struct WF { u8 pad0[0x30]; u8* x30; };
#endif


/* particlePoolCreateForKind: only lis r28,1 hoist is missing */
static inline ParticleList* NewPL(void) {
    ParticleList* l = (ParticleList*)heapAllocActive(0x1C, lbl_804CA72C, 0);
    if (l) {
        l->a = 0;
        l->b = 0;
        l->c = 0;
        l->f = 0;
        l->d = 0;
        l->e = 0;
    }
    return l;
}
static inline void InitPL(ParticleList* l, int n) {
    l->g = n;
    int sz = l->g * sizeof(Particle);
    l->a = (Particle*)heapAllocActive(sz, lbl_804CA728, 0);
#if TARGET_PC   /* host Particle* slots are 8 bytes (all users are host code) */
    l->b = (Particle**)heapAllocActive((n + 1) * sizeof(Particle*), lbl_804CA724, 0);
    DCFlushRange(l->a, sz);
    DCFlushRange(l->b, (n + 1) * sizeof(Particle*));
#else
    l->b = (Particle**)heapAllocActive(n * 4 + 4, lbl_804CA724, 0);
    DCFlushRange(l->a, sz);
    DCFlushRange(l->b, n * 4 + 4);
#endif
    l->f = 0;
    {
        int i;
        for (i = 0; i < l->g; i++) {
            Particle* e = l->a + i;
            e->n = 0;
            e->p = 0;
            l->b[i] = &l->a[i];
        }
    }
    l->c = l->b;
    l->b[l->g] = 0;
    l->d = 0;
    l->e = 0;
}
void particlePoolCreateForKind(RainP* r) {
    WeatherP* w = (WeatherP*)procFindByScript(lbl_80386540);
    r->x38 = sheetLoad(lbl_80369AF8);
    ParticleList* l = NewPL();
    r->x3c = l;
    InitPL(l, 0x800);
    r->x32 = 1;
    r->x31 = -1;
    switch (r->x30) {
    case 7:
        w->x33 = 10;
        w->x38 = 0.75f;
        w->x34 = 0xC0;
        w->dir.x = 0.025f;
        w->dir.y = -0.05f;
        w->dir.z = 0.025f;
        w->x78 = 0xFF;
        w->x79 = 0xFF;
        w->x7a = 0xFF;
        w->x36 = 300;
        break;
    case 8:
        w->x33 = 2;
        w->x38 = 0.5f;
        w->x34 = 0xC0;
        w->dir.x = 0.005f;
        w->dir.y = -0.025f;
        w->dir.z = 0.005f;
        w->x78 = 0xFF;
        w->x79 = 0xFF;
        w->x7a = 0xFF;
        w->x36 = 600;
        break;
    case 9:
    {
        WD* d;
        w->x33 = 0x32;
        w->x38 = 0.75f;
        w->x34 = 0xC0;
        w->dir.x = 0.5f;
        w->dir.y = -0.25f;
        w->dir.z = 0.05f;
        w->x78 = 0xFF;
        w->x79 = 0xFF;
        w->x7a = 0xFF;
        w->x36 = 100;
        d = (WD*)procCreate(lbl_803864B4, r);
        d->x30 = 1;
        sandStormLayersInit(d);
        break;
    }
    case 0x13:
        w->x33 = 3;
        w->x38 = 0.6f;
        w->x34 = 0xFF;
        w->dir.x = -0.024999999f;
        w->dir.y = 0.099999994f;
        w->dir.z = 0.024999999f;
        w->x78 = 0xFF;
        w->x79 = 0x6B;
        w->x7a = 0;
        w->x36 = 300;
        break;
    }
    {
        MapModel* mm = sceneryRootGet();
        switch (w->x32) {
        case 0:
            {
{ f32 m = -8.0f; w->lo.x = m; { f32 s = mm->scale; w->lo.y = 20.0f * s; } w->lo.z = m; w->hi.x = mm->x4c + 8; { f32 s = mm->scale; w->hi.y = 40.0f * s; } w->hi.z = mm->x4d + 8; } }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            {
                        f32 a;
            f32 e;
            f32 d;
            f32 c;
            f32 b;
            f32 f;
            { f32 s = mm->scale; a=-80.0f; a *= s; w->lo.x = a; }
            b=10.0f;
            c=-60.0f;
            d=80.0f;
            e=20.0f;
            f=30.0f;
            { f32 s = mm->scale; b *= s; w->lo.y = b; }
            { f32 s = mm->scale; c *= s; w->lo.z = c; }
            { f32 s = mm->scale; d *= s; w->hi.x = d; }
            { f32 s = mm->scale; e *= s; w->hi.y = e; }
            { f32 s = mm->scale; f *= s; w->hi.z = f; }
            }
            break;
        }
        r->x34 = mm->scale;
        fn_803134A8(r->x34, &w->dir, &w->dir);
    }
    w->x3c = 0.0f;
}

}
