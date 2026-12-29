#include "game/names.h"
/* Model viewport draw */
#include "game/rN_8025EEF0/calls.h"

struct Vec { f32 x, y, z; };
struct C4 { u8 r, g, b, a; };

extern "C" {

u8* gLightAt(int a);
void gLightArrayCopy(void* a, void* b);
void gLightReset(void* a);
u8* gLightAllocate(void* a, int b);
void gLightsUploadCacheInvalidate(void);
void gLightsUpload(void* a);
void gModelFlatGreyOverlayDraw(void* a);
void gModelDrawAllLayers(void* a);

static C4 c0 = {0xFF, 0xFF, 0xFF, 0xFF};
static C4 c1 = {0x60, 0x60, 0x60, 0xFF};

struct Mdl { u32 flags; u8 pad4[7]; u8 mB; u8 padC[0x75]; s8 m81; };

static inline void setC(u8* e, C4 c) { e[0] = c.r; e[1] = c.g; e[2] = c.b; e[3] = c.a; }

void unitModelPreviewDrawLit(u8* p) {
#if TARGET_PC
    Mdl* m = ((Mdl*)fe10_p32(*(u32*)(p + 0x30)));
#else
    Mdl* m = *(Mdl**)(p + 0x30);
#endif
    if (m != 0) {
        u8* l;
        fn_803080DC(*(s16*)(p + 0xA4), *(s16*)(p + 0xA6), *(s16*)(p + 0xA8), *(s16*)(p + 0xAA));
        l = gLightAt((s8)m->m81);
        {
            u8 save[0x128];
            gLightArrayCopy(l, save);
            gLightReset(l);
            {
                u8* e = gLightAllocate(l, 1);
                Vec v = {0.0f, 0.0f, 1000.0f};
                *(Vec*)(e + 8) = v;
                setC(e + 4, c0);
                setC(l + 2, c1);
            }
            gLightsUploadCacheInvalidate();
            gLightsUpload(l);
            m->flags |= 0x200000;
            if (m->mB != 0xFF) {
                gModelFlatGreyOverlayDraw(m);
            }
            gModelDrawAllLayers(m);
            m->flags &= ~0x200000;
            gLightArrayCopy(save, l);
            gLightsUploadCacheInvalidate();
            gLightsUpload(l);
        }
        fn_803080DC(0, 0, 0x260, 0x1C0);
    }
}

}
