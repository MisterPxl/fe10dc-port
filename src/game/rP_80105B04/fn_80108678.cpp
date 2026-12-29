#include "game/names.h"
#include "game/rP_80105B04/rp.h"
struct Color { u8 r, g, b, a; };
#if TARGET_PC
struct CS { FE10_P32(u8) item; u8 uses; u8 f01 : 1; u8 f02 : 1; u8 f04 : 1; u8 f08 : 1; u8 f10 : 1; u8 f20 : 1; u8 f40 : 1; u8 f80 : 1; char name[0x18]; s8 mt, hit, crt, wt; Color col; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct CS { u8* item; u8 uses; u8 f80 : 1; u8 f40 : 1; u8 f20 : 1; u8 f10 : 1; u8 f08 : 1; u8 f04 : 1; u8 f02 : 1; u8 f01 : 1; char name[0x18]; s8 mt, hit, crt, wt; Color col; };
#endif
extern "C" {
extern Color lbl_804CDC08;
const Color* colourRecordDefaultTint(CS* s);
const Color* colourRecordTint(CS* s);
BOOL colourRecordHasOverride(CS* s);
#if TARGET_PC
/* host: the original returns the address of a stack copy of the default colour (dangling
   once the inline returns; on the Wii the slot survived by luck). Under clang the slot is
   reused, so the battle sword's blade got a random tint. Return the global itself. */
#define DEFCOL { return &lbl_804CDC08; }
#else
#define DEFCOL { Color t = lbl_804CDC08; return &t; }
#endif
#pragma auto_inline off
static inline const Color* T1() DEFCOL
static inline const Color* T2() { return T1(); }
static inline const Color* A0(CS* s) { if (s->f20) { return colourRecordTint(s); } DEFCOL }
static inline const Color* A1(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A0(s); } DEFCOL }
static inline const Color* A2(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A1(s); } return T1(); }
const Color* colourRecordDefaultTint(CS* s) {
 if (s->f20) { if (s->f20) return &s->col; return A2(s); }
 DEFCOL
}
static inline const Color* B0(CS* s) { if (s->f20) { if (colourRecordHasOverride(s)) return &s->col; return colourRecordDefaultTint(s); } DEFCOL }
static inline const Color* B1(CS* s) { if (s->f20) { if (s->f20) return &s->col; return B0(s); } DEFCOL }
const Color* colourRecordTint(CS* s) {
 if (s->f20) return &s->col;
 return B1(s);
}
}
