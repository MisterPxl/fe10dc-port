#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#if TARGET_PC
#include "fe10/effect_replay.h"
#include "fe10/calm.h"   /* decoration keeps its tempo in turbo */
#endif
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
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
#if TARGET_PC   /* host: the process scripts are the generated data objects, not empty statics */
extern "C" u8 lbl_80386490[], lbl_803864B4[], lbl_80386540[];
#define s80386490 lbl_80386490
#define s803864B4 lbl_803864B4
#define s803864D8 (lbl_803864B4 + 0x24)
#define s803864F8 (lbl_803864B4 + 0x44)
#define s8038651C (lbl_803864B4 + 0x68)
#define s80386540 lbl_80386540
#else
static u8 s80386490[0x24];
static u8 s803864B4[0x24];
static u8 s803864D8[0x20];
static u8 s803864F8[0x24];
static u8 s8038651C[0x24];
static u8 s80386540[0x20];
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

void weatherNodeSetKind(WeatherP* w, int kind) {
    if (w->x31 != kind) {
#if TARGET_PC
        // New children may reuse the addresses of the outgoing emitters.
        fe10_weather_reset();
#endif
        nodeDestroyChildren(w);
        w->x31 = kind;
        if (w->x32 == 0) {
            switch (kind = (u8)kind) {
            case 1:
            case 2:
            {
                W1* a = (W1*)procCreate(s80386490, w);
                WeatherP* b = (WeatherP*)procFindByScript(s80386540);
                b->x3c = 0.1f;
                b->dir.x = 0.1f;
                b->dir.y = 0.05f;
                b->dir.z = 0.0f;
                b->x34 = 0;
                a->x30 = 0.0f;
                a->x34 = 0.0f;
                a->x38 = sheetLoad(lbl_80369AF8);
                sceneryEntriesSetHookByFlags(sceneryRootGet(), 0, (void*)mapCloudDraw, 0, 0x40E0, 2);
                break;
            }
            case 4:
                { void* q = procCreate(s803864F8, w); rainEffectSetup(q); WeatherP* b = (WeatherP*)procFindByScript(s80386540); b->x34 = 0x80; }
                break;
            case 5:
                { void* q = procCreate(s803864F8, w); rainEffectSetup(q); WeatherP* b = (WeatherP*)procFindByScript(s80386540); b->x34 = 0x40; }
                break;
            case 6:
                { void* q = procCreate(s803864F8, w); rainEffectSetup(q); WeatherP* b = (WeatherP*)procFindByScript(s80386540); b->x34 = 0xFF; }
                break;
            case 7:
            case 8:
            case 9:
            case 0x13:
            {
                RainP* r = (RainP*)procCreate(s803864D8, w);
                r->x30 = kind;
                particlePoolCreateForKind(r);
                break;
            }
            case 0xB:
            {
                WD* d = (WD*)procCreate(s803864B4, w);
                d->x30 = 0;
                sandStormLayersInit(d);
                break;
            }
            }
        } else {
            switch (kind = (u8)kind) {
            case 4:
                { void* q = procCreate(s803864F8, w); rainEffectSetup(q); WeatherP* b = (WeatherP*)procFindByScript(s80386540); b->x34 = 0x80; }
                break;
            case 5:
                { void* q = procCreate(s803864F8, w); rainEffectSetup(q); WeatherP* b = (WeatherP*)procFindByScript(s80386540); b->x34 = 0x40; }
                break;
            case 6:
                { void* q = procCreate(s803864F8, w); rainEffectSetup(q); WeatherP* b = (WeatherP*)procFindByScript(s80386540); b->x34 = 0xFF; }
                break;
            case 7:
            case 8:
            case 9:
            case 0x13:
            {
                RainP* r = (RainP*)procCreate(s803864D8, w);
                r->x30 = kind;
                particlePoolCreateForKind(r);
                break;
            }
            case 0xB:
            {
                WD* d = (WD*)procCreate(s803864B4, w);
                d->x30 = 0;
                sandStormLayersInit(d);
                break;
            }
            case 0xC:
            case 0x14:
            {
                WF* f = (WF*)procCreate(s8038651C, w);
                u8* e = (u8*)effectNodeCreateByNameFlagged((char*)lbl_80369AF8 + 0x15, f);
                f->x30 = e;
                if (e) {
#if TARGET_PC
                    *(s16*)(((u8*)fe10_p32(*(u32*)(e + 0x30))) + 8) = 800;
#else
                    *(s16*)(*(u8**)(e + 0x30) + 8) = 800;
#endif
#if TARGET_PC
                    *(u32*)(((u8*)fe10_p32(*(u32*)(f->x30 + 0x30))) + 0x18) |= 4;
#else
                    *(u32*)(*(u8**)(f->x30 + 0x30) + 0x18) |= 4;
#endif
#if TARGET_PC
                    *(u32*)(((u8*)fe10_p32(*(u32*)(f->x30 + 0x30))) + 0x18) &= ~0x8000;
#else
                    *(u32*)(*(u8**)(f->x30 + 0x30) + 0x18) &= ~0x8000;
#endif
                }
                break;
            }
            }
        }
        {
            MapModel* mm = sceneryRootGet();
            if (mm) {
                int v = sceneryLampsLitPercent(mm);
                switch (w->x31) {
                case 0x13:
                    w->x34 = v * 0xFF / 100;
                    break;
                default:
                    break;
                }
            }
        }
    }
}


struct DriftP {
    u8 pad0[0x30];
    u8 x30, pad31[3];
    f32 u[2];
    f32 pad3c0;
    /* placeholder */
};
#if TARGET_PC
struct DP2 { u8 pad0[0x34]; f32 a0; f32 a1; f32 b0; f32 b1; Vec cam; FE10_P32(void) tex; };
#else
struct DP2 { u8 pad0[0x34]; f32 a0; f32 a1; f32 b0; f32 b1; Vec cam; void* tex; };
#endif
extern u8* gCameraGetActive(void);
extern int mapVisualizeIsUnheld(void);
#if TARGET_PC
extern FE10_PROTO void gCameraProjectPoint(p32arg, Vec*, Vec*);
#else
extern void gCameraProjectPoint(int, Vec*, Vec*);
#endif
extern void gfxStateBegin(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxStateEnd(void);
extern void gfxDrawBegin(int);
#if TARGET_PC
extern void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
extern void drawStateCallbackSet(void*, void*);
#endif
extern void gfxDrawEnd(void);
extern void sandStormLayersDraw(void*);
#if TARGET_PC
struct PNode { FE10_P32(PNode) n; FE10_P32(PNode) p; u8 x8[0x18]; };
#else
struct PNode { PNode* n; PNode* p; u8 x8[0x18]; };
#endif
#if TARGET_PC
struct PL { FE10_P32(PNode*) a; FE10_P32(PNode*) b; FE10_P32(PNode*) c; FE10_P32(PNode) d; FE10_P32(PNode) e; int f; };
#else
struct PL { PNode** a; PNode** b; PNode** c; PNode* d; PNode* e; int f; };
#endif
#if TARGET_PC
struct RP2 { u8 pad0[0x30]; u8 x30, x31, x32, pad33; f32 x34; FE10_P32(void) x38; FE10_P32(PL) x3c; };
#else
struct RP2 { u8 pad0[0x30]; u8 x30, x31, x32, pad33; f32 x34; void* x38; PL* x3c; };
#endif
extern void particleSpawn(RP2*, WeatherP*);
extern int particleStep(void*, Vec*, u8);
extern void sceneCallbackRegister(int, int, void*, void*);
extern void particlePoolDrawPoints(void*);
#if TARGET_PC
/* Host: fe10/gekko.h */
static inline void OSInitFastCast(void) { fe10_fastcast_init(); }
#else
static inline void OSInitFastCast(void) {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
}
#endif
static inline PNode* Next(PL* l, PNode* q) {
    if (q == 0) return l->d;
    return q->n;
}
void particlePoolStep(RP2* r) {
    int i;
    int n = 1;
    WeatherP* w = (WeatherP*)procFindByScript(s80386540);
    if (w->x30 && (w->x32 || mapVisualizeIsUnheld())) {
        OSInitFastCast();
#if TARGET_PC
        n = fe10_calm_tick();   /* 0: drawn where they are */
#endif
        if (r->x32) n = 0x3C;
        r->x32 = 0;
        for (i = 0; i < n; i++) {
            {
                int j;
                for (j = 0; j < w->x33; j++) particleSpawn(r, w);
            }
            {
                PNode* q = 0;
                while ((q = Next(r->x3c, q)) != 0) {
                    if (particleStep(q->x8, &w->dir, w->x34) == 0) {
                        PL* l = r->x3c;
                        if (q) {
                            if (q->n) q->n->p = q->p;
                            if (q->p) q->p->n = q->n;
                            if (q == l->d) l->d = q->n;
                            if (q == l->e) l->e = q->p;
                            *--l->c = q;
                            l->f--;
                        }
                    }
                }
            }
        }
        sceneCallbackRegister(3, 0x9B, (void*)particlePoolDrawPoints, r);
    }
}
extern int gMaterialTexCoordAlloc(void);
extern int gMaterialTevStageAlloc(void);
extern int gMaterialTexMapAlloc(void);
extern int gMaterialTexMatrixAlloc(void);
extern void gModelBoneMatrixBuild(void*);
#if TARGET_PC
extern FE10_PROTO void gCameraLightProjectionMatrix(p32arg, void*);
#else
extern void gCameraLightProjectionMatrix(int, void*);
#endif
extern void fn_80312378(void*, void*, void*);
extern void minimapTexObjInit(void*);
extern void gfxLoadTextureObjectCached(void*, int);
extern void fn_80307F10(void*, int, int);
extern void gfxSetTextureCoordGenCached(int, int, int, int);
extern void gfxSetCombinerOrderCached(int, int, int, int);
extern void gfxSetCombinerColorInputCached(int, int, int, int, int);
extern void gfxSetCombinerColorOpCached(int, int, int, int, int, int);
extern void gfxSetCombinerAlphaInputCached(int, int, int, int, int);
extern void gfxSetCombinerAlphaOpCached(int, int, int, int, int, int);
extern void gfxSetAlphaCompareCached(int, int, int, int, int);
void mapSeeThroughMaterialSetup(void) {
    u8 tex[0x20];
    u8 view[0x30];
    u8 cam[0x30];
    int b;
    int a;
    int c;
    int d;
    a = gMaterialTexCoordAlloc();
    b = gMaterialTevStageAlloc();
    c = gMaterialTexMapAlloc();
    d = gMaterialTexMatrixAlloc();
    gModelBoneMatrixBuild(cam);
    gCameraLightProjectionMatrix(0, view);
    fn_80312378(view, cam, view);
    minimapTexObjInit(tex);
    gfxLoadTextureObjectCached(tex, c);
    fn_80307F10(view, d, 0);
    gfxSetTextureCoordGenCached(a, 0, 0, d);
    gfxSetCombinerOrderCached(b, a, c, 4);
    gfxSetCombinerColorInputCached(b, 0xF, 0xF, 0xF, 0);
    gfxSetCombinerColorOpCached(b, 0, 0, 0, 1, 0);
    gfxSetCombinerAlphaInputCached(b, 7, 6, 4, 0);
    gfxSetCombinerAlphaOpCached(b, 1, 0, 0, 1, 0);
    gfxSetAlphaCompareCached(4, 0, 1, 0, 0);
}
struct GXC4 { u8 r, g, b, a; };
extern void* gActorOwnerClip(void*);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, int, int, int, int, int, f32, f32, f32);
extern int gMaterialKonstRegisterAlloc(void);
extern int gMaterialKonstColourSelect(int);
extern void fn_80306EA0(int, GXC4);
extern void gfxSetCombinerKColorSelCached(int, int);
#if TARGET_PC
extern FE10_PROTO void mapWarpTextureSetup(p32arg);
#else
extern void mapWarpTextureSetup(int);
#endif
extern int gMaterialTevStageLastTaken(void);
void mapWaterReflectionStageSetup(void* arg) {
    u8 tex[0x20];
    u8 m0[0x30];
    u8 m1[0x30];
    MapModel* mm = sceneryRootGet();
    if (mm) {
        u8* o = (u8*)mm->x10;
#if TARGET_PC
        o = ((u8*)fe10_p32(*(u32*)((u8*)mm + 0x14)));
#else
        o = *(u8**)((u8*)mm + 0x14);
#endif
        if (o && ((u8*)mm)[0x57]) {
            int b, a, c, d, e, f;
            gActorOwnerClip(arg);
            gModelBoneMatrixBuild(m0);
            gCameraLightProjectionMatrix(0, m1);
            fn_80312378(m1, m0, m1);
#if TARGET_PC
            fn_80305A40(tex, ((void*)fe10_p32(*(u32*)(o + 0x3C))), 0x130, 0x1C0, 4, 0, 0, 0);
#else
            fn_80305A40(tex, *(void**)(o + 0x3C), 0x130, 0x1C0, 4, 0, 0, 0);
#endif
            fn_80305C94(tex, 1, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            a = gMaterialTexCoordAlloc();
            b = gMaterialTevStageAlloc();
            c = gMaterialTexMapAlloc();
            d = gMaterialTexMatrixAlloc();
            e = gMaterialKonstRegisterAlloc();
            f = gMaterialKonstColourSelect(e);
            {
                u8 v = ((u8*)mm)[0x57];
                GXC4 col;
                col.r = v;
                col.g = v;
                col.b = v;
                col.a = v;
                fn_80306EA0(e, col);
            }
            gfxSetCombinerKColorSelCached(b, f);
            fn_80307F10(m1, d, 0);
            gfxSetTextureCoordGenCached(a, 0, 0, d);
            gfxLoadTextureObjectCached(tex, c);
            gfxSetCombinerOrderCached(b, a, c, 4);
            gfxSetCombinerColorInputCached(b, 0, 8, 0xE, 0xF);
            gfxSetCombinerColorOpCached(b, 0, 0, 0, 1, 0);
            gfxSetCombinerAlphaInputCached(b, 7, 7, 7, 0);
            gfxSetCombinerAlphaOpCached(b, 0, 0, 0, 1, 0);
            if (((u8*)mm)[0x60] & 2) mapWarpTextureSetup(b);
        }
    }
}

extern Vec lbl_80369994;
#if TARGET_PC
extern FE10_PROTO void gMaterialTexEntriesEmit(void*, void*, void*, p32arg, p32arg);
#else
extern void gMaterialTexEntriesEmit(void*, void*, void*, int, int);
#endif
extern void fn_80313484(Vec*, Vec*, Vec*);
extern f32 fn_80313508(Vec*);
extern void fn_803134C4(Vec*, Vec*);
#if TARGET_PC
extern FE10_PROTO void gMaterialTevSetup(void*, void*, void*, p32arg);
extern FE10_PROTO void drawTevInputsSetup(void*, void*, p32arg);
#else
extern void gMaterialTevSetup(void*, void*, void*, int);
extern void drawTevInputsSetup(void*, void*, int);
#endif
extern void gMaterialCullModeSet(void*, void*);
void mapWarpMaterialSetup(void* a, void* b, int c, int d) {
    u8 m[0x30];
    void* e = gActorOwnerClip(a);
    MapModel* mm;
    gModelBoneMatrixBuild(m);
    gMaterialTexEntriesEmit(a, e, b, c, d);
    mm = sceneryRootGet();
#if TARGET_PC
    if (mm && ((void*)fe10_p32(*(uint32_t*)((u8*)mm + 0x14))))
#else
    if (mm && *(void**)((u8*)mm + 0x14))
#endif
    {
        if (((u8*)mm)[0x60] & 1) {
            mapWarpTextureSetup(gMaterialTevStageLastTaken());
        }
        {
            u8* cam = gCameraGetActive();
            Vec v = lbl_80369994;
            fn_80313484((Vec*)(cam + 0xE0), (Vec*)(cam + 0xD4), &v);
            if (fn_80313508(&v) > 0.0f) {
                fn_803134C4(&v, &v);
                if (v.y < 0.0f) v.y *= -1.0f;
            }
            gMaterialTevSetup(a, e, b, c);
            drawTevInputsSetup(a, b, c);
            gMaterialCullModeSet(a, b);
        }
    }
}
#if TARGET_PC
struct SnowP {
    u8 pad0[0x30];
    u8 x30; s8 x31; u8 x32; u8 pad33;
    u16 x34, x36;
    s8 x38;
    u8 pad39[3];
    FE10_P32(void) x3c;
    FE10_P32(void) x40;
    FE10_P32(s16) x44;
    FE10_P32(u8) x48;
};
#else
struct SnowP {
    u8 pad0[0x30];
    u8 x30; s8 x31; u8 x32; u8 pad33;
    u16 x34, x36;
    s8 x38;
    u8 pad39[3];
    void* x3c;
    void* x40;
    s16* x44;
    u8* x48;
};
#endif
extern u8 lbl_803EC898[];
extern int gActorFindBoneByName(void*, const char*);
extern u8* gActorInheritedPoseMatrices(void*);
extern char lbl_80369B08[];
extern Vec lbl_80369AA4;
extern Vec lbl_80369AB0;
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void* heapAllocMain(int);
extern u32 randStir(void);
void rainEffectSetup(void* s_) { SnowP* s = (SnowP*)s_;
    WeatherP* w = (WeatherP*)procFindByScript(s80386540);
    u8 mtx[0x30];
    s->x30 = 1;
    s->x38 = -1;
    s->x36 = 0x100;
    s->x34 = 0x100;
    s->x32 = 0x10;
    switch (w->x32) {
    case 0:
        w->lo.x = -8.0f;
        w->lo.y = 0.01f;
        w->lo.z = -8.0f;
        w->hi.x = *(int*)lbl_803EC898 + 8;
        w->hi.y = 0.01f;
        w->hi.z = *(int*)(lbl_803EC898 + 4) + 8;
        s->x31 = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        w->lo.x = -32.0f;
        w->lo.y = 0.01f;
        w->lo.z = -32.0f;
        w->hi.x = 32.0f;
        w->hi.y = 0.01f;
        w->hi.z = 32.0f;
        s->x31 = 5;
        break;
    }
    {
        void* o = w->x7c;
        if (o) {
            int k = gActorFindBoneByName(o, (char*)lbl_80369AF8 + 0x10);
            if (k >= 0) {
                u8* tbl = gActorInheritedPoseMatrices(o);
                {
                    Vec a = lbl_80369AA4;
                    w->lo = a;
                }
                {
                    Vec a = lbl_80369AB0;
                    w->hi = a;
                }
                fn_8031292C(mtx, 1.0f / s->x31, 1.0f / s->x31, 1.0f / s->x31);
                fn_80312378(mtx, tbl + k * 0x30, mtx);
                fn_80312DB4(mtx, &w->lo, &w->lo);
                fn_80312DB4(mtx, &w->hi, &w->hi);
            }
        }
    }
    s->x3c = sheetLoad(lbl_80369AF8);
    s->x40 = heapAllocMain((s->x34 << 3) * 6);
    {
        u32 a, b;
        s16* q;
        int i;
        s->x44 = (s16*)heapAllocMain(((s->x36 << 1)) * 6);
        q = s->x44;
        a = (int)(256.0f * (w->hi.x - w->lo.x));
        b = (int)(256.0f * (w->hi.z - w->lo.z));
        for (i = 0; i < s->x36 * 2; i += 2) {
            u32 r = randStir();
            q[0] = q[3] = r % a;
            r = randStir();
            q[2] = q[5] = r % b;
            r = randStir();
            q[1] = r % 0x300;
            q[4] = q[1] + 0x100;
            q += 6;
        }
    }
    DCFlushRange(s->x44, s->x36 * 0xC);
    s->x48 = (u8*)heapAllocMain(s->x32 * 8);
    {
        int i;
        for (i = 0; i < s->x32; i++) {
            *(f32*)(s->x48 + i * 8 + 4) = -1.0f;
        }
    }
}
}
