#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* Save block serializers: fields to and from a byte stream. */
extern "C" {
void streamWriteU8(void*, u8);
void streamWriteU16(void*, u16);
void streamWriteU32Be(void*, u32);
void streamWriteU64Be(void*, u64);
void streamWriteBytes(void*, u32, void*);
u8 streamReadU8(void*);
u16 streamReadU16Be(void*);
u32 streamReadU32Be(void*);
u64 streamReadU64(void*);
void streamReadBytes(void*, u32, void*);
void settingsWriteToStream(void*, void*);
void settingsReadFromStream(void*, void*);
void* memset(void*, int, u32);
}
#if TARGET_PC
class SObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void wr(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    void rd(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C, a0); }
};
#else
class SObj {
public:
    virtual void wr(void*);
    virtual void rd(void*);
};
#endif
struct SaveRoot {
    u64 magic;
    u32 date;
    u32 ver;
    u64 v10;
    u32 v18;
    SObj o1C;
    u8 pad20[8];
    SObj o28;
    u8 pad2C[0x183C - 0x2C];
    u8 a183C[0x60];
    SObj o189C;
    u8 pad18A0[0x10];
    SObj o18B0;
    u8 pad18B4[0x10];
    SObj o18C4;
    u8 pad18C8[8];
    SObj o18D0;
    u8 pad18D4[8];
    SObj o18DC;
    u8 pad18E0[8];
    u16 v18E8;
    u16 v18EA;
    u16 v18EC;
    u16 v18EE;
    s16 v18F0;
    u16 v18F2;
    s16 v18F4;
    u16 v18F6;
    u8 a18F8[0x2D0];
    u8 v1BC8;
    u8 v1BC9;
    u8 a1BCA[2];
    u32 v1BCC;
};
struct SaveSys {
    u64 magic;
    u32 date;
    u32 ver;
    u64 v10;
    u32 v18;
    u32 v1C;
    u64 v20;
    u64 v28;
    u8 v30[8];
    u16 v38;
    u16 v3A;
    SObj o3C;
    u32 pad40;
    u8 o44[0x70 - 0x44];
    u8 a70[0x1000];
};
static inline void pair16(void* st, u16 a, s16 b) {
    streamWriteU16(st, a);
    streamWriteU16(st, b);
}
extern "C" {
void saveSystemDataWrite(SaveRoot* s, void* st) {
    streamWriteU64Be(st, s->magic);
    streamWriteU32Be(st, s->date);
    s->ver = 7;
    streamWriteU32Be(st, 7);
    streamWriteU64Be(st, s->v10);
    streamWriteU32Be(st, s->v18);
    s->o1C.wr(st);
    s->o28.wr(st);
    streamWriteBytes(st, 0x60, s->a183C);
    s->o189C.wr(st);
    s->o18B0.wr(st);
    s->o18C4.wr(st);
    s->o18D0.wr(st);
    s->o18DC.wr(st);
    streamWriteU16(st, s->v18E8);
    streamWriteU16(st, s->v18EA);
    streamWriteU16(st, s->v18EC);
    pair16(st, s->v18EE, s->v18F0);
    pair16(st, s->v18F2, s->v18F4);
    streamWriteU16(st, s->v18F6);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(st, 0x2D0, s->a18F8, "811248");
#else
    streamWriteBytes(st, 0x2D0, s->a18F8);
#endif
    streamWriteU8(st, s->v1BC8);
    streamWriteU8(st, s->v1BC9);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(st, 2, s->a1BCA, "2");
#else
    streamWriteBytes(st, 2, s->a1BCA);
#endif
    streamWriteU32Be(st, s->v1BCC);
}
void saveSystemDataRead(SaveRoot* s, void* st) {
    s->magic = streamReadU64(st);
    s->date = streamReadU32Be(st);
    s->ver = streamReadU32Be(st);
    s->v10 = streamReadU64(st);
    if (s->ver >= 6) {
        s->v18 = streamReadU32Be(st);
    }
    s->o1C.rd(st);
    s->o28.rd(st);
    streamReadBytes(st, 0x60, s->a183C);
    if (s->ver >= 5) {
        s->o189C.rd(st);
    }
    s->o18B0.rd(st);
    s->o18C4.rd(st);
    s->o18D0.rd(st);
    s->o18DC.rd(st);
    s->v18E8 = streamReadU16Be(st);
    s->v18EA = streamReadU16Be(st);
    s->v18EC = streamReadU16Be(st);
    s->v18EE = streamReadU16Be(st);
    s->v18F0 = streamReadU16Be(st);
    s->v18F2 = streamReadU16Be(st);
    s->v18F4 = streamReadU16Be(st);
    s->v18F6 = streamReadU16Be(st);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(st, 0x2D0, s->a18F8, "811248");
#else
    streamReadBytes(st, 0x2D0, s->a18F8);
#endif
    s->v1BC8 = streamReadU8(st);
    s->v1BC9 = streamReadU8(st);
    if (s->ver >= 7) {
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
        fe10_load_raw(st, 2, s->a1BCA, "2");
#else
        streamReadBytes(st, 2, s->a1BCA);
#endif
        s->v1BCC = streamReadU32Be(st);
    } else {
        memset(s->a1BCA, 0xFF, 2);
        s->v1BCC = -1;
    }
}
void saveSlotHeaderWrite(SaveSys* s, void* st) {
    streamWriteU64Be(st, s->magic);
    streamWriteU32Be(st, s->date);
    s->ver = 0x11;
    streamWriteU32Be(st, 0x11);
    streamWriteU64Be(st, s->v10);
    streamWriteU32Be(st, s->v18);
    streamWriteU32Be(st, s->v1C);
    streamWriteU64Be(st, s->v20);
    streamWriteU64Be(st, s->v28);
    streamWriteU8(st, s->v30[0]);
    streamWriteU8(st, s->v30[1]);
    streamWriteU8(st, s->v30[2]);
    streamWriteU8(st, s->v30[3]);
    streamWriteU8(st, s->v30[4]);
    streamWriteU8(st, s->v30[5]);
    streamWriteU8(st, s->v30[6]);
    streamWriteU8(st, s->v30[7]);
    streamWriteU16(st, s->v38);
    streamWriteU16(st, s->v3A);
    s->o3C.wr(st);
    settingsWriteToStream(s->o44, st);
    streamWriteBytes(st, 0x1000, s->a70);
}
void saveSlotHeaderRead(SaveSys* s, void* st) {
    s->magic = streamReadU64(st);
    s->date = streamReadU32Be(st);
    s->ver = streamReadU32Be(st);
    s->v10 = streamReadU64(st);
    s->v18 = streamReadU32Be(st);
    s->v1C = streamReadU32Be(st);
    s->v20 = streamReadU64(st);
    s->v28 = streamReadU64(st);
    s->v30[0] = streamReadU8(st);
    s->v30[1] = streamReadU8(st);
    s->v30[2] = streamReadU8(st);
    s->v30[3] = streamReadU8(st);
    {
        u8 x = streamReadU8(st);
        s->v30[4] = x;
        if (x < 1) {
            s->v30[4] = 1;
        }
    }
    s->v30[5] = streamReadU8(st);
    s->v30[6] = streamReadU8(st);
    s->v30[7] = streamReadU8(st);
    s->v38 = streamReadU16Be(st);
    s->v3A = streamReadU16Be(st);
    s->o3C.rd(st);
    settingsReadFromStream(s->o44, st);
    streamReadBytes(st, 0x1000, s->a70);
}

}
