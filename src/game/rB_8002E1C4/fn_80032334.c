#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* The colour is a local initializer (its template is lbl_804CCD2C): reading
 * an extern lbl_804CCD2C in C++ mode (the build's merged TU) CSEs its address
 * instead of using four @sda21 byte loads; the template gives the same code in
 * C and C++. */

extern const char lbl_80361390[0x200];
void unitInfoCardBackdropDraw(int x, int y, int w, int h);
void gfxDepthAddScoped(f32 a);
void gfxStateClearTextureScoped(void);

typedef struct PanelRGBA { u8 r, g, b, a; } PanelRGBA;
/* own view of the unit's person data (types.h leaves struct PersonData incomplete) */
struct PersonView { u8 pad[0x107]; s8 x107; s8 x108; };
extern void* lbl_804CA4EC;
void gfxDrawBegin(int a);
void gfxSetQuadPos(f32 x, f32 y);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(PanelRGBA* c);
#endif
void gfxSetQuadCorner1Y(f32 a);
void gfxTextSetOffsetX(f32 a, int b);
#if TARGET_PC
FE10_PROTO void gfxAppendText(char *);
#else
void gfxAppendText(int a);
#endif
void gfxDrawEnd(void);
int skillTableHasName(void* skills, void* sid);
s8 unitEffectiveSkill(BUnit* p);
s8 unitLaguzSkill(BUnit* p);
s8 unitBaseSkill(BUnit* p);
s16 unitEffectiveSpeed(BUnit* p); /* as in helpwin.h; the caller narrows it to s8 */
s8 unitLaguzSpeed(BUnit* p);
s8 unitBaseSpeed(BUnit* p);
void unitInfoStatBarDrawThunk(f32 x, f32 y, const char* key, int a, int b, int c, int d, int e);

/* skill/speed panel */
void unitInfoCardSkillSpeedDraw(
#if TARGET_PC
BUnit* p, int x, int y, char* icon
#else
BUnit* p, int x, int y, const char* icon /* as helpwin.h declares it */
#endif
)
{
    int base;
    unitInfoCardBackdropDraw(x + 0x16, y, 0xde, 0x55);
    gfxDepthAddScoped((-1.0f));
    gfxStateClearTextureScoped();
    gfxDrawBegin(5);
    gfxSetQuadPos(x + 0x22, y + 4);
    { PanelRGBA c = {0x92, 0x92, 0x92, 0xFF}; /* template lbl_804CCD2C */
    gfxSetColourPacked(&c); }
    gfxSetQuadCorner1Y((0.8f));
    gfxTextSetOffsetX((2.0f), 1);
#if TARGET_PC
    gfxAppendText(icon);
#else
    gfxAppendText((int)icon);
#endif
    gfxDrawEnd();
#if TARGET_PC
    p->x10c |= 2u;   /* low word of the big-endian 64-bit flags at +0x108: unit rescues somebody */
#else
    *(unsigned long long*)&p->x108 |= 2ULL;
#endif
    base = ((struct PersonView*)p->xf0)->x107;
    unitInfoStatBarDrawThunk(x + 0x1e, y + 0x1a, lbl_80361390 + 0x135, unitBaseSkill(p), unitLaguzSkill(p), unitEffectiveSkill(p),
                base, skillTableHasName(p->x12c, lbl_804CA4EC));
    base = ((struct PersonView*)p->xf0)->x108;
    unitInfoStatBarDrawThunk(x + 0x1e, y + 0x36, lbl_80361390 + 0x13d, unitBaseSpeed(p), unitLaguzSpeed(p), (s8)unitEffectiveSpeed(p),
                base, skillTableHasName(p->x12c, lbl_804CA4EC));
#if TARGET_PC
    p->x10c &= ~2u;
#else
    *(unsigned long long*)&p->x108 &= ~2ULL;
#endif
    gfxDepthAddScoped((1.0f));
}
