#include "game/names.h"
/* video.cpp: screen adjust menu setup. Names guessed. */
#include "game/rJ_800799AC/types.h"

struct RenderMode {
    u8 pad0[0xA];
    s16 viXOrigin;   /* 0x0A */
    s16 viYOrigin;   /* 0x0C */
    u8 pad[0x32 - 0xE];
    u8 vfilter[7];   /* 0x32 */
};
#if TARGET_PC
struct AdjProc {
    u8 pad[0x30];
    FE10_P32(void) img;      /* 0x30 */
    u8 dirty;       FE10_P32(void) arrow[3]; /* 0x38 */
};
#else
struct AdjProc {
    u8 pad[0x30];
    void* img;      /* 0x30 */
    u8 dirty;       /* 0x34 */
    void* arrow[3]; /* 0x38 */
};
#endif
struct G1BC8 { u8 pad[0x1BC8]; s8 lang; };

extern "C" {
extern s16 lbl_804CA3D0;
extern s16 lbl_804CA3D2;
extern u8 lbl_804CA3D4;
extern const char* lbl_80381300[][2];
RenderMode* displayRenderModeGet(void);
int widescreenFlagGet(void);
G1BC8* saveSystemBlockAddress(void);
#if TARGET_PC
void tplLoadAndBind(void*, const char*);
#else
void tplLoadAndBind(void**, const char*);
#endif
void* heapAllocActive(int, const char*, int);
void* scrollArrowsCreate(void*, int);
void scrollArrowSetDirection(void*, int);
void scrollArrowSetDepth(void*, f32);

void screenAdjustOpen(AdjProc* p) {
    int i;
    RenderMode* rm = displayRenderModeGet();
    if (lbl_804CA3D0 < 0 || lbl_804CA3D2 < 0) {
        lbl_804CA3D0 = rm->viXOrigin;
        lbl_804CA3D2 = rm->viYOrigin;
        lbl_804CA3D4 = 0;
        for (i = 0; i < 7; i++) {
            lbl_804CA3D4 += rm->vfilter[i];
        }
        p->dirty = 0;
    }
    {
        int wide = widescreenFlagGet();
        tplLoadAndBind(&p->img, lbl_80381300[saveSystemBlockAddress()->lang][wide]);
    }
    for (i = 0; i < 3; i++) {
        void* m = heapAllocActive(100, "", 0);
        if (m) {
            m = scrollArrowsCreate(m, 2);
        }
        p->arrow[i] = m;
        scrollArrowSetDirection(m, 2);
        scrollArrowSetDepth(p->arrow[i], 5.0f);
    }
}
}
