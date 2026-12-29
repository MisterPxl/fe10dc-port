#include "game/names.h"
#include "game/rP_80105B04/rp.h"
/* Big-endian stream readers: the argument points at the read cursor. */
static inline u32 Rd32(u8*& s) {
    u8* p = s;
    u32 v = (p[0] << 24) + (p[1] << 16) + (p[2] << 8) + p[3];
    s = p + 4;
    return v;
}
extern "C" {
u16 bufReadBE16(u8** s) {
    u8* p = *s;
    u16 v = (p[0] << 8) + p[1];
    *s = p + 2;
    return v;
}
u32 bufReadBE32Unchecked(u8** s) {
    return Rd32(*s);
}
u32 bufReadBE32(u8** s) {
    if (*s == 0) return 0;
    return Rd32(*s);
}
f32 bufReadF32(u8** s) {
    u32 v = Rd32(*s);
    return *(f32*)&v;
}
}
