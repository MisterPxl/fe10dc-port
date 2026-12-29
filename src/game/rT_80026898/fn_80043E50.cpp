#include "game/names.h"
/* Map music selection per frame (names guessed). */
#include "game/rT_80026898/types.h"
#if TARGET_PC
typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    u8 pad12[0x144 - 0x12];
    FE10_P32(char) names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#else
typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    u8 pad12[0x144 - 0x12];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#endif
#if TARGET_PC
struct BgmT { FE10_BP32(const char) name; };   /* sound table record: file data, big-endian */
#else
struct BgmT { const char* name; };
#endif
#if TARGET_PC
class Bgm {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
    void v28(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, a0); }
    void v2C(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    void v38(f32 a0, f32 a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0, a1); }
    u8 pad4[8];
    FE10_P32(BgmT) c;
};
#else
class Bgm {
public:
    virtual void v8();
    virtual void vC();
    virtual int v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(int);
    virtual void v28(int);
    virtual void v2C(int);
    virtual void v30();
    virtual int v34();
    virtual void v38(f32, f32);
    u8 pad4[8];
    BgmT* c;
};
#endif
extern "C" {
extern FlagTable lbl_803CAB38;
extern char lbl_80361684[0xbc];
extern int lbl_804CB2D0;
u32 stringHash(const char*);
int fn_80291188(const char*, const char*);
u8* gameDataCurrentChapterRecord(void*);
int bgmMuteFlagGet();
#if TARGET_PC
FE10_PROTO ptr32<const char> soundMapBgmSlotFind(u8*, u8);
FE10_PROTO ptr32<const char> soundMapBgmLookup(u8*, u8);
#else
const char* soundMapBgmSlotFind(u8*, u8);
const char* soundMapBgmLookup(u8*, u8);
#endif
void soundBgmStopByName(const char*, f32);
#if TARGET_PC
FE10_PROTO struct Proc * nodeTableFindByName(const char*);
#else
int nodeTableFindByName(const char*);
#endif
Bgm* soundBgmSlotGet(int);
void soundBgmStartInSlot(int, const char*, f32);
int soundBgmFindByName(const char*);
int soundSfxFindByName(const char*);

static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* const& name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}
static inline bool Has(const char* s) { return (s8)soundBgmFindByName(s) != -1; }

void mapMusicStep() {
    /*P*/
    const char* name;
    u8* ch;
    Bgm* o;
    /*E*/
    ch = gameDataCurrentChapterRecord(&lbl_803CAB38);
    if (bgmMuteFlagGet()) {
        name = soundMapBgmSlotFind(gameDataCurrentChapterRecord(&lbl_803CAB38), lbl_803CAB38.b11);
        soundBgmStopByName(name, 400.0f);
        return;
    }
    if (nodeTableFindByName(lbl_80361684 + 8)) {
        name = lbl_80361684 + 0x13;
        lbl_804CB2D0 = 10;
    } else {
        if (lbl_804CB2D0 > 0) {
            lbl_804CB2D0--;
            return;
        }
        name = soundMapBgmLookup(ch, lbl_803CAB38.b11);
    }
    if (!flagGet(&lbl_803CAB38, lbl_80361684 + 0x1E)) {
        o = soundBgmSlotGet(0);
        if (!o || !o->v10()) {
            soundBgmStartInSlot(0, name, 0.0f);
            return;
        }
        if (fn_80291188(o->c->name, name)) {
            o->v24(1000);
            o->vC();
            return;
        }
    }
    {
        int k = (s8)soundBgmFindByName(name);
        if (k == -1) return;
        o = soundBgmSlotGet(k);
    }
    if (Has(soundMapBgmSlotFind(gameDataCurrentChapterRecord(&lbl_803CAB38), lbl_803CAB38.b11)) == 1 || (s8)soundSfxFindByName(lbl_80361684 + 0x2A) != -1 || (s8)soundSfxFindByName(lbl_80361684 + 0x3B) != -1) {
        if (o && !o->v34()) {
            o->v28(200);
        }
    } else {
        if (o && o->v34()) {
            o->v2C(1000);
            o->v38(1.0f, 1000.0f);
        }
    }
}
}
