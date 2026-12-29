#include "game/names.h"
/* Unit save and load, map-range scan, 801213D0..80121A28. */
#include "game/rH_80112B48/unit.h"
#include "game/rH_80112B48/map.h"
#pragma auto_inline off

extern "C" {

extern Map lbl_803EC898;
struct Side { u8 v[0xc]; };
extern Side* lbl_804CB814;
extern void* lbl_804CBFC8;
extern char lbl_80369010[];

extern void streamWriteU8(void*, u8);
extern void streamWriteU16(void*, u16);
extern void streamWriteBytes(void*, u32, void*);
extern u8 streamReadU8(void*);
extern u16 streamReadU16Be(void*);
extern void streamReadBytes(void*, u8, void*);
#if TARGET_PC
extern FE10_PROTO void unitStatusWrite(void*, void*);
extern FE10_PROTO void unitStatusRead(void*, void*);
#else
extern void unitStatusWrite(void*, void*);
extern void unitStatusRead(void*, void*);
#endif
extern void skillTableWriteStream(void*, void*);
extern void skillTableReadStream(void*, void*);
extern void itemSlotWriteToSave(Inv*, void*);
extern void itemSlotReadFromSave(Inv*, void*);
#if TARGET_PC
extern FE10_PROTO void itemSlotWriteToStream(void*, void*);
extern FE10_PROTO void itemSlotReadFromStream(void*, void*);
extern FE10_PROTO void unitSubRecordWrite(void*, void*);
extern FE10_PROTO void unitSubRecordRead(void*, void*);
#else
extern void itemSlotWriteToStream(void*, void*);
extern void itemSlotReadFromStream(void*, void*);
extern void unitSubRecordWrite(void*, void*);
extern void unitSubRecordRead(void*, void*);
#endif
extern u8 unitSupportPartnerCount(Unit*);
extern Person* unitGetSupportTarget(Unit*);
extern void unitSetSupportTarget(Unit*, void*);
extern void unitSaveAiState(Unit*, void*);
extern void unitLoadAiState(Unit*, void*);
extern void unitHeadingWrite(Unit*, void*);
extern void unitAnimFieldsInitFromRecord(Unit*, void*);
extern void saveGameBlockAddress(Unit*);
extern void* nameRegistryPidName(void*, u16);
extern void* nameRegistryJidName(void*, u16);
extern void* personRecordByName(void*);
extern void* jobRecordByName(void*);
extern void* personRecordById(u16);
extern void* jobRecordById(u16);
extern void unitSetArmyRecord(Unit*, void*);
extern void unitTeamRefreshFromBlock(Unit*);
extern void mapPlaneSelect(Map*, int);
extern void mapPlaneFill(Map*, int, int);
extern void mapMoveCostGridBuildForUnit(Map*, Unit*);
extern s16 mapTileMoveCostForUnit(Map*, int, int);
#if TARGET_PC
extern FE10_PROTO void mapMoveCostArmyFlagsSet(Map*, p32arg);
#else
extern void mapMoveCostArmyFlagsSet(Map*, int);
#endif
extern void mapMoveCostGridBuildForClass(Map*, void*);
extern void mapMoveRangeFloodFill(Map*, int, int, int);
extern int aiTileClosedToArmy2Unit(Unit*, int, int);

#if TARGET_PC   /* bit-set members of the Wii-layout unit: MWCC vptr at +0 */
struct VSave {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void save(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    void load(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C, a0); }
};
#else
struct VSave {
    virtual void save(void*);
    virtual void load(void*);
};
#endif
#define VS(u, off) ((VSave*)((u8*)(u) + (off)))
#define U16(u, off) (*(u16*)((u8*)(u) + (off)))
#define U8(u, off) (*(u8*)((u8*)(u) + (off)))

#define ABS(a) ((a) < 0 ? -(a) : (a))

#pragma push
#pragma use_lmw_stmw on
void unitWarpRangeMark(Unit* u, int r) {
    s8 ux = u->x;
    s8 uy = u->y;
    int y;

    mapPlaneSelect(&lbl_803EC898, 6);
    mapPlaneFill(&lbl_803EC898, 6, -1);
    mapMoveCostGridBuildForUnit(&lbl_803EC898, u);
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (ABS(ux - x) + ABS(uy - y) <= r) {
                Map* q = (Map*)((u8*)&lbl_803EC898 + (s8)y * 0x40 + (s8)x);
                if (q->ter[0][0] == 0 && *(s8*)q->g5 == 0 && q->ter[2][0] != 0) {
                    if (mapTileMoveCostForUnit(&lbl_803EC898, (s8)x, (s8)y) <= 30000) {
                        lbl_803EC898.cur[(s8)x + (s8)y * 0x40] = 0;
                    }
                }
            }
        }
    }
}

#pragma pop

#define Uid(p) ((p) ? (p)->fc : 0)

void unitSaveToStream(Unit* u, void* s) {
    Person* p = u->person;
    if (p == 0) {
        streamWriteU16(s, 0);
    } else {
        streamWriteU16(s, p->id);
        streamWriteU16(s, U16(u->job, 0xec));
        streamWriteU8(s, u->team[8]);
        streamWriteU8(s, u->prev ? U8(u->prev, 0xfc) : 0);
        streamWriteU8(s, u->next ? U8(u->next, 0xfc) : 0);
        streamWriteU8(s, u->actor ? U8(u->actor, 0xfc) : 0);
        streamWriteU8(s, u->fd);
        streamWriteU8(s, u->gauge);
        streamWriteU8(s, u->ff);
        streamWriteU8(s, u->u100);
        streamWriteU8(s, u->pad101);
        streamWriteU8(s, u->x);
        streamWriteU8(s, u->y);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
        fe10_save_raw(s, 8, &u->flags, "4");
#else
        streamWriteBytes(s, 8, &u->flags);
#endif
        unitStatusWrite(u->skills110, s);
        streamWriteU8(s, u->hp);
        streamWriteU8(s, u->exp115);
        streamWriteU8(s, u->u116);
        streamWriteBytes(s, 8, u->stat);
        streamWriteBytes(s, 8, u->pad121);
        skillTableWriteStream(u->skills, s);
        {
            Inv* it = u->inv;
            int i;
            for (i = 0; i < 7; i++) {
                itemSlotWriteToSave(it, s);
                it++;
            }
        }
        itemSlotWriteToStream(u->s2D4, s);
        unitSubRecordWrite((u8*)u + 0x382, s);
        if (unitSupportPartnerCount(u)) {
            VS(u, 0x2ec)->save(s);
            streamWriteU16(s, unitGetSupportTarget(u) ? unitGetSupportTarget(u)->id : 0);
            {
                int c = unitSupportPartnerCount(u);
                streamWriteU8(s, c);
            }
            streamWriteBytes(s, unitSupportPartnerCount(u), u->sup);
            VS(u, 0x348)->save(s);
            VS(u, 0x358)->save(s);
            VS(u, 0x368)->save(s);
        }
        streamWriteU8(s, U8(u, 0x378));
        streamWriteU8(s, U8(u, 0x379));
        streamWriteU16(s, U16(u, 0x37a));
        streamWriteU16(s, U16(u, 0x37c));
        unitSaveAiState(u, s);
        unitHeadingWrite(u, s);
        streamWriteU8(s, u->u117);
        streamWriteU8(s, u->u118);
        streamWriteU16(s, u->h37E);
        streamWriteU8(s, u->b380);
    }
}

static inline Unit* UnitRead(void* s) {
    return UnitGet(streamReadU8(s));
}

#pragma push
#pragma use_lmw_stmw on
BOOL unitLoadFromStream(Unit* u, void* s) {
    u16 id;
    void* g;
    saveGameBlockAddress(u);
    id = streamReadU16Be(s);
    if (id == 0) {
        return 0;
    }
    g = lbl_804CBFC8;
    {
        void* a;
        void* b;
        if (g) {
            a = personRecordByName(nameRegistryPidName(g, id));
            b = jobRecordByName(nameRegistryJidName(g, streamReadU16Be(s)));
        } else {
            a = personRecordById(id);
            b = jobRecordById(streamReadU16Be(s));
        }
        u->person = (Person*)a;
        u->job = (Job*)b;
    }
    {
        u8 c = streamReadU8(s);
        unitSetArmyRecord(u, &lbl_804CB814[c]);
    }
    u->prev = UnitRead(s);
    u->next = UnitRead(s);
    u->actor = (u8*)UnitRead(s);
    u->fd = streamReadU8(s);
    u->gauge = streamReadU8(s);
    u->ff = streamReadU8(s);
    u->u100 = streamReadU8(s);
    u->pad101 = streamReadU8(s);
    u->x = streamReadU8(s);
    u->y = streamReadU8(s);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(s, 8, &u->flags, "4");
#else
    streamReadBytes(s, 8, &u->flags);
#endif
    unitStatusRead(u->skills110, s);
    u->hp = streamReadU8(s);
    u->exp115 = streamReadU8(s);
    u->u116 = streamReadU8(s);
    streamReadBytes(s, 8, u->stat);
    streamReadBytes(s, 8, u->pad121);
    skillTableReadStream(u->skills, s);
    {
        Inv* it = u->inv;
        int i;
        for (i = 0; i < 7; i++) {
            itemSlotReadFromSave(it, s);
            it++;
        }
    }
    itemSlotReadFromStream(u->s2D4, s);
    unitSubRecordRead((u8*)u + 0x382, s);
    if (unitSupportPartnerCount(u)) {
        int k;
        VS(u, 0x2ec)->load(s);
        k = streamReadU16Be(s);
        if (g) {
            unitSetSupportTarget(u, k ? personRecordByName(nameRegistryPidName(g, k)) : 0);
        } else {
            unitSetSupportTarget(u, k ? personRecordById(k) : 0);
        }
        streamReadBytes(s, streamReadU8(s), u->sup);
        VS(u, 0x348)->load(s);
        VS(u, 0x358)->load(s);
        VS(u, 0x368)->load(s);
    }
    U8(u, 0x378) = streamReadU8(s);
    U8(u, 0x379) = streamReadU8(s);
    U16(u, 0x37a) = streamReadU16Be(s);
    U16(u, 0x37c) = streamReadU16Be(s);
    unitLoadAiState(u, s);
    unitAnimFieldsInitFromRecord(u, s);
    u->u117 = streamReadU8(s);
    u->u118 = streamReadU8(s);
    u->h37E = streamReadU16Be(s);
    u->b380 = streamReadU8(s);
    unitTeamRefreshFromBlock(u);
    return 1;
}
#pragma pop

}
