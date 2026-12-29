#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

#pragma auto_inline off

extern "C" {

extern char lbl_803657E8[];
extern u8 lbl_80382550[];
extern const f32 lbl_804CD3B8;
extern const f32 lbl_804CD400;

void fn_80290DDC(char*, const char*, ...);
int fileTableFlagsOfName(char*);
void gActorSheetReplaceWithPaletteIndex(Mdl*, char*, int);
#if TARGET_PC
FE10_PROTO int fxEntryIndexForUnit(ChrData*, p32arg);
#else
int fxEntryIndexForUnit(ChrData*, int);
#endif
void* battleCamListAt(ChrData*, int);
int battleMotionIndexByName(const char*);
int fxEntityMotionStart(Chr*, int, int, int, int);
void gActorDestroy(void*);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
void gSceneDeferredCallAdd(void (*)(void*), void*);
void nodeDestroy(void*);
void nodeDestroyChildrenWithScript(Chr*, void*);
void fxEntityPoseRefresh(Chr*, int);
s16 floatToFixedS16(f32);
f32 fixedS16ToFloat(s16);
int gActorFindBoneByName(Mdl*, const char*);
int fxEntityJointPosition(Chr*, int, Vec*, int, int);
f32 battleParamValue(ChrData*, const char*);
void fn_80312654(void*, int, f32);
void fn_80312DB4(void*, Vec*, Vec*);
void fn_80313460(Vec*, Vec*, Vec*);
f32 battleSetupValue(const char*);
int gActorHasEventId(Mdl*, int);
u16 gActorEventSlotValue(Mdl*, int);
void effectSetPositionFromVec(void*, Vec*);
#if TARGET_PC
FE10_PROTO p32ret effectTaskFindById(int);
#else
int effectTaskFindById(int);
#endif
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(ChrData*, const char*);
#else
void* fxEntryHasNamedFlag(ChrData*, const char*);
#endif

static inline int HasAnimFile(ChrData* d, int i, char* buf) {
    if (d == NULL) {
        return 0;
    }
#if TARGET_PC
    fn_80290DDC(buf, lbl_803657E8 + 0x62, (const char*)(d->name), (const char*)(d->anims[i].name));
#else
    fn_80290DDC(buf, lbl_803657E8 + 0x62, d->name, d->anims[i].name);
#endif
    return fileTableFlagsOfName(buf) != 0x40000;
}

static inline int LoadAnim(Chr* c, int i) {
    char buf[0x40];
    if (c->mdl == NULL) {
        return 0;
    }
    if (c->data == NULL) {
        return 0;
    }
    if (!HasAnimFile(c->data, i, buf)) {
        return 0;
    }
    gActorSheetReplaceWithPaletteIndex(c->mdl, buf, (c->flags & 0x04000000) ? 0x20 : 0x40);
    c->mdl->flags &= ~0x800;
    return 1;
}

int fxEntityPaletteApplyByIndex(Chr* c, int i) {
    return LoadAnim(c, i);
}

int fxEntityPaletteApplyForUnit(
#if TARGET_PC
Chr* c, void* k
#else
Chr* c, int k
#endif
) {
    int i = 0;
    if (k != 0) {
        i = fxEntryIndexForUnit(c->data, k);
    }
    return LoadAnim(c, i);
}

void* fxEntitySlotEntry(Chr* c) {
    ChrData* d = c->data;
    if (d == NULL) {
        return NULL;
    }
    int i = (s8)c->m57;
    if (i < 0) {
        return NULL;
    }
    return battleCamListAt(d, i);
}

int fxEntityMotionStartByKey(Chr* c, const char* name, int a, u16 b) {
    return fxEntityMotionStart(c, battleMotionIndexByName(name), a, b, -1);
}


void fxEntitySetOffset(Chr* c, f32 x, f32 y, f32 z) {
    c->m44.x = x;
    c->m44.y = y;
    c->m44.z = z;
    fxEntityPoseRefresh(c, 1);
}

void fxEntitySetHeading(Chr* c, f32 a) {
    c->m58 = floatToFixedS16(a);
    fxEntityPoseRefresh(c, 1);
}

void fxEntitySetHeightOffset(Chr* c, f32 a) {
    c->m5a = floatToFixedS16(a);
    fxEntityPoseRefresh(c, 1);
}

#define ZERO_VEC(v) (*(u32*)&(v).x = 0, *(u32*)&(v).y = 0, *(u32*)&(v).z = 0)

Vec fxEntityBackOffset(Chr* c) {
    f32 m[12];
    Vec d;
    f32 z = battleSetupValue(lbl_803657E8 + 0x1D7);
    ZERO_VEC(d);
    d.z = -z;
    fn_80312654(m, 'y', lbl_804CD400 * fixedS16ToFloat(c->m58));
    fn_80312DB4(m, &d, &d);
    return d;
}

BOOL fxEntityIsRising(Chr* c) {
    Vec v = c->m44;
    return v.y > lbl_804CD3B8;
}

static inline int HasTag(Chr* c, int t) {
    if (c->mdl == NULL) {
        return 0;
    }
    return gActorHasEventId(c->mdl, t);
}

BOOL fxEntityEventValueOut(Chr* c, u16* out) {
    *out = 0;
    if (c->mdl == NULL) {
        return 0;
    }
    if (HasTag(c, 2)) {
        *out = gActorEventSlotValue(c->mdl, 2);
        return 1;
    }
    return 0;
}


int fxEntityNodeMatchesId(Chr* c, int t) {
    if (c->mdl == NULL) {
        return 0;
    }
    return gActorHasEventId(c->mdl, t);
}

#if TARGET_PC
struct View {
    u8 pad[0x30];
    FE10_P32(struct Ctx) ctx;
};
#else
struct View {
    u8 pad[0x30];
    struct Ctx* ctx;
};
#endif

#if TARGET_PC
struct Ctx {
    u8 pad[4];
    u16 m4;
    u8 pad6[0xA4 - 6];
    FE10_P32(Chr) a;
    int b;
};
#else
struct Ctx {
    u8 pad[4];
    u16 m4;
    u8 pad6[0xA4 - 6];
    Chr* a;
    int b;
};
#endif

void fxEntitySetEffectAtJoint(View* w) {
    Vec v;
    if (fxEntityJointPosition(w->ctx->a, w->ctx->b, &v, -1, 0) != 0) {
        Vec t = v;
        effectSetPositionFromVec(w, &t);
    }
}

void fxEntityClipSwitchCheck(View* w) {
    Ctx* x = w->ctx;
    Chr* c = x->a;
    if (c->data != NULL && x->m4 != 2) {
        Mdl* m = c->mdl;
        if (m != NULL) {
            m->flags &= ~8;
        }
    }
}

int fxEffectTaskFindFirst() {
    return effectTaskFindById(1);
}

BOOL fxEntityIsSlotValid(Chr* c) {
    return c->m5e >= 0;
}

BOOL fxEntityHasFlag40AndNamedFlag(Chr* c) {
    if ((c->m7c->flags & 0x40) && fxEntryHasNamedFlag(c->data, lbl_803657E8 + 0x325) != NULL) {
        return 1;
    }
    return 0;
}

BOOL fxEntityHasModel(Chr* c) {
    return c->data != NULL;
}

} // extern "C"
