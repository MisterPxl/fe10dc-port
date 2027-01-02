#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off
#if TARGET_PC
/* host: Wii bit-field order (MWCC fills from the MSB: b is bit 24 of the native options word,
   the bit the Wii code tests with `lbz; extrwi 1,7`); the 8-bit run does not fill its u32,
   so tools/port/bitfix.py left this struct alone and b read bit 7 (the map HP bars stayed off) */
typedef struct GF { u32 lo : 24; u32 b : 1; u32 pad : 7; } GF;
#else
typedef struct GF { u32 pad : 7; u32 b : 1; } GF;
#endif
extern "C" {
extern u8 lbl_804CB73E;
extern u8 lbl_804CB741;
extern u8 lbl_803CAB38[];
extern GF* gameDataSettingsPtr(void*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern s16 unitEffectiveMaxHp(MapUnit*);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxSetVertexColours(GXColor, GXColor, GXColor, GXColor);
extern void gfxDrawEnd(void);
extern void gfxSetColour(int, int, int, int);
void unitHpBarDraw(MapUnit* m) {
    if (lbl_804CB73E && !gameDataSettingsPtr(lbl_803CAB38)->b && (m->flags & 0x100)) {
        u8 a = m->unk33 * lbl_804CB741 / 255;
        if (a) {
            GXColor t[16] = {{0x40,0x40,0x80,0xC0}, {0x80,0x80,0xFF,0xC0}, {0x40,0x40,0x80,0xC0}, {0x80,0x80,0xFF,0xC0}, {0x80,0x20,0x20,0xC0}, {0xFF,0x40,0x40,0xC0}, {0x80,0x20,0x20,0xC0}, {0xFF,0x40,0x40,0xC0}, {0x20,0x80,0x20,0xC0}, {0x40,0xFF,0x40,0xC0}, {0x20,0x80,0x20,0xC0}, {0x40,0xFF,0x40,0xC0}, {0x80,0x80,0x00,0xC0}, {0xFF,0xFF,0x00,0xC0}, {0x80,0x80,0x00,0xC0}, {0xFF,0xFF,0x00,0xC0}};
            GXColor* c;
            Vec p = *(Vec*)&m->f1C;
            switch (m->unkF4->unk8) {
            case 0: c = &t[0]; break;
            case 1: c = &t[4]; break;
            case 2: c = &t[8]; break;
            case 3: c = &t[12]; break;
            }
#if TARGET_PC
    fe10_menu_begin(m, m->tbl, FE10_UNIT_HP);
#endif
            gfxStateBegin();
            transformSetTranslateScale(p.x - 16.0f, 16.0f + p.y, 990.0f, 1.0f);
            gfxStateLoadTexture(0, 0x12);
            gfxSetAlphaScale(a);
            gfxStateEnd();
            {
                int v = m->unk114;
                int w = (v << 5) / unitEffectiveMaxHp(m);
                if (w > 0) {
                    gfxDrawBegin(3);
                    gfxSetQuadRect(0.0f, 0.0f, w, 3.0f);
                    drawStateQuadFinish(0);
                    gfxSetVertexColours(c[0], c[1], c[2], c[3]);
                    gfxDrawEnd();
                }
            }
            gfxDrawBegin(1);
            gfxSetQuadRect(-1.0f, -1.0f, 34.0f, 5.0f);
            gfxSetColour(0, 0, 0, 0xC0);
            gfxDrawEnd();
            gfxResetState();
#if TARGET_PC
    fe10_menu_end();
#endif
        }
    }
}
}
