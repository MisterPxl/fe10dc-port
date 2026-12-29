#include "game/names.h"
#include "game/rG_800A3D88/types.h"

extern "C" {

extern const f32 lbl_804CD298;
extern u8 lbl_80382138[];

void* procCreate(void*, void*);
void* procFindByScript(void*);
void nodeDestroy(void*);
void gActorDestroy(void*);
u32 randStir();
void cameraAnglesFromDirection(void*);
#if TARGET_PC
FE10_PROTO ptr32<void> battleMotionIndexByName(void*);
#else
void* battleMotionIndexByName(void*);
#endif
#if TARGET_PC
FE10_PROTO void fxSeqReplaceEntry(void*, void*, i32arg);
#else
void fxSeqReplaceEntry(void*, void*, void*);
#endif
void fxSeqActorCreate(void*, void*, void*);
void soundRequestsFlushOne(void*);

struct Vec3 {
    f32 x, y, z;
};

struct Sub44 {
    u8 pad[0x18];
    s32 v18;
};

#if TARGET_PC
struct Sub78 {
    u32 flags;
    u8 pad4[0x44 - 4];
    FE10_P32(Sub44) m44;
    u8 pad48[0x58 - 0x48];
    f32 m58;
};
#else
struct Sub78 {
    u32 flags;
    u8 pad4[0x44 - 4];
    Sub44* m44;
    u8 pad48[0x58 - 0x48];
    f32 m58;
};
#endif

struct Sub80 {
    u8 pad[0x30];
    u8 m30;
};

#if TARGET_PC
struct Next {
    u8 pad[0x80];
    FE10_P32(void) next;
};
#else
struct Next {
    u8 pad[0x80];
    void* next;
};
#endif

#if TARGET_PC
struct Body {
    u8 pad[0x3C];
    Vec3 pos;
    u8 pad48[0x72 - 0x48];
    u16 m72;
    u8 pad74[0x78 - 0x74];
    FE10_P32(Sub78) m78;
    FE10_P32(void) m7c;
    FE10_P32(Sub80) m80;
    u8 pad84[0x88 - 0x84];
    s16 m88, m8a, m8c, m8e;
    f32 m90;
    FE10_P32(void) m94;
    FE10_P32(Next) m98;
    u8 pad9c[0xA0 - 0x9C];
    FE10_P32(void) mA0[1];
};
#else
struct Body {
    u8 pad[0x3C];
    Vec3 pos;
    u8 pad48[0x72 - 0x48];
    u16 m72;
    u8 pad74[0x78 - 0x74];
    Sub78* m78;
    void* m7c;
    Sub80* m80;
    u8 pad84[0x88 - 0x84];
    s16 m88, m8a, m8c, m8e;
    f32 m90;
    void* m94;
    Next* m98;
    u8 pad9c[0xA0 - 0x9C];
    void* mA0[1];
};
#endif

void* fxSeqPickTarget(Body* b) {
    Next* n = b->m98;
    if (n == NULL) {
        return NULL;
    }
    switch (b->m72 & 0xE000) {
    case 0x0000:
    case 0x4000:
    case 0x8000:
    case 0xA000:
        return n;
    case 0x2000:
        return n->next;
    case 0x6000:
        return b->m94;
    }
    return NULL;
}

void bcamSetExtraOffset(Body* b, const Vec3* v) {
    b->pos = *v;
}

void fxSeqSetOwner(Body* b, Next* n) {
    void* o = b->m94;
    b->m98 = n;
    if (o == NULL) {
        b->m94 = n;
    }
}

void fxSeqOwnerPop(Body* b) {
    Next* n = b->m98;
    if (n != NULL) {
        b->m98 = (Next*)n->next;
    }
}

void fxSeqSetSlot(Body* b, s32 i, void* v) {
    b->mA0[i] = v;
}

void fxSeqJitterStart(Body* b, s16 a, s16 c, f32 f) {
    if (b->m88 >= 0 || c <= 0) {
        b->m88 = c;
        b->m8a = a;
        b->m8c = 0;
        b->m90 = f;
        b->m8e = randStir() % 360;
    }
}

void fxSeqJitterClear(Body* b) {
    b->m88 = 0;
    b->m8a = 0;
    b->m8c = 0;
    b->m90 = lbl_804CD298;
    b->m8e = 0;
}

void fxSeqActorSetFlag8(Body* b, s32 on) {
    Sub78* m = b->m78;
    if (m != NULL) {
        if (on) {
            m->flags |= 8;
        } else {
            m->flags &= ~8;
        }
    }
}

void fxSeqRetargetCamera(Body* b, u32 v, s32 c) {
    Sub80* m = b->m80;
    if (m != NULL && v != m->m30) {
        if (c) {
            cameraAnglesFromDirection(m);
        }
        if (v) {
            b->m80->m30 = 1;
        } else {
            b->m80->m30 = 0;
        }
    }
}

void fxSeqReplaceEntryById(void* a, void* b, void* c) {
    fxSeqReplaceEntry(a, b, battleMotionIndexByName(c));
}

void procBCamActorInit(void* a, void* b, void* c) {
    fxSeqActorCreate(a, b, c);
}

void procBCamActorEnd(Body* b) {
    nodeDestroy(b->m80);
    b->m80 = NULL;
    gActorDestroy(b->m78);
    b->m78 = NULL;
    b->m7c = NULL;
}

void* procBCamActorSpawn(void* parent) {
    return procCreate(lbl_80382138, parent);
}

void* procBCamActorFind() {
    return procFindByScript(lbl_80382138);
}

#if TARGET_PC
struct Arr4 {
    FE10_P32(void) m0;
    FE10_P32(void) m4[1];
};
#else
struct Arr4 {
    void* m0;
    void* m4[1];
};
#endif

void* fxEntryPtrAt(Arr4* a, s32 i) {
    return a->m4[i];
}

void fxSoundCancelLoad(Arr4* a) {
    if (a->m4[0] != NULL) {
        soundRequestsFlushOne(a);
    }
}

} // extern "C"
