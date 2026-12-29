#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
void fn_80079210(void*);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void talkWindowResetForMessage(void*);
void soundSfxStart(const char*, f32);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
void uiFadeTaskCreateOut(void*, void*, int);
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CAB38[0x988];
extern char lbl_80372600[];
struct XY { s16 x, y; };
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
struct WY { u8 p[0xa]; s16 x, y; };
#if TARGET_PC
struct Sm { u8 p[0x88]; FE10_P32(u8) a88; };
#else
struct Sm { u8 p[0x88]; u8* a88; };
#endif
static inline void mvx(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#if TARGET_PC
#define FINI1(name, off) \
void name(Sm* s) { \
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0)); \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 0, 0)); \
        talkWindowResetForMessage(((void*)fe10_p32(*(uint32_t*)(s->a88 + off)))); \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
#else
#define FINI1(name, off) \
void name(Sm* s) { \
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0)); \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 0, 0)); \
        talkWindowResetForMessage(*(void**)(s->a88 + off)); \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
#endif
void uiSliderTaskCreate(void*, void*, void*, int);
extern char lbl_80390B28[];
struct RW { u8 p[0xa]; s16 x0, y0, x1, y1; u8 p12[0x16]; s16 a28; };
#if TARGET_PC
struct Roll { u8 p[0x28]; s16 a28; u8 p2a[6]; u8 a30; s8 a31; s8 a32; u8 p33[5]; FE10_P32(u8) a38; };
#else
struct Roll { u8 p[0x28]; s16 a28; u8 p2a[6]; u8 a30; s8 a31; s8 a32; u8 p33[5]; u8* a38; };
#endif
#if TARGET_PC
struct Sm70 { u8 p[0x70]; FE10_P32(void) a70; };
#else
struct Sm70 { u8 p[0x70]; void* a70; };
#endif
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
void forgeShopCoinConsume(void);
#if TARGET_PC
FE10_PROTO int * itemDisplayName(void* p);
#else
int itemDisplayName(void* p);
#endif
void* itemSlotNameText(void*);
#if TARGET_PC
FE10_PROTO void procBaseStringEditorSpawn(void*, p32arg, int, void*);
#else
void procBaseStringEditorSpawn(void*, int, int, void*);
#endif
struct It { u8 p[0x16]; u16 a16; };
void uiSliderTaskCreate(void*, void*, void*, int);
extern char lbl_80390B28[];
extern char lbl_80390B14[];
extern char lbl_80390B00[];
void forgeCardOpenStart(Roll* o) {
    u8* t = o->a38;
    int x;
    int i;
    i = 0;
    x = 0;
    do {
#if TARGET_PC
        RW* w = ((RW*)fe10_p32(*(u32*)(t + 0x4c)));
#else
        RW* w = *(RW**)(t + 0x4c);
#endif
        if (i != o->a32) {
            XY p;
            w->a28 = 0x1e;
            p.x = x;
            p.y = 0;
            uiSliderTaskCreate(o, w, &p, 0);
        }
        t += 4;
        i++;
        x += 0x78;
    } while (i < 5);
    soundSfxStart(lbl_80390B28, 0.0f);
    o->a28 = 0x1e;
}
void itemListAddItem(int*, void*);
void forgeShopWarehouseAnswer(void* s) {
    void* p;
    void* w = uiTaskWindowFindById(s, 8, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        uiTaskWindowFindById(s, 6, 0);
        {
            p = (u8*)s + 0x40;
            if (gameDataHasConvoy(lbl_803CAB38) != 0) {
                itemListAddItem(convoyListForCurrentArmy(), p);
            }
        }
        if (w != NULL) uiSlideTaskMoveEntryToEnd(s, w);
        break;
    case 0x80:
        procScriptGotoState(s, 0x22);
        break;
    }
}
void forgeShopCoinConsume(void);
#if TARGET_PC
struct LV { FE10_P32(VO0N) v; };
#else
struct LV { VO0N* v; };
#endif
void forgeShopCardConfirmAnswer(Sm* s) {
    u8* w = (u8*)uiTaskWindowFindById(s, 0xc, 0);
#if TARGET_PC
    u8* t = ((u8*)fe10_p32(*(u32*)(w + *(s16*)(w + 0x6a) * 4 + 0x4c)));
#else
    u8* t = *(u8**)(w + *(s16*)(w + 0x6a) * 4 + 0x4c);
#endif
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        w[0x68] = 0;
        t[0x40] = w[0x61];
        forgeShopCoinConsume();
        ((VO0N*)w)->v38();
#if TARGET_PC
        setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa4))));
#else
        setHelpV(s, *(const char**)(s->a88 + 0xa4));
#endif
        break;
    case 0x80:
#if TARGET_PC
        talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x2c))));
#else
        talkWindowResetForMessage(*(void**)(s->a88 + 0x2c));
#endif
        uiSlideTaskMoveEntryToEnd(s, w);
        procScriptGotoState(s, 0x16);
        break;
    }
}
}
