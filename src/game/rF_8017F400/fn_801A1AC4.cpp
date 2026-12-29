#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
struct TIp { u8 p0[0xC4]; FE10_P32(void) xC4; u8 pC8[0x14]; f32 xDC, xE0; u8 pE4[0x10]; f32 xF4, xF8; u8 pFC[0x10]; f32 x10C, x110; };
#else
struct TIp { u8 p0[0xC4]; void* xC4; u8 pC8[0x14]; f32 xDC, xE0; u8 pE4[0x10]; f32 xF4, xF8; u8 pFC[0x10]; f32 x10C, x110; };
#endif
struct Proc { u8 pad[0x2E]; u8 x2E; };
extern u8 lbl_80388A70[0x20];
extern u8 lbl_8041EB20[0x124];
extern char lbl_8036CA00[];
extern Proc* procFindByScript(u8*);
extern void procCreate(u8*, void*);
extern void* memset(void*, int, u32);
extern void pathBuildLanguage(const char*, const char*, char*);
#if TARGET_PC
extern void tplLoadAndBind(void*, const char*);
#else
extern void tplLoadAndBind(void**, const char*);
#endif
extern void soundSfxStart(const char*, f32);
extern void helpWindowShowText(TIp*, const char*, f32, f32);
extern void helpWindowShowItem(TIp*, void*, f32, f32);
static inline BOOL Alive(void) { Proc* h = procFindByScript(lbl_80388A70); if (h == 0) return 0; return h->x2E == 0; }
static inline void Open(TIp* p, f32 x, f32 y) {
    char buf[0x60];
    char* b = lbl_8036CA00;
    p->xDC = x;
    p->xE0 = y;
    p->xF4 = x;
    p->xF8 = y;
    p->x10C = 0.0f;
    p->x110 = 0.0f;
    pathBuildLanguage(b + 0x6F, b + 0x80, buf);
    tplLoadAndBind(&p->xC4, buf);
    soundSfxStart(b + 0x85, 0.0f);
}
void helpWindowOpenFromList(TIp* p, void* parent, const char* s, f32 x, f32 y) {
    if (Alive()) return;
    procCreate(lbl_80388A70, parent);
    memset(lbl_8041EB20, 0, 0x124);
    Open(p, x, y);
    helpWindowShowText(p, s, x, y);
}
void helpWindowOpenForItem(TIp* p, void* parent, void* s, f32 x, f32 y) {
    if (Alive()) return;
    procCreate(lbl_80388A70, parent);
    memset(lbl_8041EB20, 0, 0x124);
    Open(p, x, y);
    helpWindowShowItem(p, s, x, y);
}
}
