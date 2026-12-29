#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* base / preparation menu pages */
#if TARGET_PC
typedef struct BLink {
    f32 x, y;         /* 0x00 */
    s8 next[4];       /* 0x08 */
    s8 x0C;           /* 0x0C */
    u8 type;          /* 0x0D */
    u8 pad0E[2];
    FE10_P32(const char) help; /* 0x10 */
} BLink;
#else
typedef struct BLink {
    f32 x, y;         /* 0x00 */
    s8 next[4];       /* 0x08 */
    s8 x0C;           /* 0x0C */
    u8 type;          /* 0x0D */
    u8 pad0E[2];
    const char* help; /* 0x10 */
} BLink;
#endif

typedef struct BPage {
    BLink e[27];
} BPage;

#if TARGET_PC
typedef struct BData {
    u8 pad[8];
    s16 t;      /* 0x08 */
    s8 page;    /* 0x0A */
    u8 pad0B;
    int sel;    /* 0x0C */
    int dir;    /* 0x10 */
    u8 pad14[0x20 - 0x14];
    u8 alpha;   /* 0x20 */
    u8 pad21[3];
    f32 x;      /* 0x24 */
    f32 y;      FE10_P32(void) items[6]; FE10_P32(u8) unit;   FE10_P32(void) x48;
    FE10_P32(void) x4C;
    FE10_P32(void) x50;
    FE10_P32(void) x54;
    u8 pad58[0x68 - 0x58];
    FE10_P32(void) x68;
} BData;
#else
typedef struct BData {
    u8 pad[8];
    s16 t;      /* 0x08 */
    s8 page;    /* 0x0A */
    u8 pad0B;
    int sel;    /* 0x0C */
    int dir;    /* 0x10 */
    u8 pad14[0x20 - 0x14];
    u8 alpha;   /* 0x20 */
    u8 pad21[3];
    f32 x;      /* 0x24 */
    f32 y;      /* 0x28 */
    void* items[6]; /* 0x2C */
    u8* unit;   /* 0x44 */
    void* x48;
    void* x4C;
    void* x50;
    void* x54;
    u8 pad58[0x68 - 0x58];
    void* x68;
} BData;
#endif

#if TARGET_PC
typedef struct BProc {
    u8 pad[0x30];
    FE10_P32(BData) d;
} BProc;
#else
typedef struct BProc {
    u8 pad[0x30];
    BData* d;
} BProc;
#endif

extern BPage lbl_8038A038[];
extern u8 lbl_803CAB38[];
extern char lbl_8036E118[];
extern void cursorMoveToUnit(u8* u, int a);
extern u8* gameDataSettingsPtr(void* p);
extern void faceReleaseAlt(void* p);
extern void nodeDestroy(void* p);
extern void gameHeapFree(void* p);
extern void soundSfxStart(const char* s, f32 v);
extern f32 easeValue(int a, f32 x, f32 y, f32 t, f32 d);
extern void nodeUnblock(void* p);

void procXinfoDtor(BProc* p) {
    u8 pg;
    u8* u;
    BData* d = p->d;
    cursorMoveToUnit(d->unit, 1);
    pg = d->page;
    gameDataSettingsPtr(lbl_803CAB38)[0x20] = pg;
    u = d->unit;
#if TARGET_PC
    *(u32*)(gameDataSettingsPtr(lbl_803CAB38) + 0x24) = fe10_c32((const void*)(u));
#else
    *(u8**)(gameDataSettingsPtr(lbl_803CAB38) + 0x24) = u;
#endif
    if (d->x48 != NULL) {
        faceReleaseAlt(d->x48);
    }
    if (d->x4C != NULL) {
        nodeDestroy(d->x4C);
        d->x4C = NULL;
    }
    if (d->x50 != NULL) {
        nodeDestroy(d->x50);
        d->x50 = NULL;
    }
    if (d->x54 != NULL) {
        nodeDestroy(d->x54);
        d->x54 = NULL;
    }
    if (d->x68 != NULL) {
        nodeDestroy(d->x68);
        d->x68 = NULL;
    }
    gameHeapFree(d);
}

BOOL unitInfoMenuEntryEnabled(BData* d, int i) {
    BLink* e = &lbl_8038A038[d->page].e[i];
    u8 t = e->type;
    if (t >= 2 && t <= 8) {
        int want = t - 2;
        int n = 0;
        int k;
        for (k = 0; k < 7; k++) {
            if (*(u32*)(d->unit + k * 0x28 + 0x1BC) != 0) {
                n++;
            }
            if (n - 1 == want) {
                return TRUE;
            }
        }
        return FALSE;
    }
    if (t >= 10 && t <= 15) {
        return d->items[t - 10] != NULL;
    }
    if (t == 16) {
#if TARGET_PC
        return (u16)(*(u16*)(((u8*)fe10_p32(*(u32*)(d->unit + 0xF0))) + 0xEE) & 0x10) != 0;
#else
        return (u16)(*(u16*)(*(u8**)(d->unit + 0xF0) + 0xEE) & 0x10) != 0;
#endif
    }
    return TRUE;
}

void xinfoStep(BProc* p) {
    p->d->t = 7;
}

void xinfoPageSlideOutStep(BProc* p) {
    BData* d = p->d;
    d->t--;
    if (d->dir == 1) {
        d->x = easeValue(4, 16.0f, -184.0f, 7 - d->t, 7.0f);
    } else {
        d->x = easeValue(4, 16.0f, 216.0f, 7 - d->t, 7.0f);
    }
    d->y = 170.0f;
    d->alpha = easeValue(4, 255.0f, 0.0f, 7 - d->t, 7.0f);
    if (d->t <= 0) {
        nodeUnblock(p);
    }
}

void xinfoPageStep(BProc* p) {
    BData* d = p->d;
    if (d->dir == 1) {
        d->page++;
        if (d->page > 3) {
            d->page = 0;
        }
    } else {
        d->page--;
        if (d->page < 0) {
            d->page = 3;
        }
    }
    d->t = 7;
}

void xinfoPageSlideInStep(BProc* p) {
    BData* d = p->d;
    d->t--;
    if (d->dir == 1) {
        d->x = easeValue(4, 216.0f, 16.0f, 7 - d->t, 7.0f);
    } else {
        d->x = easeValue(4, -184.0f, 16.0f, 7 - d->t, 7.0f);
    }
    d->y = 170.0f;
    d->alpha = easeValue(4, 0.0f, 255.0f, 7 - d->t, 7.0f);
    if (d->t <= 0) {
        nodeUnblock(p);
    }
}

void xinfoStepAlt(BProc* p) {
    p->d->t = 7;
}

}
