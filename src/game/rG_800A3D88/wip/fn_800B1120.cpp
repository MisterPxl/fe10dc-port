#include "game/names.h"
// WIP, does not match: 29 lines: nm, i, b and w ranks.
#include "game/rG_800A3D88/types.h"

// Battle character: load the model files named by its data entry.
extern "C" {
struct Bone { u8 p[0xC]; u32 mC; u8 p10[0xEC - 0x10]; u32 ec; };
#if TARGET_PC
struct MdlB { u32 flags; u8 p4[0x88 - 4]; FE10_P32(void) m88; };
#else
struct MdlB { u32 flags; u8 p4[0x88 - 4]; void* m88; };
#endif
#if TARGET_PC
struct Data { u8 p[4]; FE10_P32(const char) name; };
#else
struct Data { u8 p[4]; const char* name; };
#endif
#if TARGET_PC
struct ChrL {
    u8 p[0x30];
    FE10_P32(MdlB) mdl;
    FE10_P32(void) m34;
    u8 p38[0x50 - 0x38];
    u32 m50;
    u8 p54[0x60 - 0x54];
    u8 m60;
    u8 p61[0x78 - 0x61];
    FE10_P32(Data) data;
};
#else
struct ChrL {
    u8 p[0x30];
    MdlB* mdl;
    void* m34;
    u8 p38[0x50 - 0x38];
    u32 m50;
    u8 p54[0x60 - 0x54];
    u8 m60;
    u8 p61[0x78 - 0x61];
    Data* data;
};
#endif
#if TARGET_PC
struct EyeP { u8 p[0x30]; FE10_P32(void) m30; FE10_P32(ChrL) m34; int m38; s8 m3c; u8 p3d[0x44 - 0x3D]; f32 m44, m48; u8 p4c[4]; s16 m50, m52, m54; u16 m56; };
#else
struct EyeP { u8 p[0x30]; void* m30; ChrL* m34; int m38; s8 m3c; u8 p3d[0x44 - 0x3D]; f32 m44, m48; u8 p4c[4]; s16 m50, m52, m54; u16 m56; };
#endif
extern char lbl_803657E8[];
extern const char* lbl_80382538[6];
extern u8 lbl_80382550[];
#define S(a) (lbl_803657E8 + ((a) - 0x803657E8))
long long OSGetTime();
int fn_80290DDC(char*, const char*, ...);
int fileTableFlagsOfName(const char*);
void fxEntityRelease(ChrL*);
void* fileLoadByName(const char*, int);
MdlB* gActorCreate();
void gActorMaterialsReplaceMode(MdlB*, const char*, int);
void gActorSkeletonReplaceMode(MdlB*, const char*, int);
void gActorBuffersAllocate(MdlB*);
void gActorMeshPartsSetFlags(MdlB*, int);
void gActorSetAltAlpha(MdlB*, int);
void* gActorOwnerMeshData(MdlB*);
#if TARGET_PC
FE10_PROTO void gModelMaterialHookAddByName(void*, const char*, void*, p32arg);
#else
void gModelMaterialHookAddByName(void*, const char*, void*, int);
#endif
void fxAlphaUpdateOnIfFlag2000(void*, void*);
void fxAlphaUpdateOffIfFlag2000(void*, void*);
void fxMaterialTexAnimApply(void*);
void gActorSetDrawPriority(MdlB*, int);
void gActorLightGroupSet(MdlB*, int);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(Data*, const char*);
#else
void* fxEntryHasNamedFlag(Data*, const char*);
#endif
f32 battleParamValue(Data*, const char*);
u8 floatToFixedS8(f32);
void* procBMapActorFind();
int gActorFindBoneByName(MdlB*, const char*);
void* gActorOwnerSkeleton(MdlB*);
Bone* gAnimSkeletonNodeAt(void*, int);
EyeP* procCreate(void*, void*);
f32 battleSetupValue(const char*);
void fxFootprintPoolCreate(EyeP*);
void fxEntityPoseRefresh(ChrL*, int);
static inline int Flag(ChrL* c) {
    int f = 0x40;
    if (c->m50 & 0x4000000) f = 0x20;
    return f;
}
static inline const char* Nm(int i, const char** q) {
    if (i < 0 || i >= 6) return NULL;
    return *q;
}
static inline Bone* Find(ChrL* c, const char* n) {
    int k = gActorFindBoneByName(c->mdl, n);
    if (k < 0) return NULL;
    return gAnimSkeletonNodeAt(gActorOwnerSkeleton(c->mdl), k);
}
static inline BOOL Exists(ChrL* c, char* buf) {
    if (c->data == NULL) return 0;
#if TARGET_PC
    fn_80290DDC(buf, S(0x8036583B), (const char*)(c->data->name));
#else
    fn_80290DDC(buf, S(0x8036583B), c->data->name);
#endif
    return fileTableFlagsOfName(buf) != 0x40000;
}
#pragma use_lmw_stmw on
int fxEntityLoad(ChrL* c) {
    char buf[0x40];
const char** nm;
Bone* b;
int i;
u32 w;
int n;
int j;
const char** nm2;
EyeP* e;
void* eye;

    OSGetTime();
    if (c->data == NULL) return 0;
    if (!Exists(c, buf)) return 0;
    fxEntityRelease(c);
    c->m34 = fileLoadByName(buf, c->m50 & 0x4000000 ? 0x20 : 0x40);
    c->mdl = gActorCreate();
    c->mdl->flags |= 0x800;
    c->mdl->flags |= 0x40000;
#if TARGET_PC
    fn_80290DDC(buf, S(0x80365873), (const char*)(c->data->name));
#else
    fn_80290DDC(buf, S(0x80365873), c->data->name);
#endif
    gActorMaterialsReplaceMode(c->mdl, buf, c->m50 & 0x4000000 ? 0x20 : 0x40);
#if TARGET_PC
    fn_80290DDC(buf, S(0x80365881), (const char*)(c->data->name));
#else
    fn_80290DDC(buf, S(0x80365881), c->data->name);
#endif
    gActorSkeletonReplaceMode(c->mdl, buf, c->m50 & 0x4000000 ? 0x20 : 0x40);
    gActorBuffersAllocate(c->mdl);
    gActorMeshPartsSetFlags(c->mdl, 0x100);
    gActorSetAltAlpha(c->mdl, 0xFF);
    gModelMaterialHookAddByName(gActorOwnerMeshData(c->mdl), 0, fxAlphaUpdateOnIfFlag2000, 2);
    gModelMaterialHookAddByName(gActorOwnerMeshData(c->mdl), 0, fxAlphaUpdateOffIfFlag2000, 4);
    c->mdl->m88 = c;
    gModelMaterialHookAddByName(gActorOwnerMeshData(c->mdl), S(0x80365892), fxMaterialTexAnimApply, 2);
    gActorSetDrawPriority(c->mdl, 0x87);
    gActorLightGroupSet(c->mdl, 2);
    if (fxEntryHasNamedFlag(c->data, S(0x80365898))) c->m50 |= 2;
    else c->m50 &= ~2;
    c->m60 = floatToFixedS8(battleParamValue(c->data, S(0x8036589F)));
    eye = procBMapActorFind();
    if (eye != NULL) {
        for (nm = lbl_80382538, i = 0; i < 6; i++, nm++) {
            b = Find(c, Nm(i, nm));
            if (b != NULL) {
                e = procCreate(lbl_80382550, c);
                w = b->ec >> 20;
                e->m30 = eye;
                e->m34 = c;
                e->m44 = battleSetupValue(S(0x803657E8));
                e->m48 = battleSetupValue(S(0x803657F3));
                e->m54 = (int)battleSetupValue(S(0x803657FE));
                e->m52 = (int)battleSetupValue(S(0x80365805));
                e->m56 = w;
                n = 0;
                for (nm2 = lbl_80382538, j = 0; j < 6; j++, nm2++) {
                    if (Find(c, Nm(j, nm2)) != NULL) n++;
                }
                e->m3c = n;
                e->m50 = i;
                e->m38 = 0;
                fxFootprintPoolCreate(e);
            }
        }
    }
    b = Find(c, S(0x803658AA));
    if (b != NULL) b->mC |= 0x20000000;
    fxEntityPoseRefresh(c, 0);
    OSGetTime();
    return 1;
}
}
