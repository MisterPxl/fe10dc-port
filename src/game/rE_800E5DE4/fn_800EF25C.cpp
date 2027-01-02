#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#if TARGET_PC
typedef struct G { u8 pad[0x30]; f32 x; f32 y; FE10_P32(Handle) h; FE10_P32(void) font; u8 alpha; u8 t; u8 dur; u8 amp; u8 side; u8 t2; u8 dur2; u8 b47; } G;
#else
typedef struct G { u8 pad[0x30]; f32 x; f32 y; Handle* h; void* font; u8 alpha; u8 t; u8 dur; u8 amp; u8 side; u8 t2; u8 dur2; u8 b47; } G;
#endif
extern "C" {
extern u8 lbl_80367458[];
extern u8 lbl_803C8E80[];
extern void* fighterPersonName(Handle*);
extern int battleFighterArmyKind(Handle*);
extern void* messageTextResolve(const char*);
extern f32 lerpFloat(f32, f32, f32, f32);
extern f32 lerpPingPongFloat(int, int, f32, f32);
#if TARGET_PC   /* float width of the definition: PowerPC registers hold both, host registers do not */
extern double fn_80295940(double);
extern double fn_80295534(double);
#else
extern double fn_80295940(f32);
extern double fn_80295534(f32);
#endif
extern void namePlateDrawFrame(f32, f32, G*, int, int);
extern void namePlateDrawNameBox(G*, int, int, void*, f32, f32);
extern void gaugeRowsDraw(G*, int, int, int, int, f32, f32);
extern void namePlateDrawNumbers(G*, int, int, int, int, f32, f32, f32, f32);
extern void gaugeIconDraw(G*, int, int, int, f32, f32);
void namePlateDraw(G* p) {
    if (p->h && p->font && p->alpha) {
/*P*/
        s16 hp;
        s16 max;
        void* name;
        int lv;
        int ix;
        int iy;
/*E*/
        f32 a = 0.0f;
        f32 b = a;
        f32 c = a;
        f32 d = a;
        name = fighterPersonName(p->h);
        lv = battleFighterArmyKind(p->h);
        hp = p->h->unk6;
        max = *(s16*)((u8*)p->h + 0xC);
        if (name == 0) {
            lv = 4;
            switch (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x180000) {
            case 0x80000:
                name = messageTextResolve((char*)lbl_80367458 + 0x14);
                break;
            case 0x100000:
                name = messageTextResolve((char*)lbl_80367458 + 0x1A);
                break;
            case 0x180000:
                name = messageTextResolve((char*)lbl_80367458 + 0x20);
                break;
            }
        }
        if (p->dur) {
            f32 s = lerpFloat(0.0f, 20.0f * p->dur / 10.0f, p->dur, ++p->t);
            if (p->side == 0) {
                { f32 t0 = fn_80295940(s); a = p->amp * (3.0f * t0); }
                { f32 t0 = fn_80295534(s); b = p->amp * (2.0f * t0); }
            } else {
                { f32 t0 = fn_80295940(s); c = p->amp * (3.0f * t0); }
                { f32 t0 = fn_80295534(s); d = p->amp * (2.0f * t0); }
            }
            if (p->t >= p->dur) p->dur = 0;
        }
        ix = p->x + a;
        iy = p->y + b;
        if (p->dur2) {
            f32 f = lerpPingPongFloat(p->dur2, ++p->t2, 0.0f, 255.0f);
            if (p->t2 >= p->dur2) {
                p->dur2 = 0;
            } else {
#if TARGET_PC
                fe10_menu_begin(p, p->h, FE10_MAP_HIGHLIGHT);
#endif
                namePlateDrawFrame(ix, iy, p, p->alpha * f / 255.0f, 1);
#if TARGET_PC
                fe10_menu_end();
#endif
            }
        }
#if TARGET_PC
        fe10_menu_begin(p, p->h, FE10_MAP_GAUGE);
#endif
        namePlateDrawNameBox(p, p->alpha, lv, name, ix, iy);
        gaugeRowsDraw(p, p->alpha, hp, max, 0, ix, iy);
        namePlateDrawNumbers(p, p->alpha, hp, max, 0, ix, iy, c, d);
        gaugeIconDraw(p, p->alpha, lv, 0, ix, iy);
        namePlateDrawFrame(ix, iy, p, p->alpha, 0);
#if TARGET_PC
        fe10_menu_end();
#endif
    }
}
}
