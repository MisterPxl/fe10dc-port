#include "game/names.h"
#include "game/rules.h"
#include "game/rS_8023FD30/types.h"
/* Top of the save stream: system block, then one tagged section per game subsystem. */
struct SaveSysB {
    u64 magic;
    u32 date;
    u32 ver;
    u64 v10;
    u32 v18;
    u32 v1C;
    s64 time;
    u64 v28;
    u8 v30;
    u8 v31;
    u8 v32;
    u8 v33;
    u8 v34;
    u8 v35;
    u8 v36;
    u8 v37;
    s16 v38;
    u8 pad3A[0x55 - 0x3A];
    u8 v55;
};
struct GameState {
    u8 pad00[0x10];
    u8 v10;
    u8 pad11;
    s16 v12;
    u8 pad14[0x9C - 0x14];
    u8 v9C;
    u8 pad9D[2];
    u8 v9F;
    u64 vA0;
};
#if TARGET_PC
/* host: the vectors of rS fn_80242E50.cpp (PVec: 32-bit data slot) */
struct Blob {
    FE10_P32(u8) data;
    u32 size;
    u32 cap;
};
struct LongStr {
    be32 word0; /* MSL string header: the long flag is the top bit of byte 0 */
    u32 size;
    FE10_P32(void) data;
};
#else
struct Blob {
    u8* data;
    u32 size;
    u32 cap;
};
struct LongStr {
    u32 word0;
    u32 size;
    void* data;
};
#endif
struct NameLists {
    Blob v[8];
    LongStr s60;
};
#if TARGET_PC
/* host: the MemStream layout (rD fn_80089AA8.cpp): 8-byte pointers, owned +0x18, vtable +0x20 */
struct Reader {
    void* data;
    void* cur;
    u32 size;
    u32 sizeHi;
    u8 own;
    u8 pad19[7];
    void* vt;
};
#else
struct Reader {
    void* data;
    void* cur;
    u32 size;
    u8 own;
    u8 pad0D[3];
    void* vt;
};
#endif
extern "C" {
extern SaveSysB lbl_80429400;
extern GameState lbl_803CAB38;
extern u8 lbl_803E9000[];
extern u8 lbl_803E9288[];
extern u8 lbl_803CB770[];
extern u8 lbl_803CA870[];
extern char lbl_80372B4C[];
extern char lbl_80380940[];
extern u8* lbl_804CBFD0;
s64 OSGetTime(void);
void streamInitRead(void*, void*);
void gameHeapFree(void*);
int saveLoadGameState(void*);
void saveSlotHeaderWrite(void*, void*);
void streamWriteFourBytes(void*, const char*);
void streamWriteBytes(void*, u32, void*);
void nameRegistrySave(void*);
void saveWriteGameData(void*, void*);
void mapViewSettingsSave(void*);
void unitsSaveAll(void*);
void convoyWrite(void*);
void itemListWrite(void*, void*);
void mapObjTableSave(void*, void*);
void supportEntriesWrite(void*);
void bondRecordsWrite(void*);
#if TARGET_PC
FE10_PROTO void saveWriteTimestampWord(void*);
FE10_PROTO void saveWriteActionRecord(void*, void*);
#else
void saveWriteTimestampWord(void*);
void saveWriteActionRecord(void*, void*);
#endif

extern NameLists* lbl_804CBFC8;
extern u32 lbl_804CB80C;
extern u32 lbl_804CB800;
void* fn_80079150(u32);
void fn_80079210(void*);
void saveSlotHeaderRead(void*, void*);
void streamMatchTag(void*, const char*);
void streamReadBytes(void*, u32, void*);
#if TARGET_PC
FE10_PROTO void nameRegistryLoad(void*, void*);
#else
void nameRegistryLoad(void*, void*);
#endif
void saveReadGameData(void*, void*);
void mapViewSettingsLoad(void*);
void unitsLoadAll(void*);
void convoyRead(void*);
void itemListRead(void*, void*);
void mapObjTableLoad(void*, void*);
void supportEntriesRead(void*);
void bondRecordsRead(void*);
#if TARGET_PC
FE10_PROTO void saveReadTimestampWord(void*);
#else
void saveReadTimestampWord(void*);
#endif
int saveLoadGameStateFromGlobalStream(void) {
    Reader r;
    streamInitRead(&r, lbl_804CBFD0);
    int v = saveLoadGameState(&r);
    r.vt = lbl_80380940;
    if (r.own) {
        gameHeapFree(r.data);
        r.data = 0;
        r.own = 0;
    }
    return v;
}
static inline void blobFree(Blob* b) {
    if (b) {
        if (b) {
            if (b) {
                if (b) {
                    if (b->data) {
                        b->size -= (b->data + b->size) - b->data;
                        fn_80079210(b->data);
                    }
                }
            }
        }
    }
}
int saveLoadGameState(void* st) {
    const char* s;
    NameLists* t;
    SaveSysB* sys;
    sys = &lbl_80429400;
    saveSlotHeaderRead(sys, st);
    t = (NameLists*)fn_80079150(0x6C);
    if (t) {
        u32* w = (u32*)t;
        w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; w[4] = 0; w[5] = 0; w[6] = 0; w[7] = 0; w[8] = 0;
        w[9] = 0; w[10] = 0; w[11] = 0; w[12] = 0; w[13] = 0; w[14] = 0; w[15] = 0; w[16] = 0; w[17] = 0;
        w[18] = 0; w[19] = 0; w[20] = 0; w[21] = 0; w[22] = 0; w[23] = 0; w[24] = 0; w[25] = 0; w[26] = 0;
    }
    lbl_804CBFC8 = t;
    s = lbl_80372B4C;
    streamMatchTag(st, s + 0xBF);
    nameRegistryLoad(t, st);
    streamMatchTag(st, s + 0xC4);
    saveReadGameData(&lbl_803CAB38, st);
    streamMatchTag(st, s + 0xC9);
    mapViewSettingsLoad(st);
    streamMatchTag(st, s + 0xCE);
    unitsLoadAll(st);
    streamMatchTag(st, s + 0xD3);
    convoyRead(st);
    itemListRead(lbl_803E9000, st);
    streamMatchTag(st, s + 0xD8);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(st, 0xC, lbl_803E9288, "2");
#else
    streamReadBytes(st, 0xC, lbl_803E9288);
#endif
    streamMatchTag(st, s + 0xDD);
    mapObjTableLoad(lbl_803CB770, st);
    if (sys->ver >= 9) {
        streamMatchTag(st, s + 0xE2);
        supportEntriesRead(st);
        streamMatchTag(st, s + 0xE7);
        bondRecordsRead(st);
    } else {
        lbl_804CB80C = 0;
        lbl_804CB800 = 0;
    }
    streamMatchTag(st, lbl_80372B4C + 0xEC);
    saveReadTimestampWord(st);
    NameLists* d = lbl_804CBFC8;
    if (d) {
        if (&d->s60) {
            if (d->s60.word0 >> 31) {
                fn_80079210(d->s60.data);
            }
        }
        blobFree(&d->v[7]);
        blobFree(&d->v[6]);
        blobFree(&d->v[5]);
        blobFree(&d->v[4]);
        blobFree(&d->v[3]);
        blobFree(&d->v[2]);
        blobFree(&d->v[1]);
        blobFree(&d->v[0]);
        fn_80079210(d);
    }
    lbl_804CBFC8 = 0;
#if TARGET_PC
    fe10_ironman_loaded();
#endif
    return 1;
}
int saveGameStateToStream(void* st) {
    SaveSysB* sys = &lbl_80429400;
    sys->ver = 0x11;
    sys->time = OSGetTime();
    GameState* g = &lbl_803CAB38;
    sys->v28 = g->vA0;
    sys->v34 = g->v9F;
    sys->v35 = sys->v55;
    sys->v36 = g->v10;
    sys->v38 = g->v12;
    switch (sys->v31) {
    case 0:
        sys->v37 = g->v9C;
        break;
    case 1:
        sys->v37 = 8;
        break;
    }
    saveSlotHeaderWrite(sys, st);
    const char* s = lbl_80372B4C;
    streamWriteFourBytes(st, s + 0xBF);
    nameRegistrySave(st);
    streamWriteFourBytes(st, s + 0xC4);
    saveWriteGameData(&lbl_803CAB38, st);
    streamWriteFourBytes(st, s + 0xC9);
    mapViewSettingsSave(st);
    streamWriteFourBytes(st, s + 0xCE);
    unitsSaveAll(st);
    streamWriteFourBytes(st, s + 0xD3);
    convoyWrite(st);
    itemListWrite(lbl_803E9000, st);
    streamWriteFourBytes(st, s + 0xD8);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(st, 0xC, lbl_803E9288, "2");
#else
    streamWriteBytes(st, 0xC, lbl_803E9288);
#endif
    streamWriteFourBytes(st, s + 0xDD);
    mapObjTableSave(lbl_803CB770, st);
    streamWriteFourBytes(st, s + 0xE2);
    supportEntriesWrite(st);
    streamWriteFourBytes(st, s + 0xE7);
    bondRecordsWrite(st);
    streamWriteFourBytes(st, s + 0xEC);
    saveWriteTimestampWord(st);
    return 1;
}
int gameSnapshotWrite(void* st) {
    SaveSysB* sys = &lbl_80429400;
    GameState* g = &lbl_803CAB38;
    sys->ver = 0x11;
    sys->v35 = sys->v55;
    sys->v36 = g->v10;
    sys->v38 = g->v12;
    sys->v37 = g->v9C;
    saveSlotHeaderWrite(sys, st);
    const char* s = lbl_80372B4C;
    streamWriteFourBytes(st, s + 0xC4);
    saveWriteGameData(g, st);
    streamWriteFourBytes(st, s + 0xC9);
    mapViewSettingsSave(st);
    streamWriteFourBytes(st, s + 0xCE);
    unitsSaveAll(st);
    streamWriteFourBytes(st, s + 0xD3);
    convoyWrite(st);
    itemListWrite(lbl_803E9000, st);
    streamWriteFourBytes(st, s + 0xD8);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_save_raw(st, 0xC, lbl_803E9288, "2");
#else
    streamWriteBytes(st, 0xC, lbl_803E9288);
#endif
    streamWriteFourBytes(st, s + 0xDD);
    mapObjTableSave(lbl_803CB770, st);
    streamWriteFourBytes(st, s + 0xE2);
    supportEntriesWrite(st);
    streamWriteFourBytes(st, s + 0xE7);
    bondRecordsWrite(st);
    streamWriteFourBytes(st, s + 0xF2);
    saveWriteActionRecord(lbl_803CA870, st);
    streamWriteFourBytes(st, s + 0xEC);
    saveWriteTimestampWord(st);
    return 1;
}
}
