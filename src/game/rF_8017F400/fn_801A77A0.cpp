#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

/* "Support conversation"-like fullscreen overlay state, 0x35C bytes */
#if TARGET_PC
typedef struct RData {
    u8 done;      /* 0x000 */
    u8 pad1[3];
    u32 flags;    /* 0x004 */
    s8 state;     /* 0x008 */
    u8 pad9;
    s16 timer;    FE10_P32(void) res;    /* 0x00C */
    u8 pad10[0x320 - 0x10];
    u32 x320;     /* 0x320 */
    u32 x324;     /* 0x324 */
    u8 pad328[0x334 - 0x328];
    FE10_P32(void) x334;   /* 0x334 */
    u8 x338;      /* 0x338 */
    u8 x339;      /* 0x339 */
    u8 pad33A[0x340 - 0x33A];
    s16 x340;     /* 0x340 */
    u8 pad342[0x358 - 0x342];
    u16 x358;     /* 0x358 */
    u8 pad35A[2];
} RData;
#else
typedef struct RData {
    u8 done;      /* 0x000 */
    u8 pad1[3];
    u32 flags;    /* 0x004 */
    s8 state;     /* 0x008 */
    u8 pad9;
    s16 timer;    /* 0x00A */
    void* res;    /* 0x00C */
    u8 pad10[0x320 - 0x10];
    u32 x320;     /* 0x320 */
    u32 x324;     /* 0x324 */
    u8 pad328[0x334 - 0x328];
    void* x334;   /* 0x334 */
    u8 x338;      /* 0x338 */
    u8 x339;      /* 0x339 */
    u8 pad33A[0x340 - 0x33A];
    s16 x340;     /* 0x340 */
    u8 pad342[0x358 - 0x342];
    u16 x358;     /* 0x358 */
    u8 pad35A[2];
} RData;
#endif

#if TARGET_PC
typedef struct RProc {
    u8 pad[0x30];
    FE10_P32(RData) d; /* 0x30 */
} RProc;
#else
typedef struct RProc {
    u8 pad[0x30];
    RData* d; /* 0x30 */
} RProc;
#endif

extern RData* lbl_804CB964;
extern RProc* lbl_804CB960;
extern u32 lbl_804CB700;
extern char lbl_8036D22C[];
extern u8 lbl_80388DF8[];
extern u8 lbl_80388E94[];
extern u8 lbl_80388ED0[];
extern void* sceneryRootGet(void);
extern void mapOverviewRelease(void* p);
extern void gActorDestroy(void* p);
extern void tplRelease(void* p);
extern void soundBgmVolumeRamp(int a, f32 x, f32 y);
extern void effectsClearUnkept(void);
extern void gameHeapFree(void* p);
extern int widescreenFlagGet(void);
extern void jyokyoGroupRowsBuild(void);
extern void pathBuildLanguage(const char* a, const char* b, char* out);
extern void tplLoadAndBindFlags(void* res, const char* path, int flags);
extern f32 easeValue(int a, f32 x, f32 y, f32 t, f32 d);
extern void nodeUnblock(void* p);
extern void* eventParentGet(void);
extern void mapOverviewCreateForMap(void* p, u16 a, int b, void* c);
extern int fadeOverlayIsRunning(void);
extern void* spriteCreateActive(void* cls, void* parent);
extern void* procCreate(void* cls, void* parent);
extern void* heapAllocActive(u32 size, const char* tag, int arg);
extern void memset(void* p, int v, u32 n);
extern void infoPanelsHide(void);
extern void* nodeTableFindByName(const char* name);
extern void fn_803080DC(int a, int b, int c, int d);

void procJyokyoDtor(RProc* p) {
    if (lbl_804CB964->done == 0) {
        mapOverviewRelease(sceneryRootGet());
        if (lbl_804CB964->x334 != NULL) {
            gActorDestroy(lbl_804CB964->x334);
        }
        if (lbl_804CB964->res != NULL) {
            tplRelease(&lbl_804CB964->res);
        }
        soundBgmVolumeRamp(6, 1.0f, 250.0f);
        effectsClearUnkept();
        lbl_804CB964->done = 1;
        gameHeapFree(p->d);
        p->d = NULL;
        lbl_804CB964 = NULL;
        lbl_804CB960 = NULL;
    }
}

void jyokyoMapStart(void) {
    char path[0x80];
    lbl_804CB964->flags = 0;
    lbl_804CB964->state = 0;
    lbl_804CB964->timer = 0;
    lbl_804CB964->res = NULL;
    lbl_804CB964->x320 = 0;
    lbl_804CB964->x324 = 0;
    lbl_804CB964->x338 = 0;
    lbl_804CB964->x339 = 0;
    lbl_804CB964->x340 = 0;
    if (widescreenFlagGet() == 0) {
        lbl_804CB964->x358 = 0x138;
    } else {
        lbl_804CB964->x358 = 0xEE;
    }
    jyokyoGroupRowsBuild();
    lbl_804CB964->res = NULL;
    pathBuildLanguage(lbl_8036D22C + 0x8C, lbl_8036D22C + 0xA1, path);
    tplLoadAndBindFlags(&lbl_804CB964->res, path, 0x2080);
}

void procJyokyoMapUpdate(void) {
    RData* d = lbl_804CB964;
    switch (d->state) {
    case 0:
        if (lbl_804CB700 & 0x8001) {
            d->state = 5;
            lbl_804CB964->timer = 0;
        } else {
            d->timer++;
            lbl_804CB964->x338 = easeValue(0, 0.0f, 255.0f, lbl_804CB964->timer, 30.0f);
            if (lbl_804CB964->timer >= 30) {
                lbl_804CB964->state = 5;
                lbl_804CB964->timer = 0;
            }
        }
        break;
    case 5:
        break;
    case 10:
        if (lbl_804CB700 & 0x8001) {
            nodeUnblock(d);
        } else {
            d->timer++;
            lbl_804CB964->x338 = easeValue(0, 255.0f, 0.0f, lbl_804CB964->timer, 30.0f);
            if (lbl_804CB964->timer >= 30) {
                nodeUnblock(lbl_804CB964);
            }
        }
        break;
    }
}

void procJyokyoMapDtor(RProc* p) {
    if (lbl_804CB964->res != NULL) {
        tplRelease(&lbl_804CB964->res);
    }
    effectsClearUnkept();
    gameHeapFree(p->d);
    p->d = NULL;
    lbl_804CB964 = NULL;
    lbl_804CB960 = NULL;
}

void conditionsMapOverviewCreate(void) {
    void* a = eventParentGet();
    mapOverviewCreateForMap(sceneryRootGet(), lbl_804CB964->x358, 0x106, a);
}

void procJyokyoSpawn(void* parent) {
    if (fadeOverlayIsRunning() == 0 && sceneryRootGet() != NULL) {
        lbl_804CB960 = (RProc*)spriteCreateActive(lbl_80388DF8, parent);
        lbl_804CB960->d = (RData*)heapAllocActive(0x35C, lbl_8036D22C + 0x109, 0);
        lbl_804CB964 = lbl_804CB960->d;
        memset(lbl_804CB964, 0, 0x35C);
        infoPanelsHide();
    }
}

void conditionsMapCaptureSpawn(void) {
    spriteCreateActive(lbl_80388ED0, eventParentGet());
}

void procJyokyoMapSpawn(void* parent) {
    lbl_804CB960 = (RProc*)procCreate(lbl_80388E94, parent);
    lbl_804CB960->d = (RData*)heapAllocActive(0x35C, lbl_8036D22C + 0x109, 0);
    lbl_804CB964 = lbl_804CB960->d;
    memset(lbl_804CB964, 0, 0x35C);
}

void jyokyoMapFadeOut(void) {
    RProc* p = (RProc*)nodeTableFindByName(lbl_8036D22C + 0x10A);
    if (p != NULL) {
        p->d->state = 10;
    }
}

void jyokyoMapPlayerOn(void) {
    RProc* p = (RProc*)nodeTableFindByName(lbl_8036D22C + 0x10A);
    if (p != NULL) {
        p->d->flags |= 1;
    }
}

void jyokyoMapEnemyOn(void) {
    RProc* p = (RProc*)nodeTableFindByName(lbl_8036D22C + 0x10A);
    if (p != NULL) {
        p->d->flags |= 4;
    }
}

void mapVisualizeClose(void) {
    mapOverviewRelease(sceneryRootGet());
}

void levelUpWindowScissorSetRect(void* unused, s16* r) {
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

}
