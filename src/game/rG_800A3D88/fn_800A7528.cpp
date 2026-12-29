#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Data table accessors. Each table blob starts with a header that
// bufReadBE16 (stream read/skip) consumes: the first read returns the entry count.

extern "C" {

extern u8* lbl_804CB650;
extern u8* lbl_804CB658;
extern u8* lbl_804CB668;
extern u8* lbl_804CB66C;
extern u8* lbl_804CB670;
extern u8* lbl_804CB674;
extern u8* lbl_804CB678;
extern u8* lbl_804CB67C;
extern u8* lbl_804CB680;
extern u8* lbl_804CB688;

int bufReadBE16(u8**);
int fn_80291188(const char*, const char*);

static inline u16 Count(u8* tbl) {
    u8* r = tbl;
    u16 n = bufReadBE16(&r);
    bufReadBE16(&r);
    return n;
}

static inline u8* Data(u8* tbl) {
    u8* r = tbl;
    bufReadBE16(&r);
    bufReadBE16(&r);
    return r;
}

/* Inside an inline, the same reads only colour correctly as bare blocks. */
#define TBL_COUNT(n, tbl) { u8* r_ = tbl; n = (u16)bufReadBE16(&r_); bufReadBE16(&r_); }
#define TBL_DATA(e, T, tbl) { u8* r_ = tbl; bufReadBE16(&r_); bufReadBE16(&r_); e = (T*)r_; }
#if TARGET_PC   /* name lists: 32-bit pointer slots (FE10Battle.cms relocated natively) */
#define FE10_STRSLOT FE10_P32(const char)
#else
#define FE10_STRSLOT const char*
#endif

#if TARGET_PC
struct Entry154 {
    FE10_P32(const char) name;
    u8 pad[0x150];
};
#else
struct Entry154 {
    const char* name;
    u8 pad[0x150];
};
#endif

Entry154* battleUnitRecordByName(const char* name) {
    if (name == NULL) {
        return NULL;
    }
    int n = Count(lbl_804CB650);
    Entry154* e = (Entry154*)Data(lbl_804CB650);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, name) == 0) {
            return e;
        }
    }
    return NULL;
}

u8* battleFootEffectAt(int i) {
    if (i < 0) {
        return NULL;
    }
    return Data(lbl_804CB658) + i * 0x18;
}

#if TARGET_PC
struct Entry8 {
    FE10_P32(const char) name;
    s32 v;
};
#else
struct Entry8 {
    const char* name;
    s32 v;
};
#endif

#if TARGET_PC
struct Entry10 {
    FE10_P32(const char) name;
    u8 pad[0xC];
};
#else
struct Entry10 {
    const char* name;
    u8 pad[0xC];
};
#endif

static inline int Index10(const char* name) {
    if (name == NULL) {
        return -1;
    }
    int n;
    Entry10* e;
    int i;
    TBL_COUNT(n, lbl_804CB668);
    TBL_DATA(e, Entry10, lbl_804CB668);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline Entry10* At10(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry10*)Data(lbl_804CB668) + i;
}

Entry10* battleMapDataByName(const char* name) {
    return At10(Index10(name));
}

int battleSkyIndexByName(const char* name) {
    if (name == NULL) {
        return -1;
    }
    int n = Count(lbl_804CB66C);
    Entry8* e = (Entry8*)Data(lbl_804CB66C);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            return i;
        }
    }
    return -1;
}

Entry8* battleSkyAt(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry8*)Data(lbl_804CB66C) + i;
}

#if TARGET_PC
struct Entry14 {
    FE10_P32(const char) name;
    FE10_P32(const char) name2;
    u8 pad[0xC];
};
#else
struct Entry14 {
    const char* name;
    const char* name2;
    u8 pad[0xC];
};
#endif

static inline int Index14(const char* name) {
    if (name == NULL) {
        return -1;
    }
    int n;
    Entry14* e;
    int i;
    TBL_COUNT(n, lbl_804CB670);
    TBL_DATA(e, Entry14, lbl_804CB670);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline Entry14* At14(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry14*)Data(lbl_804CB670) + i;
}

Entry14* battleSkillByName(const char* name) {
    return At14(Index14(name));
}

#if TARGET_PC
/* the name slot of the caller's record: native in battle-sequence data, big-endian in file
   records (FE10Data) -- take the form that is a Wii address */
static inline int EfWii(u32 v) {   /* MEM1, the widened data (0x84..) or MEM2: not the gaps between */
    return v - 0x80000000u < 0x01800000u || v - 0x84000000u < 0x04000000u || v - 0x90000000u < 0x04000000u;
}
static inline u32 EfName(const char* const* name) {
    u32 v = *(const u32*)name;
    if (EfWii(v)) return v;
    u32 b = __builtin_bswap32(v);
    return EfWii(b) ? b : v;
}
#endif
Entry14* battleSkillBySecondName(const char** name) {
    if (name != NULL) {
        int n = Count(lbl_804CB670);
        Entry14* e = (Entry14*)Data(lbl_804CB670);
        for (int i = 0; i < n; i++, e++) {
#if TARGET_PC   /* the caller's name field is a 32-bit slot */
            if (fn_80291188(e->name2, (const char*)fe10_p32(EfName(name))) == 0) {
#else
            if (fn_80291188(e->name2, *name) == 0) {
#endif
                return e;
            }
        }
    }
    return NULL;
}

#if TARGET_PC
struct Entry24 {
    FE10_P32(const char) name;
    FE10_P32(const char) name2;
    u8 pad[0x1C];
};
#else
struct Entry24 {
    const char* name;
    const char* name2;
    u8 pad[0x1C];
};
#endif

int battleWeaponIndexByName(const char* name) {
    if (name == NULL) {
        return -1;
    }
    int n = Count(lbl_804CB674);
    Entry24* e = (Entry24*)Data(lbl_804CB674);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            return i;
        }
    }
    return -1;
}

Entry24* battleWeaponAt(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry24*)Data(lbl_804CB674) + i;
}

static inline int Index24(const char* name) {
    if (name == NULL) {
        return -1;
    }
    int n;
    Entry24* e;
    int i;
    TBL_COUNT(n, lbl_804CB674);
    TBL_DATA(e, Entry24, lbl_804CB674);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline Entry24* At24(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry24*)Data(lbl_804CB674) + i;
}

Entry24* battleWeaponByName(const char* name) {
    return At24(Index24(name));
}

#if TARGET_PC   /* campaigns (port/editor/campaign_host.cpp): the record whose weapon model an item has */
void* (*fe10_item_look)(void* item) = 0;
#endif
Entry24* battleWeaponByItemId(u8** p) {
#if TARGET_PC   /* p is an item record: its first word is a 32-bit pointer to the id ("IID_...") */
    if (fe10_item_look) p = (u8**)fe10_item_look(p);
    const char* s = (const char*)fe10_p32(*(u32*)p) + 4;
#else
    const char* s = (const char*)(*p + 4);
#endif
    int n = Count(lbl_804CB674);
    Entry24* e = (Entry24*)Data(lbl_804CB674);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name2, s) == 0) {
            return e;
        }
    }
    return NULL;
}

Entry8* battleWeaponTypeAt(int i) {
    if (i < 0) {
        return NULL;
    }
    return (Entry8*)Data(lbl_804CB678) + i;
}

#if TARGET_PC
struct EntryC {
    FE10_P32(const char) name;
    u8 pad[8];
};
#else
struct EntryC {
    const char* name;
    u8 pad[8];
};
#endif

int battleMotionIndexByName(const char* name) {
    if (name == NULL) {
        return 0;
    }
    int n = Count(lbl_804CB67C);
    EntryC* e = (EntryC*)Data(lbl_804CB67C);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(name, e->name) == 0) {
            return i;
        }
    }
    return -1;
}

EntryC* battleMotionAt(int i) {
    if (i < 0) {
        return NULL;
    }
    return (EntryC*)Data(lbl_804CB67C) + i;
}

EntryC* battleCamFileByName(const char* name) {
    if (name == NULL) {
        return NULL;
    }
    int n = Count(lbl_804CB680);
    EntryC* e = (EntryC*)Data(lbl_804CB680);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, name) == 0) {
            return e;
        }
    }
    return NULL;
}

Entry10* battleCamEffectByName(const char* name) {
    if (name == NULL) {
        return NULL;
    }
    int n = Count(lbl_804CB688);
    Entry10* e = (Entry10*)Data(lbl_804CB688);
    for (int i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, name) == 0) {
            return e;
        }
    }
    return NULL;
}

u32 battleWeaponIndexOf(u8* p) {
    return (u32)(p - Data(lbl_804CB674)) / 0x24;
}

u32 battleMotionIndexOf(u8* p) {
    return (u32)(p - Data(lbl_804CB67C)) / 0xC;
}

#if TARGET_PC   /* FE10Battle.cms data: big-endian numbers */
struct Params {
    u8 pad[0x10];
    FE10_BE32 flags;
    u8 pad14[4];
    FE10_BES16 v[1];
};
#else
struct Params {
    u8 pad[0x10];
    u32 flags;
    u8 pad14[4];
    s16 v[1];
};
#endif

extern u8* lbl_804CB694;
extern u8* lbl_804CB698;
extern u8* lbl_804CB69C;
extern const f32 lbl_804CD2C8;
extern const f32 lbl_804CD2CC;
extern const f32 lbl_804CD2D8;

static inline int Index98(const char* name) {
    if (name == NULL) {
        return 0;
    }
    int n;
    FE10_STRSLOT* e;
    int i;
    TBL_COUNT(n, lbl_804CB698);
    TBL_DATA(e, FE10_STRSLOT, lbl_804CB698);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, *e) == 0) {
            return i;
        }
    }
    return -1;
}

f32 battleParamValue(Params* self, const char* name) {
    int i = Index98(name);
    if (i < 0) {
        return lbl_804CD2C8;
    }
    return lbl_804CD2CC * self->v[i];
}

static inline int Index94(const char* name) {
    if (name == NULL) {
        return 0;
    }
    int n;
    FE10_STRSLOT* e;
    int i;
    TBL_COUNT(n, lbl_804CB694);
    TBL_DATA(e, FE10_STRSLOT, lbl_804CB694);
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(name, *e) == 0) {
            return i;
        }
    }
    return -1;
}

#pragma push
#pragma use_lmw_stmw on
u32 fxEntryHasNamedFlag(Params* self, const char* name) {
    int i = Index94(name);
    if (i < 0) {
        return 0;
    }
    return self->flags & (1 << i);
}
#pragma pop

struct BitRow {
    u32 w[4];
};

struct BitOwner {
    u8 pad[0x40];
    BitRow rows[1];
};

BOOL fxEntryFlagBitTest(BitOwner* self, int i, int b) {
#if TARGET_PC
    /* FE10Battle.cms data (the unit's battle record): the motion bit rows are big-endian words.
       Read natively, bits 0-31 came out byte-swapped: "dam1"/"dog1"/"dead" (bits 18, 21, ...)
       looked missing, so a defender in a full battle scene never reacted to hits, dodges or
       death; attack bits 2-4 happened to survive the swap. */
    return (fe10_ld32((const u8*)&self->rows[i].w[b / 32]) & (1u << (b % 32))) != 0;
#else
    return (self->rows[i].w[b / 32] & (1 << (b % 32))) != 0;
#endif
}

extern u8* lbl_804CB65C;
extern u8* lbl_804CB660;

#if TARGET_PC   /* FE10Battle.cms data: big-endian numbers */
struct Entry14b {
    u8 pad[4];
    FE10_BE16 v[8];
};
#else
struct Entry14b {
    u8 pad[4];
    u16 v[8];
};
#endif

u8* battleSfxDataAt(int a, int b) {
    Entry14b* p = (Entry14b*)Data(lbl_804CB65C) + a;
    if (p == NULL) {
        return NULL;
    }
    u8* q;
    TBL_DATA(q, u8, lbl_804CB660);
    return q + p->v[b] * 0x14;
}

extern u8* lbl_804CB664;
extern u8* lbl_804CB684;
extern u8* lbl_804CB68C;
extern char lbl_803651B0[];

void fn_80290DDC(char*, const char*, ...);
u32 fileTableFlagsOfName(char*);
void filePreloadByName(char*, s32);
u32 randStir();
void effectRecordPreload(void*);
void soundRequestAddByName(void*, s32);
s32 soundRequestsAllDone();
void fn_80320978(unsigned long long);

int battleDistanceKindByName(const char* s) {
    if (s != NULL) {
        if (fn_80291188(s, lbl_803651B0) == 0) {
            return 0;
        }
        if (fn_80291188(s, lbl_803651B0 + 7) == 0) {
            return 1;
        }
        if (fn_80291188(s, lbl_803651B0 + 0xE) == 0) {
            return 2;
        }
        if (fn_80291188(s, lbl_803651B0 + 0x15) == 0) {
            return 3;
        }
        if (fn_80291188(s, lbl_803651B0 + 0x1C) == 0) {
            return 4;
        }
    }
    return -1;
}

#if TARGET_PC   /* FE10Battle.cms data: big-endian numbers */
struct CharAnim {
    u8 pad[0x4];
    FE10_BES16 h[5];
};
#else
struct CharAnim {
    u8 pad[0x4];
    s16 h[5];
};
#endif

static inline int AnimId(int v) {
    int r = -1;
    if (v >= 0) {
        r = v;
    }
    return r;
}

u8* battleMapDataModelForKind(CharAnim* a, int i) {
    int id;
    if (i < 0 || i >= 5) {
        id = -1;
    } else {
        id = AnimId(a->h[i]);
    }
    if (id < 0) {
        if (i == 3) {
            id = AnimId(a->h[2]);
        }
        if (id < 0) {
            id = AnimId(a->h[0]);
        }
    }
    if (id < 0) {
        return NULL;
    }
    return Data(lbl_804CB664) + id * 0x18;
}

static inline u8* At658(int i) {
    if (i < 0) {
        return NULL;
    }
    return Data(lbl_804CB658) + i * 0x18;
}

#if TARGET_PC
struct Ent18 {
    u8 pad[4];
    FE10_P32(void) s[5];
};
#else
struct Ent18 {
    u8 pad[4];
    void* s[5];
};
#endif

struct Ctl {
    u8 pad[0xC];
    u8 idx;
};

void battleFootEffectPreload(Ctl* c) {
    Ent18* e = (Ent18*)At658(c->idx);
    if (e != NULL) {
        for (int i = 0; i < 5; i++) {
            if (e->s[i] != NULL) {
                effectRecordPreload(e->s[i]);
            }
        }
    }
}

#if TARGET_PC
#define OS_BUS_CLOCK (*(u32*)FE10_ABS(0x800000F8))
#else
#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#endif

#if TARGET_PC
struct Slot4 {
    u8 pad[4];
    FE10_P32(void) h;
    FE10_P32(void) s8;
    FE10_P32(void) sc;
    FE10_P32(void) s10;
};
#else
struct Slot4 {
    u8 pad[4];
    void* h;
    void* s8;
    void* sc;
    void* s10;
};
#endif

void fxSoundWaitLoaded(Slot4* s) {
    if (s->h != NULL) {
        soundRequestAddByName(s->h, 0x10000);
        while (soundRequestsAllDone() == 0) {
            fn_80320978((OS_BUS_CLOCK / 4 / 1000) * 5LL);
        }
    }
}

void fxActionPreloadEffects(Slot4* s) {
    if (s->s8 != NULL) {
        effectRecordPreload(s->s8);
    }
    if (s->sc != NULL) {
        effectRecordPreload(s->sc);
    }
    if (s->s10 != NULL) {
        effectRecordPreload(s->s10);
    }
}

#if TARGET_PC
struct Named4 {
    u8 pad[4];
    FE10_P32(const char) name;
};
#else
struct Named4 {
    u8 pad[4];
    const char* name;
};
#endif

static inline char* MakePath(Named4* e, char* buf) {
#if TARGET_PC
    fn_80290DDC(buf, lbl_803651B0 + 0x1F, (const char*)(e->name));
#else
    fn_80290DDC(buf, lbl_803651B0 + 0x1F, e->name);
#endif
    if (fileTableFlagsOfName(buf) == 0x40000) {
        return NULL;
    }
    return buf;
}

char* fxResourcePathFormat(Named4* e, char* buf) {
#if TARGET_PC
    fn_80290DDC(buf, lbl_803651B0 + 0x1F, (const char*)(e->name));
#else
    fn_80290DDC(buf, lbl_803651B0 + 0x1F, e->name);
#endif
    if (fileTableFlagsOfName(buf) == 0x40000) {
        return NULL;
    }
    return buf;
}

#if TARGET_PC
struct RandSet {
    u8 pad[0xB];
    u8 n;
    FE10_P32(u8) ids;
    FE10_P32(u8) weights;
};
#else
struct RandSet {
    u8 pad[0xB];
    u8 n;
    u8* ids;
    u8* weights;
};
#endif

u8* fxEntryWeightedPick(RandSet* s) {
    int n = s->n;
    int sel = 0;
    if (n > 1) {
        int r = randStir() % 100;
        for (int i = 0; i < n; i++) {
            r -= s->weights[i];
            if (r < 0) {
                sel = i;
                break;
            }
        }
    }
    n = s->ids[sel];
    if (n < 0) {
        return NULL;
    }
    return Data(lbl_804CB680) + n * 0xC;
}

#if TARGET_PC   /* FE10Battle.cms data: big-endian numbers */
struct Lookups {
    u8 pad[4];
    FE10_BES16 h[1];
};
#else
struct Lookups {
    u8 pad[4];
    s16 h[1];
};
#endif

u8* battleCamGroupForEffect(Lookups* l, int i) {
    if (i < 0) {
        return NULL;
    }
    int id = l->h[i];
    if (id < 0) {
        return NULL;
    }
    return Data(lbl_804CB684) + id * 0x14;
}

#if TARGET_PC
struct Lookups2 {
    u8 pad[8];
    FE10_P32(s8) t[1];
};
#else
struct Lookups2 {
    u8 pad[8];
    s8* t[1];
};
#endif

u8* battleCamGroupFromList(Lookups2* l, int i, int j) {
    int id = l->t[i][j];
    if (id < 0) {
        return NULL;
    }
    return Data(lbl_804CB684) + id * 0x14;
}

#if TARGET_PC   /* FE10Battle.cms data: big-endian numbers */
struct Lookups3 {
    u8 pad[0x140];
    FE10_BES16 h[1];
};
#else
struct Lookups3 {
    u8 pad[0x140];
    s16 h[1];
};
#endif

u8* battleCamListAt(Lookups3* l, int i) {
    int id = l->h[i];
    if (id < 0) {
        return NULL;
    }
    return Data(lbl_804CB68C) + id * 0x48;
}

extern void fileEntryReleaseInternal(const char*);

void fxDataUnload() {
    fileEntryReleaseInternal(lbl_803651B0 + 0x45);
}


} // extern "C"
