#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Battle scene setup once the models are ready.
extern "C" {
#if TARGET_PC
struct Ev { u8 p[0x32]; u8 m32; u8 p33[0x54 - 0x33]; FE10_P32(struct Res) m54; };
#else
struct Ev { u8 p[0x32]; u8 m32; u8 p33[0x54 - 0x33]; struct Res* m54; };
#endif
struct Res { u8 m8pad[8]; u8 m8; u8 m9; };
#if TARGET_PC
struct ChI { u8 p[0x50]; u32 m50; u8 p54[0x78 - 0x54]; FE10_P32(void) m78; FE10_P32(void) m7c; FE10_P32(ChI) m80; };
#else
struct ChI { u8 p[0x50]; u32 m50; u8 p54[0x78 - 0x54]; void* m78; void* m7c; ChI* m80; };
#endif
#if TARGET_PC   /* battle proc: Wii layout, 32-bit pointer slots */
struct Bat44 { u8 p[0x80]; FE10_P32(void) m80; };
struct Bat {
    u8 p[0x30];
    FE10_P32(Ev) m30;
    FE10_P32(void) m34;
    FE10_P32(void) m38;
    FE10_P32(ChI) e[2];
    FE10_P32(Bat44) m44;
};
#else
struct Bat {
    u8 p[0x30];
    Ev* m30;
    void* m34;
    void* m38;
    ChI* e[2];
    struct { u8 p[0x80]; void* m80; }* m44;
};
#endif
extern char lbl_803653B8[];
void battleMapActorShow(Ev*);
void battleSkyShow(void*);
void battleSkyHide(void*);
int fxEntityHasModel(ChI*);
void effectStateReset(ChI*);
void fxEntityStartPositionSet(ChI*, int, f32);
void freeCameraOffsetSet(void*, f32, f32, f32);
f32 battleSetupValue(const char*);
void fxEntitySetHeightOffset(ChI*, f32);
void battleMapActorWeatherHeightShift(Ev*, f32);
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(void*, const char*);
#else
void* fxEntryHasNamedFlag(void*, const char*);
#endif
void battleMapActorFollowMatrix(Ev*, ChI*);
static inline ChI* At(Bat* b, int i) { if (i < 0) return NULL; return b->e[i]; }
#define ADV(q) (q = (Bat*)((u8*)q + 4))
static inline ChI* At2(Bat* q, int i) { if (i < 0) return NULL; return q->e[0]; }
void battleSceneStageSetup(Bat* b) {
/*P*/
ChI* a;
int i;
Bat* q;
u8 m;
void* w;
ChI* o;
/*E*/
    battleMapActorShow(b->m30);
    battleSkyShow(b->m34);
    battleSkyHide(b->m38);
    int m2 = b->m30->m32;
    m = m2;
    for (q = b, i = 0; i < 2; i++, ADV(q)) {
        a = At2(q, i);
        o = At(b, 1 - i);
        if (!fxEntityHasModel(a) || !fxEntityHasModel(o)) o = NULL;
        effectStateReset(a);
        fxEntityStartPositionSet(a, m, 0.0f);
        a->m80 = o;
    }
    w = b->m44->m80;
    if (w != NULL) freeCameraOffsetSet(w, 0.0f, 0.0f, 0.0f);
    Res* r = b->m30->m54;
    if (r != NULL) {
        f32 t = (int)r->m9;
        if (0.0f == t) t = battleSetupValue(lbl_803653B8 + 0xB);
        switch (b->m30->m32) {
        case 2:
        case 3:
            for (q = b, i = 0; i < 2; i++, ADV(q)) {
                if (fxEntityHasModel(At2(q, i))) fxEntitySetHeightOffset(At2(q, i), t);
            }
            battleMapActorWeatherHeightShift(b->m30, t);
            if (w != NULL) freeCameraOffsetSet(w, 0.0f, t, 0.0f);
            break;
        }
        for (q = b, i = 0; i < 2; i++, ADV(q)) {
            if (fxEntityHasModel(At2(q, i))) {
                if (r->m8 & 1) At2(q, i)->m50 |= 0x2000;
                else At2(q, i)->m50 &= ~0x2000;
                if (fxEntryHasNamedFlag(At2(q, i)->m78, lbl_803653B8 + 0x14)) battleMapActorFollowMatrix(b->m30, At2(q, i));
            }
        }
    }
}
}
