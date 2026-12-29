#include "game/rB_8002E1C4/types.h"

/* The colour is a local initializer (its template is lbl_804CCD2C): reading
 * an extern lbl_804CCD2C in C++ mode (the build's merged TU) CSEs its address
 * instead of using four @sda21 byte loads; the template gives the same code in
 * C and C++. */

extern const char lbl_80361390[0x200];
void fn_80031ED4(int x, int y, int w, int h);
void fn_8006E030(f32 a);
void fn_8006E068(void);

typedef struct PanelRGBA { u8 r, g, b, a; } PanelRGBA;
/* own view of the unit's person data (types.h leaves struct PersonData incomplete) */
struct PersonView { u8 pad[0x107]; s8 x107; s8 x108; };
extern void* lbl_804CA4EC;
void fn_800800D4(int a);
void fn_80080330(f32 x, f32 y);
#if TARGET_PC
FE10_PROTO void fn_80080508(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) fn_80080508(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void fn_80080508(PanelRGBA* c);
#endif
void fn_80080A94(f32 a);
void fn_80080ABC(f32 a, int b);
#if TARGET_PC
FE10_PROTO void fn_80080C24(char *);
#else
void fn_80080C24(int a);
#endif
void fn_80080308(void);
int fn_8011B77C(void* skills, void* sid);
s8 fn_80123AC4(BUnit* p);
s8 fn_80122990(BUnit* p);
s8 fn_8012255C(BUnit* p);
s16 fn_80123BF0(BUnit* p); /* as in helpwin.h; the caller narrows it to s8 */
s8 fn_80122AA0(BUnit* p);
s8 fn_801225AC(BUnit* p);
void fn_801C6E64(f32 x, f32 y, const char* key, int a, int b, int c, int d, int e);

/* skill/speed panel */
void fn_80032334(
#if TARGET_PC
BUnit* p, int x, int y, char* icon
#else
BUnit* p, int x, int y, const char* icon /* as helpwin.h declares it */
#endif
)
{
    int base;
    fn_80031ED4(x + 0x16, y, 0xde, 0x55);
    fn_8006E030((-1.0f));
    fn_8006E068();
    fn_800800D4(5);
    fn_80080330(x + 0x22, y + 4);
    { PanelRGBA c = {0x92, 0x92, 0x92, 0xFF}; /* template lbl_804CCD2C */
    fn_80080508(&c); }
    fn_80080A94((0.8f));
    fn_80080ABC((2.0f), 1);
#if TARGET_PC
    fn_80080C24(icon);
#else
    fn_80080C24((int)icon);
#endif
    fn_80080308();
#if TARGET_PC
    p->x10c |= 2u;   /* low word of the big-endian 64-bit flags at +0x108: unit rescues somebody */
#else
    *(unsigned long long*)&p->x108 |= 2ULL;
#endif
    base = ((struct PersonView*)p->xf0)->x107;
    fn_801C6E64(x + 0x1e, y + 0x1a, lbl_80361390 + 0x135, fn_8012255C(p), fn_80122990(p), fn_80123AC4(p),
                base, fn_8011B77C(p->x12c, lbl_804CA4EC));
    base = ((struct PersonView*)p->xf0)->x108;
    fn_801C6E64(x + 0x1e, y + 0x36, lbl_80361390 + 0x13d, fn_801225AC(p), fn_80122AA0(p), (s8)fn_80123BF0(p),
                base, fn_8011B77C(p->x12c, lbl_804CA4EC));
#if TARGET_PC
    p->x10c &= ~2u;
#else
    *(unsigned long long*)&p->x108 &= ~2ULL;
#endif
    fn_8006E030((1.0f));
}
