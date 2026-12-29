#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct MFlags {
    u32 pad28 : 4;
    u32 b27 : 1;
    u32 pad23 : 4;
    u32 b22 : 1;
    u32 pad21 : 1;
    u32 b20 : 1;
    u32 b19 : 1;
    u32 pad12 : 7;
    u32 b11 : 1;
    u32 pad0 : 11;
} MFlags;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct MFlags {
    u32 pad0 : 11;
    u32 b11 : 1;
    u32 pad12 : 7;
    u32 b19 : 1;
    u32 b20 : 1;
    u32 pad21 : 1;
    u32 b22 : 1;
    u32 pad23 : 4;
    u32 b27 : 1;
    u32 pad28 : 4;
} MFlags;
#endif

typedef struct MInner {
    u8 pad[0xB8];
    union {
        MFlags f;
        u32 w;
    };
} MInner;

#if TARGET_PC
typedef struct MOuter {
    u8 pad[0x10];
    FE10_P32(MInner) in;
} MOuter;
#else
typedef struct MOuter {
    u8 pad[0x10];
    MInner* in;
} MOuter;
#endif

typedef struct MRect {
    u8 x0;
    u8 pad1[3];
    u8 x4, x5, x6, x7;
} MRect;

extern void* gActorOwnerMeshData(void* p);
#if TARGET_PC
#if TARGET_PC
extern FE10_PROTO int gModelMaterialHookAddByName(void* a, const char*, void*, void*);
#else
extern FE10_PROTO void gModelMaterialHookAddByName(void* a, p32arg, p32arg, p32arg);
#endif
#if TARGET_PC
extern FE10_PROTO void gModelMaterialHookRemoveByName(void* a, const char*, void*);
#else
extern FE10_PROTO void gModelMaterialHookRemoveByName(void* a, p32arg, p32arg);
#endif
#else
extern void gModelMaterialHookAddByName(void* a, int b, int c, int d);
extern void gModelMaterialHookRemoveByName(void* a, int b, int c);
#endif
extern void gAnimSetTime(void* p, f32 v);
extern void gActorPoseUpdate(void* p);
extern void* sceneryRootGet(void);
extern void sceneryLampLightingUpdate(void* p);
extern void sceneryApplyWeather(void* p);
extern void gActorSetRgb(void* p, u8 r, u8 g, u8 b);
extern void gActorSetAlpha(void* p, u8 a);
extern void fn_80312344(void* a, void* b);

#if TARGET_PC
int entryNodeOverrideSetByName(u8* p, const char* a, void* b, void* c) {
    return gModelMaterialHookAddByName(gActorOwnerMeshData(p + 4), a, b, c);
}
#else
void entryNodeOverrideSetByName(u8* p, int a, int b, int c) {
    gModelMaterialHookAddByName(gActorOwnerMeshData(p + 4), a, b, c);
}
#endif

void entryNodeOverrideRemoveByName(
#if TARGET_PC
u8* p, const char* a, void* b
#else
u8* p, int a, int b
#endif
) {
    gModelMaterialHookRemoveByName(gActorOwnerMeshData(p + 4), a, b);
}

u32 sceneryEntryIsFlag200Set(MOuter* m) {
    return m->in->f.b22;
}

u32 sceneryEntryIsBlocking(MOuter* m) {
    MInner* in = m->in;
    if (in->w & 0x10) {
        return 0;
    }
    if (in->w & 0x800) {
        return 1;
    }
    return in->f.b19;
}

u32 sceneryEntryIsFlag1000Set(MOuter* m) {
    return m->in->f.b19;
}

u32 sceneryEntryIsDoorClass(MOuter* m) {
    MInner* in = m->in;
    if (in->w & 0x10) {
        return 0;
    }
    return in->f.b11;
}

BOOL sceneryEntryIsOpen(MRect* r) {
    return (r->x0 & 0xC) != 0;
}

BOOL sceneryEntryIsClosed(MRect* r) {
    return (r->x0 & 0xC) == 0;
}

BOOL sceneryEntryRectContains(MRect* r, int x, int y) {
    if (x >= (s8)r->x4 && x <= (s8)r->x6 && y >= (s8)r->x5 && y <= (s8)r->x7) {
        return TRUE;
    }
    return FALSE;
}

void sceneryEntryAnimClampZero(u8* p) {
    gAnimSetTime(p + 0x14, 0.0f);
    gActorPoseUpdate(p + 0x14);
}

void sceneryEntryAnimClampEnd(u8* p) {
    gAnimSetTime(p + 0x14, -1.0f);
    gActorPoseUpdate(p + 0x14);
}

void sceneryEntrySetLampLevel(u8* p, u8 a, int b) {
    p[0xCD] = a;
    if (b != 0) {
        void* m = sceneryRootGet();
        if (m != NULL) {
            sceneryLampLightingUpdate(m);
            sceneryApplyWeather(m);
        }
    }
}

void scenerySetRGBA(
#if TARGET_PC
u8* p, fe10_rgba cv
#else
u8* p, u8* c
#endif
) {
#if TARGET_PC
    u8* c = (u8*)&cv;
#endif
    u8* t = p + 0x14;
    gActorSetRgb(t, c[0], c[1], c[2]);
    gActorSetAlpha(t, c[3]);
}

void sceneryEntrySetAlpha(u8* p, u8 a) {
    gActorSetAlpha(p + 0x14, a);
}

void sceneryEntrySetVisible(MRect* r, int a) {
    if (a != 0) {
        r->x0 &= ~4;
    } else {
        r->x0 |= 4;
    }
}

void sceneryEntrySetRejected(MRect* r, int a) {
    if (a != 0) {
        r->x0 |= 0x40;
    } else {
        r->x0 &= ~0x40;
    }
}

void sceneryEntryMatrixGet(u8* p, void* a) {
    fn_80312344(a, p + 0x24);
}

}
