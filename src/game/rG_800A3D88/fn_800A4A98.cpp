#include "game/names.h"
/* fxSeqSeekToClipEnd: exact (round m2, m2-b): written as if (m == NULL || (s = m->m44) == NULL) return; (gives the bne-over-b). */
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
FE10_PROTO void fxSeqReplaceEntry(void*, void*, ptr32<const void>);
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
void* fxSeqPickTarget(Body* b);

void bcamSetExtraOffset(Body* b, const Vec3* v);

void fxSeqSetOwner(Body* b, Next* n);

void fxSeqOwnerPop(Body* b);

void fxSeqSetSlot(Body* b, s32 i, void* v);

void fxSeqJitterStart(Body* b, s16 a, s16 c, f32 f);

void fxSeqJitterClear(Body* b);

void fxSeqActorSetFlag8(Body* b, s32 on);

void fxSeqRetargetCamera(Body* b, u32 v, s32 c);

void fxSeqReplaceEntryById(void* a, void* b, void* c);

void procBCamActorInit(void* a, void* b, void* c);

void procBCamActorEnd(Body* b);

void* procBCamActorSpawn(void* parent);

void* procBCamActorFind();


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
void* fxEntryPtrAt(Arr4* a, s32 i);

void fxSoundCancelLoad(Arr4* a);


} // extern "C"


#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800A4A98.cpp ---- */
extern "C" {
// size 0x48 vs 0x4C: the original has beq-over-b for the inner null test.
static inline void Sub78_sync(Sub78* m) {
    Sub44* s = m->m44;
    if (s == NULL) {
        return;
    }
    m->m58 = s->v18;
}

void fxSeqSeekToClipEnd(Body* b) {
    Sub78* m = b->m78;
    Sub44* s;
    if (m == NULL || (s = m->m44) == NULL) return;
    m->m58 = s->v18;
}
}
