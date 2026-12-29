#include "game/names.h"
#include "game/rL_80133EB4/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif
#if TARGET_PC
#include "fe10/wgpipe.h" /* host: pipe stores go to the GX layer without a store fault */
#endif
struct Map { s32 w, h; u8 pad8[0x1318E - 8]; u16 tile[64][64]; };
#if TARGET_PC
#define FIFO fe10_wgpipe.f32
#else
#define FIFO (*(volatile f32*)0xCC008000)
#endif
#if TARGET_PC
extern "C" int fe10_hidden_begin(unsigned char* mask);
extern "C" int fe10_danger_rgb(unsigned char* rgb);
extern "C" char* getenv(const char*);
extern "C" int atoi(const char*);
static int sHidFrame;
static float EnvF(const char* n, float d) { const char* v = getenv(n); return v ? (float)atoi(v) : d; }
static float gAlphaG = EnvF("FE10_HID_AG", 16), gAlphaV = EnvF("FE10_HID_AV", 14), gAlphaS = EnvF("FE10_HID_AS", 170);
extern "C" float sinf(float);
static unsigned char sHid[64 * 64];
static int sHidN;
#endif
extern "C" {
extern Map lbl_803EC898;
extern u32 lbl_804CB700;
extern void* lbl_804CB580;
extern int mapVisualizeIsUnheld(void);
extern void mapTerrainOverlayDrawSetup(void);
extern void tplGetTextureObject(void*, void*, int);
extern void gfxLoadTextureObjectCached(void*, int);
extern u8 mapFlagGridTest(Map*, int, int);
extern void fn_80304314(int, int, int);
extern f32 mapGridCornerHeightChecked(Map*, int, int, int);
extern f32 mapGridCellHeightAverage(Map*, int, int);
extern void gfxSetCombinerSwapModeCached(int, int, int);
extern void fn_80306FD8(int, int, int, int, int);
extern void gSceneDrawPassSet(int);
struct Cl4 { u8 r, g, b, a; };
extern void gfxSetChannelMaterialColorCached(int, Cl4);

static inline void DrawAll(Map* m, u8* tex) {
/*P*/
    s8 x;
    s8 y;
    f32 fy1;
    u16* p;
    f32 fx1;
    f32 fy;
    f32 fx;
/*E*/
    for (y = m->h - 1; y >= 0; y--) {
        x = lbl_803EC898.w - 1;
        p = (u16*)(x * 2 + ((u8*)m + y * 0x80));
        for (; x >= 0; p--, x--) {
            u16 v = *(u16*)((u8*)p + 0x1318E);
            if (!(v & 0x2000)) continue;
            gfxLoadTextureObjectCached(tex + (v << 1 & 0x1E0), 0);
            fx = x;
            fy = y;
            fx1 = 1.0f + fx;
            fy1 = 1.0f + fy;
            if (mapFlagGridTest(&lbl_803EC898, x, y)) {
                fn_80304314(0x98, 0, 4);
                f32 z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 0);
                FIFO = fx; FIFO = fy; FIFO = z; FIFO = 0.0f; FIFO = 0.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 1);
                FIFO = fx1; FIFO = fy; FIFO = z; FIFO = 1.0f; FIFO = 0.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 2);
                FIFO = fx; FIFO = fy1; FIFO = z; FIFO = 0.0f; FIFO = 1.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 3);
                FIFO = fx1; FIFO = fy1; FIFO = z; FIFO = 1.0f; FIFO = 1.0f;
            } else {
                f32 cy;
                f32 cx = 0.5f * (fx + fx1);
                cy = 0.5f * (fy + fy1);
                f32 cz = mapGridCellHeightAverage(&lbl_803EC898, x, y);
                fn_80304314(0xA0, 0, 6);
                FIFO = cx; FIFO = cy; FIFO = cz; FIFO = 0.5f; FIFO = 0.5f;
                f32 z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 0);
                FIFO = fx; FIFO = fy; FIFO = z; FIFO = 0.0f; FIFO = 0.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 1);
                FIFO = fx1; FIFO = fy; FIFO = z; FIFO = 1.0f; FIFO = 0.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 3);
                FIFO = fx1; FIFO = fy1; FIFO = z; FIFO = 1.0f; FIFO = 1.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 2);
                FIFO = fx; FIFO = fy1; FIFO = z; FIFO = 0.0f; FIFO = 1.0f;
                z = mapGridCornerHeightChecked(&lbl_803EC898, x, y, 0);
                FIFO = fx; FIFO = fy; FIFO = z; FIFO = 0.0f; FIFO = 0.0f;
            }
        }
    }
}
#if TARGET_PC
/* Buried treasure: a soft light veil over each marked tile. Stacked translucent layers (the
   interior texel of the tile-border texture times colour register 4, whose alpha sets each
   layer's strength) add up to a glow that is strongest at the bottom centre and fades out to
   the sides and upwards: a faint halo on the ground and a column standing in the x-z plane
   that breathes slowly, with a few tiny glints drifting up through it. */
static void Col(u8 r, u8 g, u8 b, f32 a) {
    Cl4 c = {r, g, b, (u8)(a < 0 ? 0 : a > 255 ? 255 : a)};
    gfxSetChannelMaterialColorCached(4, c);
}
#define V(px, py, pz) FIFO = (px); FIFO = (py); FIFO = (pz); FIFO = 0.02f; FIFO = 0.02f
static void Veil(u8* tex) {
    int x, y, k;
    gfxLoadTextureObjectCached(tex + 15 * 0x20, 0);
    for (y = 0; y < lbl_803EC898.h; y++) {
        for (x = 0; x < lbl_803EC898.w; x++) {
            if (!sHid[y * 64 + x]) continue;
            unsigned hs = (unsigned)(x * 73856093u) ^ (unsigned)(y * 19349663u);
            hs ^= hs >> 13; hs *= 0x5bd1e995u; hs ^= hs >> 15;
            f32 cx = x + 0.5f, cy = y + 0.5f;
            f32 cz = mapGridCellHeightAverage(&lbl_803EC898, x, y);
            f32 br = 0.7f + 0.3f * sinf(sHidFrame * (6.2831853f / 150.0f) + (f32)(hs & 255) * 0.0246f);
            /* ground halo: stacked octagons */
            for (k = 0; k < 12; k++) {
                f32 h = 0.50f * (1.0f - k / 13.0f);
                Col(0xFF, 0xD8, 0x78, gAlphaG * br);
                static const f32 kc[8] = {1, 0.7071f, 0, -0.7071f, -1, -0.7071f, 0, 0.7071f};
                fn_80304314(0xA0, 0, 10);
                V(cx, cy, cz - 0.01f);
                for (int j = 8; j >= 0; j--) {
                    V(cx + h * kc[j & 7], cy + h * kc[(j + 2) & 7], cz - 0.01f);
                }
            }
            /* rising veil */
            for (k = 0; k < 14; k++) {
                f32 f = 1.0f - k / 15.0f;
                f32 w = 0.42f * f;
                f32 wave = sinf(sHidFrame * (6.2831853f / 110.0f) + k * 0.9f + (f32)(hs >> 8 & 255) * 0.0246f);
                f32 top = cz - (0.3f + 1.3f * f) * (0.88f + 0.12f * wave);
                Col(0xFF, 0xF0, 0xC0, gAlphaV * br);
                fn_80304314(0x98, 0, 4);
                f32 bz = cz - 0.025f * k;   /* bases step up: the column fades in from the ground */
                V(cx - w, cy, bz); V(cx + w, cy, bz);
                V(cx - w * 0.3f, cy, top); V(cx + w * 0.3f, cy, top);
                fn_80304314(0x98, 0, 4);   /* other winding: no culling either way */
                V(cx + w, cy, bz); V(cx - w, cy, bz);
                V(cx + w * 0.3f, cy, top); V(cx - w * 0.3f, cy, top);
            }
            /* glints */
            for (k = 0; k < 3; k++) {
                unsigned g = hs * (k + 1) * 2654435761u;
                int per = 90 + (g & 63);
                f32 u = (f32)((sHidFrame + (int)(g >> 6 & 127)) % per) / per;
                f32 sn = sinf(3.14159265f * u);
                f32 r = 0.07f * sn;
                if (r < 0.01f) continue;
                f32 px = cx - 0.3f + 0.6f * (f32)(g >> 13 & 255) / 255.0f;
                f32 pz = cz - 0.15f - 0.9f * u;
                Col(0xFF, 0xFF, 0xE8, gAlphaS * sn);
                fn_80304314(0xA0, 0, 10);
                V(px, cy - 0.01f, pz);
                f32 ri = r * 0.3f;
                f32 ox[8] = {r, ri, 0, -ri, -r, -ri, 0, ri};
                f32 oz[8] = {0, ri, r, ri, 0, -ri, -r, -ri};
                for (int j = 0; j <= 8; j++) {
                    V(px + ox[j & 7], cy - 0.01f, pz + oz[j & 7]);
                }
            }
        }
    }
    {   /* back to the marked-area colour of mapTerrainOverlayDrawSetup */
        u8 c[3] = {0xFF, 0x60, 0};
        fe10_danger_rgb(c);
        Col(c[0], c[1], c[2], 255);
    }
}
#undef V
#endif
void mapTerrainOverlayDraw(void) {
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the map camera of this pass */
    {
        extern void* sharedCameraViewMtx(void);
        extern void fe10_mouse_map_drawn(const float* view);
        fe10_mouse_map_drawn((const float*)sharedCameraViewMtx());
    }
#endif
    if (mapVisualizeIsUnheld() == 0) return;
    if (lbl_804CB700 & 0x1000) return;
    u8 tex[0x200];
    u8* t;
    void* src;
    int i;
    mapTerrainOverlayDrawSetup();
    {
        src = lbl_804CB580;
        t = tex;
        for (i = 0; i < 16; i++, t += 0x20) tplGetTextureObject(src, t, i + 1);
    }
#if TARGET_PC
    sHidN = fe10_hidden_begin(sHid);
    sHidFrame += fe10_calm_tick();
#endif
    DrawAll(&lbl_803EC898, tex);
#if TARGET_PC
    if (sHidN) Veil(tex);
#endif
    gfxSetCombinerSwapModeCached(0, 0, 0);
    fn_80306FD8(3, 0, 1, 2, 3);
    gSceneDrawPassSet(-1);
}
}
