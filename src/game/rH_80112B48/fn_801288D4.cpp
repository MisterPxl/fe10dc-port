#include "game/names.h"
/* Promotion, load and save of unit strings, 801288D4..8012978C. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern int skillTableHasName(void*, void*);
extern void unitRefreshTransformItemFlag(Unit*);
extern void skillTableRemoveKey(void*, void*);
extern void skillTableMerge(void*, void*);
extern void skillTableCompact(void*);
extern void* unitRankedClassWeaponId(Unit*);
extern void itemSlotClearReturnSelf(Inv*);
extern void itemSlotDtor(Inv*, int);
extern void itemSlotInit(Inv*, void*);
extern void unitSetItemSlot(Unit*, int, Inv*);
extern void unitClearAiScripts(Unit*);
extern u8* residentSymbolFind(void*);
extern u8* residentDataFindByName(void*);
extern void unitSetTeamByte(Unit*, int);
extern void streamWriteU8(void*, u8);
extern void streamWriteU16(void*, u16);
extern void streamWriteU32Be(void*, u32);
extern u8 streamReadU8(void*);
extern u16 streamReadU16Be(void*);
extern u32 streamReadU32Be(void*);
extern void* nameRegistryAtkSeqName(void*, u8);
extern void* nameRegistryMoveSeqName(void*, u8);
extern void* nameRegistryHealSeqName(void*, u8);
extern void* nameRegistryMoveTypeName(void*, u8);
extern void* lbl_804CBFC8;
extern char lbl_803691D0[];
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;

#if TARGET_PC
struct SkSlot {
    FE10_P32(void) item;
    u8 b4;
};
#else
struct SkSlot {
    void* item;
    u8 b4;
};
#endif

void unitSwapToAlternateClass(Unit* u) {
    SkSlot* p = (SkSlot*)u->skills;
    int i;
#if TARGET_PC
    if (!u->job || !(Job*)u->job->promoted) return;   /* no other form: the unit would lose its class and its skills */
#endif
    for (i = 0; i < 18; i++) {
        if (p && p->item && p->b4 == 1) {
            skillTableRemoveKey(u->skills, p->item);
        }
        p++;
    }
    {
        Job* j = (Job*)u->job->promoted;
        u->job = j;
        skillTableMerge(u->skills, (u8*)j + 0x24);
    }
    skillTableCompact(u->skills);
    if (unitRankedClassWeaponId(u)) {
        Inv t;
        itemSlotClearReturnSelf(&t);
        itemSlotInit(&t, unitRankedClassWeaponId(u));
        if (&u->inv[0] && u->inv[0].item && u->inv[0].bit10) {
            t.bit10 = 1;
        }
        unitSetItemSlot(u, 0, &t);
        u->inv[0].equipped = 1;
        itemSlotDtor(&t, -1);
    }
    if (u->hp > u->job->max[0]) {
        u->hp = u->job->max[0];
    }
    u->flags &= ~(u64)0x2000;
    if (skillTableHasName(u->skills, lbl_804CA4EC)) {
        u->u100 = 30;
    } else if (u->flags10C & 0x8000000) {
        u->u100 = 0;
    }
    unitRefreshTransformItemFlag(u);
    if (!skillTableHasName(u->skills, lbl_804CA4EC)) {
        u->flags &= ~(u64)0x8000000;
    }
}

#if TARGET_PC   /* deployment record (spawnRecordRead): Wii layout, 32-bit slots */
struct UDef {
    u16 h0;
    u16 h2;
    u8 pad4[0x44 - 4];
    FE10_P32(void) p44, p48, p4c, p50, p54;
    u8 pad58[0x62 - 0x58];
    u8 b62;
    u8 b63;
};
#else
struct UDef {
    u16 h0;
    u16 h2;
    u8 pad4[0x44 - 4];
    void* p44, *p48, *p4c, *p50, *p54;
    u8 pad58[0x62 - 0x58];
    u8 b62;
    u8 b63;
};
#endif

#pragma push
#pragma use_lmw_stmw on
void unitSetAiFromSpawnRecord(Unit* u, UDef* d) {
    if (d->p44) {
        void* c, *b, *a;
        u8* p;
        unitClearAiScripts(u);
        c = d->p4c;
        b = d->p54;
        a = d->p48;
        p = residentSymbolFind(d->p44);
        if (p) {
#if TARGET_PC
            u->ptr[0] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[0] = *(void**)(p + 0x18);
#endif
            u->cnt[0] = 0;
        }
        p = residentSymbolFind(a);
        if (p) {
#if TARGET_PC
            u->ptr[1] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[1] = *(void**)(p + 0x18);
#endif
            u->cnt[1] = 0;
        }
        p = residentSymbolFind(b);
        if (p) {
#if TARGET_PC
            u->ptr[2] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[2] = *(void**)(p + 0x18);
#endif
            u->cnt[2] = 0;
        }
        p = residentSymbolFind(c);
        if (p) {
#if TARGET_PC
            u->ptr[3] = ((void*)fe10_p32(fe10_ld32(p)));
#else
            u->ptr[3] = *(void**)p;
#endif
            u->cnt[3] = 0;
        }
        p = residentSymbolFind(d->p50);
        if (p) {
#if TARGET_PC
            u->p3A4 = ((void*)fe10_p32(fe10_ld32(p)));
#else
            u->p3A4 = *(void**)p;
#endif
        }
        u->b3A8 = d->b62;
        if (d->h2 & 2) {
            u->w3B4 |= 0x2000000;
        }
        switch (u->team[8]) {
        case 0:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
            u->w3B4 &= ~0x2000000;
            break;
        }
        if (d->h2 & 0x10) {
            u->w3B4 |= 0x10000000;
        }
        if (d->h2 & 0x20) {
            u->w3B4 |= 0x20000000;
        }
        if (d->h2 & 0x40) {
            u->w3B4 |= 0x20000;
        }
        if (d->h2 & 0x100) {
            u->w3B4 |= 0x40000;
        }
        if (d->h2 & 0x200) {
            u->w3B4 |= 0x800000;
        }
        if (d->h2 & 0x80) {
            u->flags10C |= 0x4000000;
        }
        unitSetTeamByte(u, d->b63);
    }
}
#pragma pop

#if TARGET_PC   /* AI sequence records (Cp/cp_data, dictionary): big-endian file data */
#define FE10_BSW(...) __builtin_bswap32(__VA_ARGS__)
#else
#define FE10_BSW(...) __VA_ARGS__
#endif
void unitSaveAiState(Unit* u, void* s) {
    u8* p;
    p = residentDataFindByName(u->ptr[0]);
    streamWriteU8(s, FE10_BSW(*(u32*)(p + 0x2c)));
    p = residentDataFindByName(u->ptr[1]);
    streamWriteU8(s, FE10_BSW(*(u32*)(p + 0x2c)));
    p = residentDataFindByName(u->ptr[2]);
    streamWriteU8(s, FE10_BSW(*(u32*)(p + 0x2c)));
    streamWriteU8(s, residentDataFindByName(u->ptr[3])[4]);
    streamWriteU8(s, residentDataFindByName(u->p3A4)[4]);
    streamWriteU8(s, u->cnt[0]);
    streamWriteU8(s, u->cnt[1]);
    streamWriteU8(s, u->cnt[2]);
    streamWriteU8(s, u->cnt[3]);
    streamWriteU32Be(s, u->w3B4);
    streamWriteU16(s, u->h3B8);
    streamWriteU8(s, u->b3BA);
    streamWriteU8(s, u->b3BC);
    streamWriteU8(s, u->b3A8);
    streamWriteU16(s, *(u16*)&u->pad3BD[1]);
    streamWriteU16(s, 0);
}

void unitLoadAiState(Unit* u, void* s) {
    void* g;
    u8* p;
    unitClearAiScripts(u);
    g = lbl_804CBFC8;
    if (g) {
        p = residentSymbolFind(nameRegistryAtkSeqName(g, streamReadU8(s)));
        if (p) {
#if TARGET_PC
            u->ptr[0] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[0] = *(void**)(p + 0x18);
#endif
            u->cnt[0] = 0;
        }
        p = residentSymbolFind(nameRegistryMoveSeqName(g, streamReadU8(s)));
        if (p) {
#if TARGET_PC
            u->ptr[1] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[1] = *(void**)(p + 0x18);
#endif
            u->cnt[1] = 0;
        }
        p = residentSymbolFind(nameRegistryMoveSeqName(g, streamReadU8(s)));
        if (p) {
#if TARGET_PC
            u->ptr[2] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[2] = *(void**)(p + 0x18);
#endif
            u->cnt[2] = 0;
        }
        p = residentSymbolFind(nameRegistryHealSeqName(g, streamReadU8(s)));
        if (p) {
#if TARGET_PC
            u->ptr[3] = ((void*)fe10_p32(fe10_ld32(p)));
#else
            u->ptr[3] = *(void**)p;
#endif
            u->cnt[3] = 0;
        }
        p = residentSymbolFind(nameRegistryMoveTypeName(g, streamReadU8(s)));
        if (p) {
#if TARGET_PC
            u->p3A4 = ((void*)fe10_p32(fe10_ld32(p)));
#else
            u->p3A4 = *(void**)p;
#endif
        }
    } else {
        void** t = (void**)residentDataFindByName(lbl_803691D0);
#if TARGET_PC   /* CP_*SEQ_LIST file tables: big-endian 32-bit name pointers */
        p = residentSymbolFind(fe10_p32(fe10_ld32((u8*)t + 4 * streamReadU8(s))));
#else
        p = residentSymbolFind(t[streamReadU8(s)]);
#endif
        if (p) {
#if TARGET_PC
            u->ptr[0] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[0] = *(void**)(p + 0x18);
#endif
            u->cnt[0] = 0;
        }
        t = (void**)residentDataFindByName(lbl_803691D0 + 0xf);
#if TARGET_PC   /* CP_*SEQ_LIST file tables: big-endian 32-bit name pointers */
        p = residentSymbolFind(fe10_p32(fe10_ld32((u8*)t + 4 * streamReadU8(s))));
#else
        p = residentSymbolFind(t[streamReadU8(s)]);
#endif
        if (p) {
#if TARGET_PC
            u->ptr[1] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[1] = *(void**)(p + 0x18);
#endif
            u->cnt[1] = 0;
        }
        t = (void**)residentDataFindByName(lbl_803691D0 + 0xf);
#if TARGET_PC   /* CP_*SEQ_LIST file tables: big-endian 32-bit name pointers */
        p = residentSymbolFind(fe10_p32(fe10_ld32((u8*)t + 4 * streamReadU8(s))));
#else
        p = residentSymbolFind(t[streamReadU8(s)]);
#endif
        if (p) {
#if TARGET_PC
            u->ptr[2] = ((void*)fe10_p32(fe10_ld32(p + 0x18)));
#else
            u->ptr[2] = *(void**)(p + 0x18);
#endif
            u->cnt[2] = 0;
        }
        t = (void**)residentDataFindByName(lbl_803691D0 + 0x1e);
#if TARGET_PC   /* CP_*SEQ_LIST file tables: big-endian 32-bit name pointers */
        p = residentSymbolFind(fe10_p32(fe10_ld32((u8*)t + 4 * streamReadU8(s))));
#else
        p = residentSymbolFind(t[streamReadU8(s)]);
#endif
        if (p) {
#if TARGET_PC
            u->ptr[3] = ((void*)fe10_p32(fe10_ld32(p)));
#else
            u->ptr[3] = *(void**)p;
#endif
            u->cnt[3] = 0;
        }
        t = (void**)residentDataFindByName(lbl_803691D0 + 0x2e);
#if TARGET_PC   /* CP_*SEQ_LIST file tables: big-endian 32-bit name pointers */
        p = residentSymbolFind(fe10_p32(fe10_ld32((u8*)t + 4 * streamReadU8(s))));
#else
        p = residentSymbolFind(t[streamReadU8(s)]);
#endif
        if (p) {
#if TARGET_PC
            u->p3A4 = ((void*)fe10_p32(fe10_ld32(p)));
#else
            u->p3A4 = *(void**)p;
#endif
        }
    }
    u->cnt[0] = streamReadU8(s);
    u->cnt[1] = streamReadU8(s);
    u->cnt[2] = streamReadU8(s);
    u->cnt[3] = streamReadU8(s);
    u->w3B4 = streamReadU32Be(s);
    u->h3B8 = streamReadU16Be(s);
    u->b3BA = streamReadU8(s);
    u->b3BC = streamReadU8(s);
    u->b3A8 = streamReadU8(s);
    *(u16*)&u->pad3BD[1] = streamReadU16Be(s);
    streamReadU16Be(s);
}

}
