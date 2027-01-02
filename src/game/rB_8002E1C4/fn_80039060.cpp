#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rB_8002E1C4/types.h"

/* On-screen notice frame (class lbl_803794D0). */
struct Notice {
    u8 pad[0x30];
    f32 x30;
    f32 x34;
    s16 x38;
    s8 alpha;
    u8 pad3b[2];
    s8 slot;
    char text[0x30];
    u8 pad6e;
};
extern u8 lbl_803794D0[];

extern u8 lbl_804CB184[4];
extern "C" {
#if TARGET_PC
FE10_PROTO Notice* procCreate(void* cls, p32arg);
#else
Notice* procCreate(void* cls, int k);
#endif
const char* messageTextResolve(const char* key);
char* fn_802910CC(char* d, const char* s, int n);
int textWidthEscaped(const char* s, int n, f32 a);
void nodeDestroy(Notice* n);

void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxStateLoadTexture(void* t, int a);
void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
void gfxDepthAdd(f32 a);
void tipBannerLabelDraw(int a, int b, int c);
f32 easeValue(int k, f32 a, f32 b, f32 t, f32 d);
void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, int c, int d, int e, const char* fmt, ...);
u32 fadeOverlayGetStateBits(void);

void tipBannerDraw(Notice* n) {
#if TARGET_PC
    fe10_menu_begin(n, n, FE10_TIP);
#endif
    f32 x = easeValue(6, n->x30, n->x34, n->alpha, (16.0f));
    gfxStateBegin();
    transformSetTranslateScale((24.0f), x, (0.0f), (1.0f));
    gfxStateEnd();
    tipBannerLabelDraw(0, 0, n->x38);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxDepthAdd((-1.0f));
    gfxStateEnd();
    textDrawFormattedSized((1.0f), (0.0f), 0x30, 0xe, 1, 1, 0, n->text);
    {
#if TARGET_PC
    fe10_menu_end();
#endif
    u32 k = fadeOverlayGetStateBits();
    if ((k & 0xc) && (k & 2)) nodeDestroy(n);
    }
}

/* Class name of the notice (in lbl_803794D0); the TU emits it here in .sdata2,
 * after tipBannerDraw's literals and before tipBannerShow's. */
extern const char lbl_804CCD50[8];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
__declspec(section ".sdata2") const char lbl_804CCD50[8] = "E_Popup";
#endif

void tipBannerShow(const char* key) {
    Notice* n = (Notice*)procCreate(lbl_803794D0, 3);
    fn_802910CC(n->text, messageTextResolve(key), 0x2f);
    n->text[0x30] = 0;
    n->x38 = textWidthEscaped(n->text, -1, (1.0f)) + 0x60;
    const f32 ys[4] = {375.0f, 325.0f, 275.0f, 225.0f};
    for (n->slot = 0; n->slot < 4; n->slot++) {
        if (lbl_804CB184[n->slot] == 0) {
            lbl_804CB184[n->slot] = 1;
            break;
        }
    }
    if (n->slot == 4) {
        nodeDestroy(n);
    } else {
        n->x30 = (448.0f);
        n->x34 = ys[n->slot];
    }
}
}
