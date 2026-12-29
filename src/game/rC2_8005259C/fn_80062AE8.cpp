#include "game/names.h"
/* Save and load of the global game data (lbl_803CAB38). The save version is at +0xC of saveGameBlockAddress()'s result. */
#include "game/rC2_8005259C/types.h"
#if TARGET_PC
class SaveObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08(void* s) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, s); }
    void v0C(void* s) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C, s); }
};
#else
class SaveObj {
public:
    virtual void v08(void* s);
    virtual void v0C(void* s);
};
#endif
struct OldData { u8 pad[0x300]; u8 bits[0xc]; };
struct SavePair { s8 a; s8 b; };
struct SaveData {
    u8 h0[0x10];
    u8 b10, b11;
    u16 h12;
    u8 c14[4];
    u8 a18[0xc];
    u8 a24[0xc];
    u8 a30[0x24];
    u8 a54[0x3c];
    u8 b90, b91, b92;
    u8 p93;
    u16 h94, h96, h98;
    u8 b9a, b9b, b9c, b9d, b9e, b9f;
    u64 ta0, ta8;
    u32 wb0, wb4;
    u16 hb8, hba;
    int wbc;
    u16 hc0, hc2, hc4, hc6;
    u32 wc8, wcc, wd0, wd4;
    SaveObj od8;
    u8 pdc[0x10];
    SaveObj oec;
    u8 pf0[0x10];
    SaveObj o100;
    u8 p104[0x30];
    u8 a134[8];
    u8 a13c[0x408];
    u8 bits[0x10];
    u8 a554[0x3c0];
    u8 a914[0x20];
    f32 x934, y938;
    u8 p93c[0x18];
    u8 n954;
    SavePair pairs[1];
};
extern "C" {
void streamWriteBytes(void* s, int n, void* p);
#if TARGET_PC
FE10_PROTO void streamWriteStringPadded(void* s, int n, ptr32<const void>);
#else
void streamWriteStringPadded(void* s, int n, void* p);
#endif
void streamWriteU8(void* s, u8 v);
void streamWriteU16(void* s, u16 v);
void streamWriteU32Be(void* s, u32 v);
void streamWriteU64Be(void* s, u64 v);
#if TARGET_PC
FE10_PROTO void unitLinkWrite(void* p, void*);
#else
void unitLinkWrite(void* p, void* s);
#endif
void streamReadBytes(void* s, int n, void* p);
u8 streamReadU8(void* s);
u16 streamReadU16Be(void* s);
u32 streamReadU32Be(void* s);
u64 streamReadU64(void* s);
f32 streamReadF32Be(void* s);
u16 randStir(void);
void* saveGameBlockAddress(void);
void wordFill(void* p, int v, int n);
void gameDataMoneySet(SaveData* g, u32 v);
void gameDataBonusExpSet(SaveData* g, f32 v);
void saveReadWarRecords(void* p, void* s);
#if TARGET_PC
FE10_PROTO void unitLinkRead(void* p, void*);
#else
void unitLinkRead(void* p, void* s);
#endif
}

extern "C" void saveWriteGameData(SaveData* g, void* s) {
    s8 n;
    SaveData* q;
    int i;
    s8 j;
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(s, 0x10, g, "2");
#else
    streamWriteBytes(s, 0x10, g);
#endif
    streamWriteU8(s, g->b10);
    streamWriteU8(s, g->b11);
    streamWriteU16(s, g->h12);
    for (i = 0; i < 4; i++) {
        streamWriteU8(s, g->c14[i]);
    }
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(s, 0xc, g->a18, "4");
#else
    streamWriteBytes(s, 0xc, g->a18);
#endif
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(s, 0xc, g->a24, "4");
#else
    streamWriteBytes(s, 0xc, g->a24);
#endif
    streamWriteBytes(s, 0x24, g->a30);
    streamWriteBytes(s, 0x3c, g->a54);
    streamWriteU8(s, g->b90);
    streamWriteU8(s, g->b91);
    streamWriteU8(s, g->b92);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(s, 6, &g->h94, "2");
#else
    streamWriteBytes(s, 6, &g->h94);
#endif
    streamWriteU8(s, (u8)(int)g->x934);
    streamWriteU8(s, (u8)(int)g->y938);
    streamWriteU8(s, g->b9c);
    streamWriteU8(s, g->b9d);
    streamWriteU8(s, g->b9e);
    streamWriteU8(s, g->b9f);
    streamWriteU64Be(s, g->ta0);
    streamWriteU64Be(s, g->ta8);
    streamWriteU32Be(s, g->wb0);
    streamWriteU32Be(s, g->wb4);
    streamWriteU16(s, g->hb8);
    streamWriteU16(s, g->hba);
    streamWriteU32Be(s, g->wbc);
    streamWriteU16(s, g->hc0);
    streamWriteU16(s, g->hc2);
    streamWriteU16(s, g->hc4);
    streamWriteU16(s, g->hc6);
    streamWriteU32Be(s, g->wc8);
    streamWriteU32Be(s, g->wcc);
    streamWriteU32Be(s, g->wd0);
    streamWriteU32Be(s, g->wd4);
    g->od8.v08(s);
    g->oec.v08(s);
    unitLinkWrite(g->a134, s);
    unitLinkWrite(g->a13c, s);
    streamWriteBytes(s, 0x10, g->bits);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(s, 0x3c0, g->a554, "1124224");
#else
    streamWriteBytes(s, 0x3c0, g->a554);
#endif
    streamWriteStringPadded(s, 0x18, g->a914);
    {
        n = (s8)g->n954;
        streamWriteU8(s, n);
        q = g;
        for (j = 0; j < n; j++) {
            streamWriteU8(s, q->pairs[0].a);
            streamWriteU8(s, q->pairs[0].b);
            q = (SaveData*)((u8*)q + 2);
        }
    }
    g->o100.v08(s);
}

static inline int oldBit(OldData* o, int i) {
    if (i < 0 || i >= 0x60) {
        return 0;
    }
    return (o->bits[i >> 3] & (1 << (i & 7))) != 0;
}
static inline void setBit(SaveData* g, int i) {
    if (i >= 0 && i < 0x80) {
        if (i >= 0 && i < 0x80) {
            g->bits[i >> 3] |= 1 << (i & 7);
        }
    }
}
static inline void clearBit(SaveData* g, int i) {
    if (i >= 0 && i < 0x80) {
        g->bits[i >> 3] &= ~(1 << (i & 7));
    }
}

#pragma use_lmw_stmw on
extern "C" void saveReadGameData(SaveData* g, void* s) {
    OldData old;
    u32* v = (u32*)saveGameBlockAddress();
    int i;
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(s, 0x10, g, "2");
#else
    streamReadBytes(s, 0x10, g);
#endif
    g->b10 = streamReadU8(s);
    g->b11 = streamReadU8(s);
    g->h12 = streamReadU16Be(s);
    for (i = 0; i < 4; i++) {
        g->c14[i] = streamReadU8(s);
    }
    if (v[3] < 0xc) {
        wordFill(g->a18, 0, 0xc);
        wordFill(g->a24, 0, 0xc);
        gameDataMoneySet(g, streamReadU32Be(s));
        gameDataBonusExpSet(g, streamReadF32Be(s));
    } else {
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
        fe10_load_raw(s, 0xc, g->a18, "4");
#else
        streamReadBytes(s, 0xc, g->a18);
#endif
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
        fe10_load_raw(s, 0xc, g->a24, "4");
#else
        streamReadBytes(s, 0xc, g->a24);
#endif
    }
    if (v[3] < 0xe) {
        int k;
        for (k = 0; k < 8; k++) {
            ((u8(*)[0xc])g->a30)[k][0] = 0;
        }
        streamReadBytes(s, 0x24, g->a30);
        streamReadBytes(s, 0x24, g->a54);
    } else {
        streamReadBytes(s, 0x24, g->a30);
        streamReadBytes(s, 0x3c, g->a54);
    }
    g->b90 = streamReadU8(s);
    g->b91 = streamReadU8(s);
    g->b92 = streamReadU8(s);
    if (v[3] < 9) {
        g->h94 = randStir();
        g->h96 = randStir();
        g->h98 = randStir();
    } else {
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
        fe10_load_raw(s, 6, &g->h94, "2");
#else
        streamReadBytes(s, 6, &g->h94);
#endif
    }
    g->b9a = streamReadU8(s);
    g->b9b = streamReadU8(s);
    g->b9c = streamReadU8(s);
    g->b9d = streamReadU8(s);
    g->b9e = streamReadU8(s);
    g->b9f = streamReadU8(s);
    g->ta0 = streamReadU64(s);
    g->ta8 = streamReadU64(s);
    g->wb0 = streamReadU32Be(s);
    g->wb4 = streamReadU32Be(s);
    g->hb8 = streamReadU16Be(s);
    g->hba = streamReadU16Be(s);
    if (v[3] < 0x10) {
        g->wbc = (s16)streamReadU16Be(s);
    } else {
        g->wbc = streamReadU32Be(s);
    }
    g->hc0 = streamReadU16Be(s);
    g->hc2 = streamReadU16Be(s);
    g->hc4 = streamReadU16Be(s);
    g->hc6 = streamReadU16Be(s);
    g->wc8 = streamReadU32Be(s);
    g->wcc = streamReadU32Be(s);
    g->wd0 = streamReadU32Be(s);
    g->wd4 = streamReadU32Be(s);
    g->od8.v0C(s);
    g->oec.v0C(s);
    unitLinkRead(g->a134, s);
    unitLinkRead(g->a13c, s);
    if (v[3] < 0xf) {
        streamReadBytes(s, 0xc, old.bits);
        for (i = 0; i < 0x80; i++) {
            clearBit(g, i);
        }
        for (i = 0; i < 0x16; i++) {
            if (oldBit(&old, i)) {
                setBit(g, i);
            }
        }
        for (i = 0x5f; i >= 0x16; i--) {
            int k = i + 0x20;
            if (oldBit(&old, i)) {
                setBit(g, k);
            }
        }
    } else {
        streamReadBytes(s, 0x10, g->bits);
    }
    saveReadWarRecords(g->a554, s);
    streamReadBytes(s, 0x18, g->a914);
    {
        s8 n = streamReadU8(s);
        s8 a;
        s8 j;
        g->n954 = 0;
        for (j = 0; j < n; j++) {
            a = streamReadU8(s);
            s8 b = streamReadU8(s);
            g->pairs[(s8)g->n954].a = a;
            g->pairs[(s8)g->n954].b = b;
            g->n954++;
        }
    }
    g->o100.v0C(s);
}
#pragma use_lmw_stmw off
