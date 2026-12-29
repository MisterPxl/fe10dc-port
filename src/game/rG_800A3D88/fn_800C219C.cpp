#include "game/names.h"
#include "game/rG_800A3D88/types.h"

#pragma auto_inline off

extern "C" {

extern const char* lbl_80382650[][2];
extern u8 lbl_80382688[];
extern u8 lbl_803826D8[];
extern u8 lbl_80382728[];
extern u8 lbl_80382778[];
extern u8 lbl_80382790[];
extern const f32 lbl_804CD4B8;
extern void* lbl_804CB6B4;
extern void* lbl_804CB6B8;

struct Save1 { u8 pad[0x1BC8]; u8 lang; };
Save1* saveSystemBlockAddress();
int widescreenFlagGet();
void filePreloadByName(const char*, int);
void* sheetLoadWithPalette(const char*, int);
void sheetHandleRelease(void*);
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void statCardPanelsDraw(void*);
void compactStatCardPanelsDraw(void*);
f32 easeValue(int, f32, f32, f32, f32);
void nodeUnblock(void*);

static inline const char* TitleFile() {
    int lang = (s8)saveSystemBlockAddress()->lang;
    return lbl_80382650[lang][widescreenFlagGet()];
}

#if TARGET_PC
struct Title {
    u8 pad[0x30];
    s16 x, y, m34;
    u8 m36, m37, m38, m39;
    s16 m3a, m3c;
    u8 pad3e[2];
    f32 m40;
    u8 m44;
    u8 pad45[3];
    FE10_P32(void) m48;
    u8 m4c;
    u8 pad4d[3];
    s16 m50, m52;
    FE10_P32(void) m54;
    FE10_P32(void) m58;
    s16 m5c;
    u8 pad5e[2];
    FE10_P32(void) m60;
    FE10_P32(void) m64;
};
#else
struct Title {
    u8 pad[0x30];
    s16 x, y, m34;
    u8 m36, m37, m38, m39;
    s16 m3a, m3c;
    u8 pad3e[2];
    f32 m40;
    u8 m44;
    u8 pad45[3];
    void* m48;
    u8 m4c;
    u8 pad4d[3];
    s16 m50, m52;
    void* m54;
    void* m58;
    s16 m5c;
    u8 pad5e[2];
    void* m60;
    void* m64;
};
#endif

/* Tween process for a u8 field */
#if TARGET_PC
struct TweenB {
    u8 pad[0x30];
    int mode;
    FE10_P32(u8) p;
    u8 from, to;
    u8 pad3a[2];
    u32 t, n;
};
#else
struct TweenB {
    u8 pad[0x30];
    int mode;
    u8* p;
    u8 from, to;
    u8 pad3a[2];
    u32 t, n;
};
#endif

/* Tween process for an s16 field */
#if TARGET_PC
struct TweenS {
    u8 pad[0x30];
    int mode;
    FE10_P32(s16) p;
    s16 from, to;
    u32 t, n;
};
#else
struct TweenS {
    u8 pad[0x30];
    int mode;
    s16* p;
    s16 from, to;
    u32 t, n;
};
#endif









void gaugePanelFieldsInit(Title*);





#if TARGET_PC
struct Title2 {
    u8 pad[0x30];
    s16 m30;
    u8 m32, m33;
    FE10_P32(void) m34;
    FE10_P32(void) m38;
    u8 m3c, m3d;
    s16 m3e, m40, m42, m44, m46, m48, m4a, m4c;
    u8 pad4e[2];
    FE10_P32(void) m50;
};
#else
struct Title2 {
    u8 pad[0x30];
    s16 m30;
    u8 m32, m33;
    void* m34;
    void* m38;
    u8 m3c, m3d;
    s16 m3e, m40, m42, m44, m46, m48, m4a, m4c;
    u8 pad4e[2];
    void* m50;
};
#endif













#if TARGET_PC
struct Title3 {
    u8 pad[0x30];
    s16 x, y, m34;
    u8 m36, m37, m38;
    u8 pad39[3];
    FE10_P32(void) m3c;
    FE10_P32(void) m40;
};
#else
struct Title3 {
    u8 pad[0x30];
    s16 x, y, m34;
    u8 m36, m37, m38;
    u8 pad39[3];
    void* m3c;
    void* m40;
};
#endif

















struct Fl { u8 pad[0x1F]; u8 m1f; };







#define TWEEN_B(t, field, target, zero, cnt)                  \
    {                                                         \
        TweenB* p = (TweenB*)spriteCreateActive(lbl_80382778, t);    \
        p->mode = zero;                                       \
        p->p = &(t)->field;                                   \
        p->from = (t)->field;                                 \
        p->to = target;                                       \
        p->t = zero;                                          \
        p->n = cnt;                                           \
    }

#define TWEEN_X(t, target, zero, cnt)                         \
    {                                                         \
        TweenS* q = (TweenS*)spriteCreateActive(lbl_80382790, t);    \
        q->mode = 4;                                          \
        q->p = &(t)->x;                                       \
        q->from = (t)->x;                                     \
        q->to = target;                                       \
        q->t = zero;                                          \
        q->n = cnt;                                           \
    }







void gaugePanelFadeOutStart(Title* t) {
    int z = 0;
    int n = 0xE;
    TweenB* p = (TweenB*)spriteCreateActive(lbl_80382778, t);
    p->mode = z;
    u8* a = &t->m36;
    p->p = a;
    p->from = *a;
    p->to = z;
    p->t = z;
    p->n = n;
    switch (t->m37) {
    case 0:
        TWEEN_X(t, -0x5E, z, n);
        break;
    case 1:
        TWEEN_X(t, 0x1D4, z, n);
        break;
    }
}

void nameWindowFadeOutStart(Title3* t) {
    int z = 0;
    int n = 0xE;
    TweenB* p = (TweenB*)spriteCreateActive(lbl_80382778, t);
    p->mode = z;
    u8* a = &t->m36;
    p->p = a;
    p->from = *a;
    p->to = z;
    p->t = z;
    p->n = n;
    switch (t->m37) {
    case 0:
        TWEEN_X(t, -0x54, z, n);
        break;
    case 1:
        TWEEN_X(t, 0x1EC, z, n);
        break;
    }
}

}
