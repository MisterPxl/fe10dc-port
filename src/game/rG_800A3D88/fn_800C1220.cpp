#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rG_800A3D88/types.h"

#pragma auto_inline off

extern "C" {

extern const char* lbl_80382650[][2];
extern u8 lbl_80382688[];
extern u8 lbl_803826D8[];
extern u8 lbl_80382728[];
extern u8 lbl_80382778[];
extern u8 lbl_80382790[];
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

void gaugePanelFieldsInit(Title* t) {
    t->x = 0;
    t->y = 0;
    t->m34 = 0xC8;
    t->m36 = 0;
    t->m37 = 0;
    t->m3a = 0;
    t->m3c = 0;
    t->m40 = 0.0f;
    t->m44 = 0;
    t->m38 = 0;
    t->m48 = NULL;
    t->m4c = 0;
    t->m52 = 0;
    t->m50 = 0;
    t->m58 = NULL;
    t->m54 = NULL;
    t->m5c = 0;
    t->m60 = NULL;
    t->m64 = NULL;
    t->m39 = 0;
}

void gaugePanelFilesPreload(Title* t) {
    filePreloadByName(TitleFile(), 0x40);
    switch (t->m37) {
    case 0:
        t->x = -0x5E;
        t->y = 0x19;
        break;
    case 1:
        if (t->m39 == 0) {
            t->x = 0x1D4;
            t->y = 0x19;
        } else {
            t->x = 0x1D8;
            t->y = 0x130;
        }
        break;
    }
}

void gaugePanelSheetLoad(Title* t) {
    t->m64 = sheetLoadWithPalette(TitleFile(), 0x40);
}

void gaugePanelSheetRelease(Title* t) {
    if (t->m64 != NULL) {
        sheetHandleRelease(t->m64);
    }
}

void gaugePanelFieldsInit(Title*);

Title* gaugePanelSpawn(u8 a, void* parent) {
    Title* t = (Title*)procCreate(lbl_80382688, parent == NULL ? (void*)3 : parent);
    if (t != NULL) {
        gaugePanelFieldsInit(t);
    }
    t->m37 = a;
    return t;
}

void statCardPanelsFilesPreload() {
    filePreloadByName(TitleFile(), 0);
}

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

void statCardPanelsSheetLoad(Title2* t) {
    t->m50 = sheetLoadWithPalette(TitleFile(), 0x40);
}

void statCardPanelsFadeInStart(Title2* t) {
    TweenB* p = (TweenB*)spriteCreateActive(lbl_80382778, t);
    p->mode = 0;
    p->p = &t->m32;
    p->from = t->m32;
    p->to = 0xFF;
    p->t = 0;
    p->n = 0xC;
}

void statCardPanelsDrawSelect(Title2* t) {
#if TARGET_PC
    fe10_menu_begin(t, t, FE10_STAT_CARD);
#endif
    switch (t->m33) {
    case 0:
        statCardPanelsDraw(t);
        break;
    case 1:
        compactStatCardPanelsDraw(t);
        break;
    }
#if TARGET_PC
    fe10_menu_end();
#endif
}

void statCardPanelsFadeOutStart(Title2* t) {
    TweenB* p = (TweenB*)spriteCreateActive(lbl_80382778, t);
    p->mode = 0;
    p->p = &t->m32;
    p->from = t->m32;
    p->to = 0;
    p->t = 0;
    p->n = 0xE;
}

void statCardPanelsSheetRelease(Title2* t) {
    if (t->m50 != NULL) {
        sheetHandleRelease(t->m50);
    }
}

#if TARGET_PC
/* battleSceneNameWindowsStart uses the result (Gg* statCardPanelsSpawn(void*)): on the Wii r3 still holds the new process
   when this returns, arm64 happened to keep it in x0, x86-64 does not (rax: garbage, Linux, 1-1 battle) */
void* statCardPanelsSpawn(void* parent) {
#else
void statCardPanelsSpawn(void* parent) {
#endif
    Title2* t = (Title2*)procCreate(lbl_803826D8, parent == NULL ? (void*)3 : parent);
    if (t != NULL) {
        t->m30 = 0xC8;
        t->m32 = 0;
        t->m40 = -1;
        t->m3e = -1;
        t->m44 = -1;
        t->m42 = -1;
        t->m48 = -1;
        t->m46 = -1;
        t->m4c = -1;
        t->m4a = -1;
        t->m38 = NULL;
        t->m34 = NULL;
        t->m3d = 0;
        t->m3c = 0;
        t->m50 = NULL;
        t->m33 = 0;
    }
#if TARGET_PC
    return t;
#endif
}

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

void nameWindowFilesPreload(Title3* t) {
    filePreloadByName(TitleFile(), 0x40);
    switch (t->m37) {
    case 0:
        t->x = -0x54;
        t->y = 0x17A;
        break;
    case 1:
        t->x = 0x1EC;
        t->y = 0x17A;
        break;
    }
}

void nameWindowSheetLoad(Title3* t) {
    t->m40 = sheetLoadWithPalette(TitleFile(), 0x40);
}

void nameWindowSheetRelease(Title3* t) {
    if (t->m40 != NULL) {
        sheetHandleRelease(t->m40);
    }
}

Title3* nameWindowProcStart(u8 a, void* parent) {
    Title3* t = (Title3*)procCreate(lbl_80382728, parent == NULL ? (void*)3 : parent);
    if (t != NULL) {
        t->x = 0;
        t->y = 0;
        t->m34 = 0xC8;
        t->m36 = 0;
        t->m37 = 0;
        t->m38 = 0;
        t->m3c = NULL;
        t->m40 = NULL;
    }
    t->m37 = a;
    return t;
}

void valueEaseProcUpdateU8(TweenB* w) {
    int v;
    int m = w->mode;
    if (++w->t > w->n) {
        w->t = w->n;
    }
    if (w->t == 0) {
        v = w->from;
    } else {
        u32 n = w->n;
        if (w->t == n) {
            v = w->to;
        } else {
            v = easeValue(m, (f32)w->from, (f32)w->to, (f32)w->t, (f32)n);
        }
    }
    *w->p = v;
    if (w->t == w->n) {
        nodeUnblock(w);
    }
}

void valueEaseProcUpdateS16(TweenS* w) {
    int v;
    int m = w->mode;
    if (++w->t > w->n) {
        w->t = w->n;
    }
    if (w->t == 0) {
        v = w->from;
    } else {
        u32 n = w->n;
        if (w->t == n) {
            v = w->to;
        } else {
            v = easeValue(m, (f32)w->from, (f32)w->to, (f32)w->t, (f32)n);
        }
    }
    *w->p = v;
    if (w->t == w->n) {
        nodeUnblock(w);
    }
}

void* scriptVmGetCurrent() {
    return lbl_804CB6B4;
}

void scriptVmSetCurrent(void* v) {
    lbl_804CB6B4 = v;
}

struct Fl { u8 pad[0x1F]; u8 m1f; };

void scriptVmSetCurrentMarkPrev(void* v) {
    ((Fl*)lbl_804CB6B4)->m1f = 1;
    lbl_804CB6B4 = v;
}

void* scriptVmStatus() {
    return lbl_804CB6B8;
}

#if TARGET_PC
/* host: the VM state code (0, 5, 6) arrives as a p32arg window pointer from the C++ VM and as a
   plain small int from the m2c callers; keep the plain code so `scriptVmStatus() != 6` works */
void scriptVmSetStatus(void* v) {
    uintptr_t x = (uintptr_t)v;
    if (x >= fe10_win && x - fe10_win < 0x100) x -= fe10_win;
    lbl_804CB6B8 = (void*)x;
}
#else
void scriptVmSetStatus(void* v) {
    lbl_804CB6B8 = v;
}
#endif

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

void gaugePanelFadeInStart(Title* t) {
    int z = 0;
    int n = 0xC;
    TWEEN_B(t, m36, 0xFF, z, n);
    switch (t->m37) {
    case 0:
        TWEEN_X(t, 0x16, z, n);
        break;
    case 1:
        if (t->m39 == 0) {
            TWEEN_X(t, 0x160, z, n);
        } else {
            TWEEN_X(t, 0x140, z, n);
        }
        break;
    }
}


void nameWindowFadeInStart(Title3* t) {
    int z = 0;
    int n = 0xC;
    TWEEN_B(t, m36, 0xFF, z, n);
    switch (t->m37) {
    case 0:
        TWEEN_X(t, 0x10, z, n);
        break;
    case 1:
        TWEEN_X(t, 0x188, z, n);
        break;
    }
}


} // extern "C"
