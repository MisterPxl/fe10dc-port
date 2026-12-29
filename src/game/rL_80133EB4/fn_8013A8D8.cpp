#include "game/names.h"
#include "game/rL_80133EB4/map3d.h"
#pragma use_lmw_stmw on
extern "C" {
extern u8 lbl_804CB830;
extern u8 lbl_803EC898[];
extern u32 lbl_804CB5F4;
extern MapModel* lbl_804CB860;

extern void sceneryQuadNodeCull(QTNode*, QTNode*);
extern void sceneryUpdateVisibility(MapModel*);
extern void sceneryEntryUpdate(Mesh*, int, int);
extern void sceneCallbackRegister(int, int, void*, void*);
extern void sceneryOverlayDraw(void*);
extern void sceneryGroundScrollStep(MapModel*);
extern u8* gCameraGetActive(void);
extern void soundListenerLookAtSet(Vec*, Vec*, Vec*);
extern void fn_80312318(void*, f32);
extern void fn_80312654(void*, int, f32);
extern void fn_8031292C(void*, f32, f32, f32);
extern void fn_80312344(void*, void*);
extern void fn_80312378(void*, void*, void*);
extern void sceneryEntrySoundUpdate(void*, void*);
extern void soundPlayerRampSet0(f32,f32);
extern void soundPlayerRampSet1(f32,f32);
extern void soundListenerMaxVolumeDistanceRampSet(f32,f32);
extern void soundListenerUnitDistanceRampSet(f32,f32);
extern void soundListenerInteriorSizeRampSet(f32,f32);
extern u8* gLightAt(int);
extern u8* gLightFindByKind(u8*,int);
extern f32 lerpFloat(f32,f32,f32,f32);

struct Color{u8 r,g,b,a;};
extern Color lbl_80413BF8[];
extern Color lbl_80413BE8[];
struct Env { u8 pad[0x6a]; u8 x6a,x6b; f32 x6c,x70,x74; };

static inline f32 Lerp(u8 a,u8 b,int p){ return lerpFloat(a,b,100.0f,p); }
void sceneryLampLightingUpdate(MapModel* mm) {
    if (mm->flags & 0x40) {
        int total=0;
        int sum=0;
        int i;
        for(i=0;i<mm->nMesh;i++){
            Mesh* m=MeshAt(mm,i);
            if(m->group->flags&0x10000000){
                total+=0xff;
                if(!(m->flags&4)) sum+=((u8*)m)[0xcd];
            }
        }
        if(total>0){
            int p=sum*100/total;
            u8* l=gLightAt(0);
            if(l){
                {Color a=lbl_80413BF8[0];Color b=lbl_80413BF8[2];
                l[2]=Lerp(a.r,b.r,p); l[3]=Lerp(a.g,b.g,p); l[4]=Lerp(a.b,b.b,p);}
                l=gLightFindByKind(l,1);
                if(l){Color a=lbl_80413BE8[0];Color b=lbl_80413BE8[2];
                l[4]=Lerp(a.r,b.r,p); l[5]=Lerp(a.g,b.g,p); l[6]=Lerp(a.b,b.b,p);}
            }
        }
    }
}

#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(const char*);
#else
extern int residentSymbolFind(const char*);
#endif
extern int* residentDataFindByName(const char*);
extern int fn_80291188(const char*, const char*);
extern char lbl_803694D4[];
extern char lbl_8036969B[];
extern char lbl_803696A2[];
extern char lbl_80369673[];
#if TARGET_PC
struct SndMap { FE10_P32(char) name; u8 a, b; u8 pad[2]; f32 x, y, z; };
#else
struct SndMap { char* name; u8 a, b; u8 pad[2]; f32 x, y, z; };
#endif
struct Env2 { u8 pad[0x6A]; u8 a, b; f32 x, y, z; };
extern MapModel* sceneryRootGet(void);
extern int sceneryEntryIsBlocking(Mesh*);
extern int sceneryEntryIsDoorClass(Mesh*);
extern int sceneryEntryIsFlag1000Set(Mesh*);
extern int sceneryEntryIsClosed(Mesh*);
extern void sceneryRefreshTerrainAfterChange(MapModel*, int);
void sceneryTerrainRebuildRoofsOpen(void* a, int all) {
    Mesh* list[66];
    MapModel* mm = sceneryRootGet();
    if (mm) {
        int n = 0;
        int i;
        for (i = 0; i < mm->nMesh; i++) {
            Mesh* m = MeshAt(mm, i);
            if (sceneryEntryIsBlocking(m) && sceneryEntryIsDoorClass(m) == 0 && (all || sceneryEntryIsFlag1000Set(m) == 0) && sceneryEntryIsClosed(m)) {
                list[n++] = m;
                m->flags |= 8;
            }
        }
        sceneryRefreshTerrainAfterChange(mm, 0);
        for (i = 0; i < n; i++) list[i]->flags &= ~8;
    }
}
class QO;
#if TARGET_PC
struct Quake { u8 pad[0x30]; int x30, x34, x38, x3c; f32 x40; FE10_P32(QO) x44; };
#else
struct Quake { u8 pad[0x30]; int x30, x34, x38, x3c; f32 x40; QO* x44; };
#endif
struct QB { u8 pad[0x6C]; };
#if TARGET_PC
class QO : public QB { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08(Vec* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } };
#else
class QO : public QB { public: virtual void v08(Vec*); };
#endif
extern Vec lbl_803696C0;
#if TARGET_PC   /* float width of the definition: PowerPC registers hold both, host registers do not */
extern f64 fn_80295940(f64);
#else
extern f64 fn_80295940(f32);
#endif
extern void fn_803134A8(f32, Vec*, Vec*);
extern void fn_80312654(void*, int, f32);
extern void fn_80312DB4(void*, Vec*, Vec*);
extern void* sharedCameraViewMtx(void);
extern void fn_80312444(void*, void*);
extern u32 randStir(void);
extern void nodeUnblock(void*);
extern f32 lerpFloat(f32, f32, f32, f32);
/* Named literals: the build copies mapQuakeCameraShakeStep into the TU of the functions
 * below (inline copy); fresh literals there would shift that unit's pool. */
extern const f32 lbl_804CDEF8; /* 6.2831855f */
extern const f32 lbl_804CDEFC; /* 0.017453292f */
void mapQuakeCameraShakeStep(Quake* q) {
    u8 m0[0x30];
    u8 m1[0x30];
    Vec v = lbl_803696C0;
    q->x3c++;
    f32 s = fn_80295940(lerpFloat(0.0f, lbl_804CDEF8, q->x38, q->x3c));
    fn_803134A8(s * q->x40, &v, &v);
    fn_80312654(m0, 0x7A, lbl_804CDEFC * q->x34);
    fn_80312DB4(m0, &v, &v);
    fn_80312444(sharedCameraViewMtx(), m1);
    fn_80312DB4(m1, &v, &v);
    {
        Vec t = v;
        q->x44->v08(&t);
    }
    if (q->x3c >= q->x38) {
        q->x3c = 0;
        if (q->x30 > 0) q->x30--;
        if (q->x30 == 0) {
            nodeUnblock(q);
        } else {
            q->x34 = randStir() % 360;
        }
    }
}

#if TARGET_PC
struct SndEnv { FE10_BP32(void) name; FE10_BP32(char) snd; u8 a, b; u8 pad[2]; FE10_BEF32 px, py, pz; };   /* map sound table: big-endian file data */
#else
struct SndEnv { void* name; char* snd; u8 a, b; u8 pad[2]; Vec pos; };
#endif
#if TARGET_PC
extern FE10_PROTO char * fn_80291480(const char*, const char*);
#else
extern int fn_80291480(const char*, const char*);
#endif
extern Mesh* sceneryNthEntryByFlags(MapModel*, int, u32, u32);
#if TARGET_PC   /* sceneryEntryCenter returns its struct by value on the host (arm64: registers / x8, not an out pointer) */
#ifndef FE10_SRET_fn_801CA5D4
#define FE10_SRET_fn_801CA5D4
struct fe10_ret_fn_801CA5D4 { f32 x, y, z; };
extern "C" fe10_ret_fn_801CA5D4 fe10_sret_fn_801CA5D4(Mesh*) FE10_ASM_SYM("fn_801CA5D4");
#define fn_801CA5D4(o, ...) ((void)(*(fe10_ret_fn_801CA5D4*)(o) = fe10_sret_fn_801CA5D4(__VA_ARGS__)))
#endif
#else
extern void sceneryEntryCenter(Vec*, Mesh*);
#endif
extern void sceneryEntrySoundStart(f32, void*, u8, char*, u8, Vec*, void*);
void mapLoadEnvSoundData(MapModel* mm, void* arg) {
    SndEnv* found[0x10];
    Vec pos;
    int fire;
    char* s;
    u8* out;
    int n;
    SndEnv** w2;
    char* name;
    const char* f;
    int c;
    SndEnv* e;
    int i;
    SndEnv** w;
    int i2;
    SndEnv* e2;
    u8 b;
    Mesh* m;
    f32 vol;
    name = mm->name;
    if (name && mm->xb1 != 3) {
        w = found;
        n = 0;
        f = lbl_803694D4 + 0x19F;
        if (residentSymbolFind(f)) {
            int* d = residentDataFindByName(f);
#if TARGET_PC
            c = fe10_ld32(d);
#else
            c = *d;
#endif
            e = (SndEnv*)(d + 1);
            for (i = 0; i < c; i++, e++) {
                if (e->name && fn_80291188((char*)e->name, name) == 0) {
                    *w++ = e;
                    n++;
                }
            }
        }
        w2 = found;
        out = (u8*)mm->lights;
        fire = 0;
        for (i2 = 0; i2 < n; w2++, out += 0x18, i2++) {
            e2 = *w2;
            m = 0;
            vol = 1.0f;
#if TARGET_PC
            pos.x = e2->px; pos.y = e2->py; pos.z = e2->pz;
#else
            pos = e2->pos;
#endif
            b = e2->b;
            if (e2->snd && residentSymbolFind(e2->snd)) {
                s = e2->snd;
                if ((char*)fn_80291480(s, lbl_803694D4 + 0x1AC) == s) {
                    m = sceneryNthEntryByFlags(mm, fire++, 0x10000000, 0x10);
                    if (m == 0) continue;
                    vol = 0.0f;
                    {
                        Vec t;
                        sceneryEntryCenter(&t, m);
                        pos = t;
                    }
                }
                {
                    Vec t2 = pos;
                    sceneryEntrySoundStart(vol, out, e2->a, e2->snd, b, &t2, arg);
                }
#if TARGET_PC
                *(u32*)(out + 0x14) = fe10_c32((const void*)(m));
#else
                *(Mesh**)(out + 0x14) = m;
#endif
            }
        }
    }
}
}
