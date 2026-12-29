#include "game/names.h"
#include "game/rP_80105B04/rp.h"
/* User options record. */
#if TARGET_PC
struct Opt {
    u32 a30 : 2;
    u32 a29 : 1;
    u32 a28 : 1;
    u32 a27 : 1;
    u32 a25 : 2;
    u32 a24 : 1;
    u32 a23 : 1;
    u32 a22 : 1;
    u32 a20 : 2;
    u32 a19 : 1;
    u32 a14 : 5;
    u32 a12 : 2;
    u32 a11 : 1;
    u32 a10 : 1;
    u32 a8 : 2;
    u32 a7 : 1;
    u32 a6 : 1;
    u32 a5 : 1;
    u32 a3 : 2;
    u32 a2 : 1;
    u32 a0 : 2;
    u32 b10 : 22;
    u32 b8 : 2;
    u32 b6 : 2;
    u32 b5 : 1;
    u32 b4 : 1;
    u32 b0 : 4;
    u8 x8, x9, xa, xb, xc, xd, xe, xf, x10, x11;
    u16 x12;
    u32 x14, x18, x1c;
    u8 x20, x21, x22, x23;
    u32 x24, x28;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Opt {
    u32 a0 : 2;
    u32 a2 : 1;
    u32 a3 : 2;
    u32 a5 : 1;
    u32 a6 : 1;
    u32 a7 : 1;
    u32 a8 : 2;
    u32 a10 : 1;
    u32 a11 : 1;
    u32 a12 : 2;
    u32 a14 : 5;
    u32 a19 : 1;
    u32 a20 : 2;
    u32 a22 : 1;
    u32 a23 : 1;
    u32 a24 : 1;
    u32 a25 : 2;
    u32 a27 : 1;
    u32 a28 : 1;
    u32 a29 : 1;
    u32 a30 : 2;
    u32 b0 : 4;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 2;
    u32 b8 : 2;
    u32 b10 : 22;
    u8 x8, x9, xa, xb, xc, xd, xe, xf, x10, x11;
    u16 x12;
    u32 x14, x18, x1c;
    u8 x20, x21, x22, x23;
    u32 x24, x28;
};
#endif
extern "C" {
void saveGameBlockAddress();
void streamReadBytes(void* r, int n, void* p);
void streamWriteBytes(void* w, int n, void* p);
u8 streamReadU8(void* r);
u16 streamReadU16Be(void* r);
u32 streamReadU32Be(void* r);
void streamWriteU8(void* w, int v);
void streamWriteU16(void* w, int v);
void streamWriteU32Be(void* w, int v);
u8 fn_80325A2C();

void settingsWriteToStream(Opt* o, void* w);
void settingsReadFromStream(Opt* o, void* r) {
    saveGameBlockAddress();
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(r, 8, o, "4");
#else
    streamReadBytes(r, 8, o);
#endif
    o->x8 = streamReadU8(r);
    o->x9 = streamReadU8(r);
    o->xa = streamReadU8(r);
    if ((s8)o->xa == 0) o->xa = 0x40;
    o->xb = streamReadU8(r);
    o->xc = streamReadU8(r);
    o->xd = streamReadU8(r);
    o->xe = streamReadU8(r);
    o->xf = streamReadU8(r);
    o->x10 = streamReadU8(r);
    o->x11 = streamReadU8(r);
    o->x12 = streamReadU16Be(r);
    o->x14 = streamReadU32Be(r);
    o->x18 = streamReadU32Be(r);
    o->x1c = streamReadU32Be(r);
}
static inline int Sound() {
    switch (fn_80325A2C()) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 2;
    default: return 1;
    }
}
void optionsResetDefaults(Opt* o);
void optionsDefaultsFromSound(Opt* o) {
    o->xd = 100;
    o->xe = 100;
    o->xf = 100;
    o->x10 = 100;
    o->a3 = 1;
    o->b8 = 1;
    o->a20 = Sound();
}
void soundSetOutputMode(int v);
void inputGlobalFlagsClear(int v);
void inputGlobalFlagsSet(int v);
void soundGroupLevelRampSet0(f32 v, f32 k);
void soundGroupLevelRampSet1(f32 v, f32 k);
void soundGroupLevelRampSet2(f32 v, f32 k);
void soundGroupLevelRampSet3(f32 v, f32 k);
void screenAdjustRecordSet(s8 a, s8 b, s8 c);
void optionsApplyAll(Opt* o) {
    soundGroupLevelRampSet0(o->xd / 100.0f, 0.0f);
    soundGroupLevelRampSet1(o->xf / 100.0f, 0.0f);
    soundGroupLevelRampSet2(o->xe / 100.0f, 0.0f);
    soundGroupLevelRampSet3(o->x10 / 100.0f, 0.0f);
    switch (o->a20) {
    case 2:
        soundSetOutputMode(2);
        break;
    case 1:
        soundSetOutputMode(0);
        break;
    case 0:
        soundSetOutputMode(3);
        break;
    default:
        soundSetOutputMode(0);
        break;
    }
    if (!o->b5) inputGlobalFlagsClear(1);
    else inputGlobalFlagsSet(1);
    screenAdjustRecordSet(o->xb, o->xc, o->xa);
    switch (o->b8) {
    case 2:
        inputGlobalFlagsClear(6);
        return;
    case 0:
        inputGlobalFlagsClear(6);
        inputGlobalFlagsSet(2);
        return;
    case 1:
        inputGlobalFlagsSet(6);
        return;
    }
}
}
