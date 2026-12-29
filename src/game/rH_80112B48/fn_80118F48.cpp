#include "game/names.h"
#include "game/rules.h"
/* Support/relationship data and text helpers, 80118F48..8011A298. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern char lbl_80368768[];
extern char lbl_803687C8[];
extern char lbl_80368F70[];
extern char lbl_80412AD8[];
extern char* messageTextResolve(void*);
extern void* faceIdDummy(void*);
extern char* strcpy(char*, const char*);
extern char* strchr(const char*, int);
extern char* fn_80291110(char*, const char*);
extern int fn_80291188(const char*, const char*);
extern void* residentDataFindByName(void*);
extern int bufReadBE32Unchecked(void*);
#if TARGET_PC
/* host: returns the 32-bit value (a window offset) in w0; ptr32 widens it */
extern FE10_P32(char) bufReadBE32(void*);
#else
extern char* bufReadBE32(void*);
#endif
extern int bufReadU8(void*);
extern void* gameDataSettingsPtr(void*);
extern int gameDataChapterNamePrefixCheckB(void*);
extern u8 lbl_803CAB38[];
extern u32 lbl_804CB700;
int affinityIndexFromName(char*);

/* Reader for saves: +4 is the cursor. */
#if TARGET_PC
/* host: the MemStream layout (rD fn_80089AA8.cpp): cursor at +8, 8-byte */
struct Reader {
    u8 pad0[8];
    u8* cur;
};
#else
struct Reader {
    u8 pad0[4];
    u8* cur;
};
#endif

extern int streamReadU8(Reader*);
extern int streamReadU16Be(Reader*);
extern int streamReadU32Be(Reader*);
extern void streamWriteU8(void*, int);
extern void streamWriteU16(void*, int);
extern void streamWriteU32Be(void*, int);
extern void* nameRegistryPidName(void*, int);
extern void* nameRegistrySidName(void*, int);
extern void armyRelationTableBuild(void*, int);
extern void* convoyListForCurrentArmy(void);
extern int itemListFindItemByName(void*, void*);
extern void* itemRecordByName(void*);
extern void* skillRecordAt(int);
extern void* skillRecordByName(void*);
extern void* personRecordById(int);
extern void unitAddSupportPointsCapped(void*, int, int);
extern int unitSupportIndexOfUnit(void*, void*);
extern int unitIndexOfItem(void*, void*);
extern int unitMeetsRequirement(void*, void*);
extern u8* saveSystemBlockAddress(void);
extern u8* saveGameBlockAddress(void);
#if TARGET_PC
extern FE10_PROTO char* articleTextForKind(int, ptr32<const void>);
#else
extern char* articleTextForKind(int, void*);
#endif
extern void* lbl_804CBFC8;

struct PairE {
    u8 a, b;
};

/* Character data, +0xDC is the support table (guessed). */
#if TARGET_PC
/* host: the job struct keeps the Wii layout; pointer slots are 32-bit window offsets */
struct Pair {
    FE10_P32(u8) unk0;
    u8 pad4[4];
    FE10_P32(void) unk8;
    FE10_P32(void) unkC;
    FE10_P32(void) unk10;
    FE10_P32(void) unk14;
    FE10_P32(void) unk18;
};
#else
struct Pair {
    u8* unk0;
    u8 pad4[4];
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
};
#endif

struct Sub {
    u8 pad0[0xE8];
    u8 c[4];
    u8 padEC[5];
    PairE e[2];
};

char* jobNameRubyText(Pair* p) {
    if (p->unk8 == 0) {
        return lbl_80368768;
    } else {
        return messageTextResolve(p->unk8);
    }
}

char* jobDescriptionText(Pair* p) {
    if (p->unkC == 0) {
        return lbl_80368768 + 6;
    } else {
        return messageTextResolve(p->unkC);
    }
}

void* personFaceImageName(Pair* p) {
#if TARGET_PC
    return ((void*)fe10_p32(fe10_ld32((u8*)faceIdDummy(p->unk10) + 4)));   /* face data: big-endian */
#else
    return *(void**)((u8*)faceIdDummy(p->unk10) + 4);
#endif
}

char* personDeathMessageKey(Pair* p) {
    strcpy(lbl_80412AD8, lbl_80368768 + 0x2d);
    fn_80291110(lbl_80412AD8, (char*)p->unk0 + 4);
    return lbl_80412AD8;
}

char* personEscapeMessageKey(Pair* p) {
    strcpy(lbl_80412AD8, lbl_80368768 + 0x33);
    fn_80291110(lbl_80412AD8, (char*)p->unk0 + 4);
    return lbl_80412AD8;
}

char* talkKeyBuildSingleAlt(Pair* p) {
    strcpy(lbl_80412AD8, lbl_80368768 + 0x39);
    fn_80291110(lbl_80412AD8, (char*)p->unk0 + 4);
    return lbl_80412AD8;
}

char* supportConvoKeyBuild(Pair* a, Pair* b, int kind) {
    u8* s1;
    u8* s2;
    strcpy(lbl_80412AD8, lbl_80368768 + 0x4b);
    s1 = a->unk0 + 4;
    s2 = b->unk0 + 4;
    if ((u32)((s1[0] << 24) + ((s8)s1[1] << 16) + ((s8)s1[2] << 8) + (s8)s1[3]) <
        (u32)((s2[0] << 24) + ((s8)s2[1] << 16) + ((s8)s2[2] << 8) + (s8)s2[3])) {
        fn_80291110(lbl_80412AD8, (char*)s1);
        fn_80291110(lbl_80412AD8, lbl_80368768 + 0x52);
        fn_80291110(lbl_80412AD8, (char*)s2);
    } else {
        fn_80291110(lbl_80412AD8, (char*)s2);
        fn_80291110(lbl_80412AD8, lbl_80368768 + 0x52);
        fn_80291110(lbl_80412AD8, (char*)s1);
    }
    switch (kind) {
    case 1:
        fn_80291110(lbl_80412AD8, lbl_80368768 + 0x54);
        break;
    case 2:
        fn_80291110(lbl_80412AD8, lbl_80368768 + 0x57);
        break;
    case 3:
        fn_80291110(lbl_80412AD8, lbl_80368768 + 0x5a);
        break;
    }
    return lbl_80412AD8;
}

void personRecordSetBytesE8(Sub* p, u8* c) {
    p->c[0] = c[0];
    p->c[1] = c[1];
    p->c[2] = c[2];
    p->c[3] = c[3];
}

char* recordIdSuffix(char** p) {
#if TARGET_PC
    return strchr((char*)fe10_p32(*(const u32*)p), '_') + 1;   /* record converted on load: 32-bit slot */
#else
    return strchr(*p, '_') + 1;
#endif
}

int jobRecordPairKindMatch(Sub* p) {
    int r = 0;
    int i;
    for (i = 0; !r && i < 2; i++) {
        switch (p->e[i].a) {
        case 2:
        case 3:
        case 4:
            r = 1;
        }
    }
    return r;
}

void jobRecordResolvePointers(Pair* p) {
    if (p->unk10) {
        p->unk10 = residentDataFindByName(p->unk10);
    }
    if (p->unk14) {
        p->unk14 = residentDataFindByName(p->unk14);
    }
    if (p->unk18) {
        p->unk18 = residentDataFindByName(p->unk18);
    }
}

void jobRecordSetPair(Sub* p, int i, u8 a, u8 b) {
    p->e[i].a = a;
    p->e[i].b = b;
}

struct Aff {
    u8 a, b, c, d;
};

extern Aff lbl_80412B18[8][8];

void gameDatabaseAffinitiesLoad(void) {
    void* r;
    int n;
    Aff* e;
    int i;
    r = residentDataFindByName(lbl_803687C8);
    n = bufReadBE32Unchecked(&r);
    e = &lbl_80412B18[0][0];
    for (i = 0; i < n; i++) {
        e->a = affinityIndexFromName(bufReadBE32(&r));
        e->b = affinityIndexFromName(bufReadBE32(&r));
        e->c = bufReadU8(&r);
        e->d = bufReadU8(&r);
        e++;
#if TARGET_PC
        r = (void*)((FE10_PTRINT(r) + 3) & ~3);
#else
        r = (void*)(((u32)r + 3) & ~3);
#endif
    }
}

struct Aff2 {
    u8 pad0[4];
    u8 v4, v5, v6, v7, v8, v9;
};

void unitAffinityBonusFill(Aff2* d, u32 x, u32 y) {
    Aff* e;
    int i;
    int j;
    d->v9 = 0;
    d->v8 = 0;
    d->v7 = 0;
    d->v6 = 0;
    d->v5 = 0;
    d->v4 = 0;
    if (lbl_804CB700 & 0x40000) {
        return;
    }
    if (FE10_IS_HARD(((u8*)gameDataSettingsPtr(lbl_803CAB38))[0x11], FE10_HELP_AFFINITY)) {
        return;
    }
    e = &lbl_80412B18[0][0];
    for (i = 0; i < 8; i++, e += 8) {
        if (e->a == x) {
            for (j = 0; j < 8; j++, e++) {
                if (e->b == y) {
                    d->v6 = e->c;
                    d->v7 = e->d;
                    return;
                }
            }
            return;
        }
    }
}

int affinityIndexFromName(char* s) {
    if (s == 0) {
        return -1;
    }
    if (fn_80291188(s, lbl_803687C8 + 0xc) == 0) {
        return -1;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x14) == 0) {
        return 1;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x19) == 0) {
        return 2;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x21) == 0) {
        return 3;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x26) == 0) {
        return 4;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x2c) == 0) {
        return 5;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x31) == 0) {
        return 6;
    }
    if (fn_80291188(s, lbl_803687C8 + 0x37) == 0) {
        return 7;
    }
    return fn_80291188(s, lbl_803687C8 + 0x3e) ? 0 : 8;
}

char* affinityName(u32 k) {
    char* s;
    switch (k) {
    case 1:
        s = lbl_803687C8 + 0x45;
        break;
    case 2:
        s = lbl_803687C8 + 0x4c;
        break;
    case 3:
        s = lbl_803687C8 + 0x53;
        break;
    case 4:
        s = lbl_803687C8 + 0x5a;
        break;
    case 5:
        s = lbl_803687C8 + 0x62;
        break;
    case 6:
        s = lbl_803687C8 + 0x68;
        break;
    case 7:
        s = lbl_803687C8 + 0x70;
        break;
    case 8:
        s = lbl_803687C8 + 0x77;
        break;
    case 0:
    default:
        s = lbl_803687C8 + 0x80;
        break;
    }
    return messageTextResolve(s);
}

int affinityIconIndex(u32 k) {
    switch (k) {
    case 0:
        return 0;
    case 1:
        return 6;
    case 2:
        return 8;
    case 3:
        return 7;
    case 4:
        return 3;
    case 5:
        return 5;
    case 6:
        return 4;
    case 7:
        return 1;
    case 8:
        return 2;
    }
    return 0;
}

void supportBonusHalve(Aff2* d) {
    d->v4 = (s8)(u8)(d->v4 + 1) >> 1;
    d->v5 = (s8)(u8)(d->v5 + 1) >> 1;
    d->v6 = (s8)(u8)(d->v6 + 1) >> 1;
    d->v7 = (s8)(u8)(d->v7 + 1) >> 1;
    d->v8 = (s8)(u8)(d->v8 + 1) >> 1;
    d->v9 = (s8)(u8)(d->v9 + 1) >> 1;
}

/* Support list: 12-byte entries with a pair of characters and a level. */
#if TARGET_PC
struct SupEnt {
    FE10_P32(void) a;
    FE10_P32(void) b;
    u8 c;
};
#else
struct SupEnt {
    void* a;
    void* b;
    u8 c;
};
#endif

extern SupEnt lbl_80412C18[];
extern int lbl_804CB80C;
extern void* lbl_804CB808;

static inline u8 SupGet(void* a, void* b) {
    SupEnt* e = lbl_80412C18;
    u8 r = 0;
    int i;
    for (i = 0; i < lbl_804CB80C; i++, e++) {
        if ((a == e->a && b == e->b) || (a == e->b && b == e->a)) {
            r = e->c;
            break;
        }
    }
    return r;
}

#if TARGET_PC
/* host: RelianceData is used in place in the file: big-endian fields */
struct SupItem {
    FE10_BP32(void) pid;
    u8 flag;
    u8 val;
};

struct SupData {
    FE10_BP32(void) pid;
    FE10_BE32 count;
    SupItem e[1];
};
#else
struct SupItem {
    void* pid;
    u8 flag;
    u8 val;
};

struct SupData {
    void* pid;
    int count;
    SupItem e[1];
};
#endif

extern u8* personRecordByName(void*);

void supportResolvePartners(SupData* p, int n) {
    int j;
    SupData* q;
    int i;
    lbl_804CB808 = residentDataFindByName(lbl_803687C8 + 0x86);
    for (i = 0; i < n; i++) {
        q = p;
        for (j = 0; j < p->count; j++) {
            if (q->e[0].pid) {
                q->e[0].pid = personRecordByName(q->e[0].pid);
            }
            q = (SupData*)((u8*)q + 8);
        }
#if TARGET_PC
        /* person struct +0xdc is a 32-bit pointer slot */
        *(FE10_P32(SupData)*)(personRecordByName(p->pid) + 0xdc) = p;
#else
        *(SupData**)(personRecordByName(p->pid) + 0xdc) = p;
#endif
        p = (SupData*)&p->e[p->count];
    }
}

struct SupCfg {
    u8 pad0[4];
    u8 v4;
    u8 v5;
    s8 v6;
    s8 v7;
    s8 v8;
    s8 v9;
    s8 vA;
};

#if TARGET_PC
struct UnitH {
    u8 pad0[0xEC];
    FE10_P32(u8) ec;
};
#else
struct UnitH {
    u8 pad0[0xEC];
    u8* ec;
};
#endif

void supportPointsAwardPair(UnitH* a, UnitH* b, int k) {
#if TARGET_PC
    if (((void*)fe10_p32(*(uint32_t*)(a->ec + 0xdc))) && ((void*)fe10_p32(*(uint32_t*)(b->ec + 0xdc))))
#else
    if (*(void**)(a->ec + 0xdc) && *(void**)(b->ec + 0xdc))
#endif
    {
        SupCfg* c;
        s8 idx = unitSupportIndexOfUnit(a, b);
        if (idx >= 0) {
            int v;
            c = (SupCfg*)lbl_804CB808;
            switch (k) {
            case 0:
                if (gameDataChapterNamePrefixCheckB(lbl_803CAB38)) {
                    v = c->v5;
                } else {
                    v = c->v4;
                }
                break;
            case 1:
                v = c->v6;
                break;
            case 2:
                v = c->v7;
                break;
            case 3:
                v = c->v8;
                break;
            case 4:
                v = c->v9;
                break;
            case 5:
                v = c->vA;
                break;
            default:
                v = 0;
                break;
            }
            unitAddSupportPointsCapped(a, idx, (s8)v);
        }
    }
}

void supportPointsAwardPairAlt(UnitH* a, UnitH* b, int k) {
#if TARGET_PC
    if (((void*)fe10_p32(*(uint32_t*)(a->ec + 0xdc))) && ((void*)fe10_p32(*(uint32_t*)(b->ec + 0xdc))))
#else
    if (*(void**)(a->ec + 0xdc) && *(void**)(b->ec + 0xdc))
#endif
    {
        SupCfg* c;
        s8 idx = unitSupportIndexOfUnit(a, b);
        if (idx >= 0) {
            s8 idx2 = unitSupportIndexOfUnit(b, a);
            int v;
            s8 w;
            c = (SupCfg*)lbl_804CB808;
            switch (k) {
            case 0:
                if (gameDataChapterNamePrefixCheckB(lbl_803CAB38)) {
                    v = c->v5;
                } else {
                    v = c->v4;
                }
                break;
            case 1:
                v = c->v6;
                break;
            case 2:
                v = c->v7;
                break;
            case 3:
                v = c->v8;
                break;
            case 4:
                v = c->v9;
                break;
            case 5:
                v = c->vA;
                break;
            default:
                v = 0;
                break;
            }
            w = v;
            unitAddSupportPointsCapped(a, idx, w);
            unitAddSupportPointsCapped(b, idx2, w);
        }
    }
}

void supportEntriesWrite(void* w) {
    SupEnt* e;
    int i;
    streamWriteU32Be(w, lbl_804CB80C);
    e = lbl_80412C18;
    for (i = 0; i < lbl_804CB80C; i++) {
        streamWriteU16(w, *(u16*)((u8*)e->a + 0x1c));
        streamWriteU16(w, *(u16*)((u8*)e->b + 0x1c));
        streamWriteU8(w, e->c);
        e++;
    }
}

static inline void* SupMap(void* map, int id) {
    return personRecordByName(nameRegistryPidName(map, (u16)id));
}

void supportEntriesRead(Reader* r) {
    SupEnt* e;
    void* map = lbl_804CBFC8;
    int i;
    lbl_804CB80C = streamReadU32Be(r);
    e = lbl_80412C18;
    for (i = 0; i < lbl_804CB80C; i++) {
        if (map) {
            e->a = SupMap(map, streamReadU16Be(r));
            e->b = SupMap(map, streamReadU16Be(r));
        } else {
            e->a = personRecordById((u16)streamReadU16Be(r));
            e->b = personRecordById((u16)streamReadU16Be(r));
        }
        e->c = streamReadU8(r);
        e++;
    }
}

/* Condition list: flag + value pairs (+0x1F/+0x20/+0x21 counts). */
#if TARGET_PC
/* host: SkillData records and their condition lists are FE10Data file data used in place:
   big-endian pointer fields */
struct CondE {
    u8 flag;
    u8 pad[3];
    FE10_BP32(void) val;
};
#else
struct CondE {
    u8 flag;
    u8 pad[3];
    void* val;
};
#endif

#if TARGET_PC
struct CondS {
    u8 pad0[0x18];
    FE10_BP32(void) unk18;
    u8 pad1C[3];
    u8 unk1F;
    u8 n20;
    u8 n21;
    u8 pad22[2];
    FE10_BP32(CondE) e24;
    FE10_BP32(CondE) e28;
};
#else
struct CondS {
    u8 pad0[0x18];
    void* unk18;
    u8 pad1C[3];
    u8 unk1F;
    u8 n20;
    u8 n21;
    u8 pad22[2];
    CondE* e24;
    CondE* e28;
};
#endif

int skillRequirementsMet(CondS* s, void* x) {
    int i;
    if (s->unk1F == 0) {
        return 0;
    }
    if (s->n20 == 0) {
        return 0;
    }
    for (i = 0; i < s->n20; i++) {
        if (s->e24[i].flag) {
            if (unitMeetsRequirement(x, s->e24[i].val)) {
                return 0;
            }
        } else {
            if (!unitMeetsRequirement(x, s->e24[i].val)) {
                return 0;
            }
        }
    }
    if (s->n21 == 0) {
        return 1;
    }
    for (i = 0; i < s->n21; i++) {
        if (s->e28[i].flag) {
            if (!unitMeetsRequirement(x, s->e28[i].val)) {
                return 1;
            }
        } else {
            if (unitMeetsRequirement(x, s->e28[i].val)) {
                return 1;
            }
        }
    }
    return 0;
}

#if TARGET_PC
struct Unit {
    u8 pad0[0xEC];
    FE10_P32(void) ec;
    u8 padF0[4];
    FE10_P32(u8) f4;
    u8 padF8[0x3F0 - 0xF8];
};
#else
struct Unit {
    u8 pad0[0xEC];
    void* ec;
    u8 padF0[4];
    u8* f4;
    u8 padF8[0x3F0 - 0xF8];
};
#endif

extern Unit* lbl_804CB810;

static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}

int skillIsObtainable(CondS* s, void* x) {
    int r;
    if (!skillRequirementsMet(s, x)) {
        return 0;
    }
    r = 1;
    if (s->unk18) {
#if TARGET_PC   /* armyRelationTableBuild fills 0xB bytes */
        u8 tbl[0xB];
#else
        u8 tbl[4];
#endif
        int i;
        r = 0;
        armyRelationTableBuild(tbl, 4);
        for (i = 1; i <= 0xfe; i++) {
            Unit* u = UnitGet(i);
            if (u->ec && tbl[u->f4[8]]) {
                if ((s8)unitIndexOfItem(u, itemRecordByName(s->unk18)) >= 0) {
                    r = 1;
                    break;
                }
            }
        }
        if (!r && convoyListForCurrentArmy()) {
            if (itemListFindItemByName(convoyListForCurrentArmy(), s->unk18) >= 0) {
                r = 1;
            }
        }
    }
    return r;
}

char* stringPastFirstUnderscore(char* const* p) {
#if TARGET_PC
    return strchr((char*)fe10_p32(fe10_ld32(p)), '_') + 1;   /* skill records stay big-endian (FE10Data) */
#else
    return strchr(*p, '_') + 1;
#endif
}

static inline char* MsgOr(void* m, char* def) {
    char* s;
    if (m == 0) {
        return def;
    }
    s = messageTextResolve(m);
    if (s) {
        return s;
    }
    return def;
}

static inline char* NameOf(struct Item* p);

#if TARGET_PC
struct Item {
    FE10_P32(void) unk0;
    FE10_P32(void) unk4;
    FE10_P32(void) unk8;
    FE10_P32(void) unkC;
    u8 pad10[8];
    FE10_P32(void) unk18;
    u8 pad1C;
    u8 unk1D;
};
#else
struct Item {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    u8 pad10[8];
    void* unk18;
    u8 pad1C;
    u8 unk1D;
};
#endif

static inline char* NameOf(Item* p) {
    char* def = lbl_80368F70;
    if (p->unk4 == 0) {
        return def;
    }
    {
        char* s = messageTextResolve(p->unk4);
        if (s) {
            return s;
        }
        return def;
    }
}

#if TARGET_PC
/* skillGetName/0A8/100 get item records (native slots) and skill records (big-endian file
   data, skillRecordByName) */
/* skill record = the big-endian +0 points to a "SID_..." string (always in MEM1). Never guess from
   the slot itself: 0x80722685 read natively is 0x85267280, also a valid Wii address */
static inline int BeRecord(const Item* p) {
    u32 b = __builtin_bswap32(*(const u32*)(const void*)p);
    if (b - 0x80000000u >= 0x01800000u - 4) return 0;
    const char* s = (const char*)fe10_p32(b);
    return s[0] == 'S' && s[1] == 'I' && s[2] == 'D' && s[3] == '_';
}
static inline const char* AnyMsg(const Item* p, const void* slot) {
    u32 v = *(const u32*)slot;
    return (const char*)fe10_p32(BeRecord(p) ? __builtin_bswap32(v) : v);
}
#define FE10_MSG(f) (char*)AnyMsg(p, &p->f)
#else
#define FE10_MSG(f) p->f
#endif
char* skillGetName(const Item* p) {
    char* def = lbl_80368F70;
    if (p->unk4 == 0) {
        return def;
    }
    {
        char* s = messageTextResolve(FE10_MSG(unk4));
        if (s) {
            return s;
        }
        return def;
    }
}

char* skillGetDescription(const Item* p) {
    char* def = lbl_80368F70 + 0x1d;
    if (p->unk8 == 0) {
        return def;
    }
    {
        char* s = messageTextResolve(FE10_MSG(unk8));
        if (s) {
            return s;
        }
        return def;
    }
}

char* skillGetHelpText(const Item* p) {
    char* def = lbl_80368F70 + 0x1d;
    if (p->unkC == 0) {
        return def;
    }
    {
        char* s = messageTextResolve(FE10_MSG(unkC));
        if (s) {
            return s;
        }
        return def;
    }
}

void* skillGetItem(Item* p) {
    if (p->unk18 == 0) {
        return 0;
    }
#if TARGET_PC   /* skill record (big-endian file data): +0x18 is the IID of the skill's item */
    return itemRecordByName((void*)AnyMsg(p, &p->unk18));
#else
    return itemRecordByName(p->unk18);
#endif
}

static inline int ItemIdx(Item* q) {
    int idx = (s8)q->unk1D;
    char* s;
    if (idx != -1) {
        return idx;
    }
    s = NameOf(q);
    if (s == 0) {
        return 0;
    }
    switch (*s) {
    case 'A':
    case 'E':
    case 'I':
    case 'O':
    case 'U':
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
        return 2;
    }
    return 1;
}

static inline char* ItemArticle(Item* q, void* x) {
    switch (saveSystemBlockAddress()[0x1bc8]) {
    case 1:
        return articleTextForKind(ItemIdx(q), x);
    }
    return lbl_80368F70 + 0x42;
}

#if TARGET_PC
/* host: p is the ItemRef/skill reference of skillTableStoreIfRoom (rB getSkillNotice): +0 is a 32-bit slot (lwz) */
#endif
char* skillGetNameArticle(Item** p, void* x) {
#if TARGET_PC
    Item* it = (Item*)fe10_p32(*(const u32*)(const void*)p);
    if (it == 0) {
        return lbl_80368F70 + 0x42;
    }
    if ((int)saveSystemBlockAddress()[0x1bc8] != 1) {
        return lbl_80368F70 + 0x42;
    }
    return ItemArticle(it, x);
#else
    if (*p == 0) {
        return lbl_80368F70 + 0x42;
    }
    if ((int)saveSystemBlockAddress()[0x1bc8] != 1) {
        return lbl_80368F70 + 0x42;
    }
    return ItemArticle(*p, x);
#endif
}

#if TARGET_PC
struct ItemRef {
    FE10_P32(void) item;
    u8 v4;
    u8 v5;
};
#else
struct ItemRef {
    void* item;
    u8 v4;
    u8 v5;
};
#endif

void skillSlotReadStream(ItemRef* d, Reader* r) {
    u8* g = saveGameBlockAddress();
    u32 id = (u16)streamReadU16Be(r);
    if (id == 0xffff) {
        r->cur += 2;
        d->item = 0;
    } else {
        int v;
        if (lbl_804CBFC8) {
            d->item = skillRecordByName(nameRegistrySidName(lbl_804CBFC8, id));
        } else {
            d->item = skillRecordAt(id);
        }
        d->v4 = streamReadU8(r);
        d->v5 = v = streamReadU8(r);
        if (*(u32*)(g + 0xc) < 0xd && d->v4 == 1) {
            d->v5 = (u8)v & ~2;
        }
    }
}

}
