#include "game/names.h"
#include "game/rS_8023FD30/types.h"
extern "C" {
extern u8* lbl_804CBFD0;
extern s32 lbl_804CBFCC;
extern const char* lbl_804CAAB0;
extern const char* lbl_804CAAB8;
extern char lbl_80372B4C[];
extern char lbl_80380940[];
extern u8 lbl_80427820[];
s32 fn_80315C6C(void*);
s32 fn_80315A5C(void*);
int fn_80290D04(char*, u32, const char*, ...);
s32 fn_80314598(char*, void*, s32);
s32 fn_80313E54(void*, s32, s32);
s32 fn_80313C94(void*, void*, s32);
s32 fn_80314818(void*);
void* heapAllocAlignedTail(u32, u32);
void heapFreeAligned(void*);
void streamInitRead(void*, void*);
void saveLoadGameState(void*);
void saveJobVerifyBanner(void*);
void saveHeaderInit(void*, s32, u8, u8);
s64 OSGetTime(void);
void copyWords(void*, void*, u32);
void fe8DataReaderInit(void*, void*);
void fe8DataApplySupportsToSave(void*);
void saveGameStateToStream(void*);
void saveSystemDataRead(void*, void*);
void saveSlotHeaderRead(void*, void*);
void gameHeapFree(void*);
void wordFill(void*, s32, u32);
void saveSystemDataWrite(void*, void*);
s32 fn_8031490C(char*, void*, s32, void*, u32);
s32 fn_80313D74(void*, void*, u32);
s32 fn_80314C40(void*);
extern char lbl_80380928[];
}

#if TARGET_PC
struct SaveHeader {   /* save file data: big-endian (written by the MemStream serializers) */
    FE10_BE64 magic;
    FE10_BE32 date;
    u8 pad0C[0xC];
    FE10_BE32 crc;
};
#else
struct SaveHeader {
    u64 magic;
    u32 date;
    u8 pad0C[0xC];
    u32 crc;
};
#endif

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

static inline BOOL magicOk(SaveHeader* h, u64 m, u32 d) {
    BOOL ok = 0;
    if (h->magic == m && h->date == d) {
        ok = 1;
    }
    return ok;
}
static inline BOOL headerOk(SaveHeader* h) { return magicOk(h, 0x4645313041444154ULL, 0x20060920); }
static inline BOOL sysOk(SaveHeader* h) { return magicOk(h, 0x4645313041535953ULL, 0x20061002); }

static inline u32 crcCalc(u32* t, u8* p, int n) {
    u32 c = 0xFFFFFFFF;
    for (int i = 0; i < n; i++) {
        c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    }
    return c ^ 0xFFFFFFFF;
}

static inline s32 slotPos(s8 s) { return s * 0x18000 + 0x4000; }
static inline s32 slotPos2(s8* s) { return *s * 0x18000 + 0x4000; }
static inline u32* crcTableNew() {
    u32* t = (u32*)heapAllocAlignedTail(0x400, 0x40);
    for (u32 i = 0; i < 0x100; i++) {
        u32 c = i;
        for (int j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c = c >> 1;
            }
        }
        t[i] = c;
    }
    return t;
}
static inline BOOL crcOk(SaveHeader* h, int size) {
    u32* t = crcTableNew();
    u32 stored = h->crc;
    h->crc = 0;
    u32 got = crcCalc(t, (u8*)h, size);
    h->crc = stored;
    heapFreeAligned(t);
    return stored == got;
}
static inline BOOL headerCrcOk(SaveHeader* h) {
    if (!headerOk(h)) {
        return 0;
    }
    return crcOk(h, 0x18000);
}
static inline BOOL sysCrcOk(SaveHeader* h) {
    if (!sysOk(h)) {
        return 0;
    }
    return crcOk(h, 0x4000);
}
#if TARGET_PC
struct LoadArg {   /* the JobArg of rS fn_8024B450.cpp: dst is its 32-bit word e */
    s8 slot;
    u8 pad01[7];
    FE10_P32(void) dst;
};
#else
struct LoadArg {
    s8 slot;
    u8 pad01[7];
    void* dst;
};
#endif

/* One attempt to read and verify the file; err is -3 when the file system was busy. */
#define READ_FILE(pos, size, OK, CRCOK) \
        u32 info[0x24]; \
        char tmp[0x40]; \
        char name[0x40]; \
        err = fn_80315C6C(tmp); \
        if (err != 0) goto done; \
        err = fn_80315A5C(tmp); \
        if (err != 0) goto done; \
        fn_80290D04(name, 0x40, lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB8); \
        err = fn_80314598(name, info, 1); \
        if (err != 0) goto done; \
        err = fn_80313E54(info, pos, 0); \
        if (err != pos) { \
            if (err == 0) { \
                err = -8; \
            } \
            fn_80314818(info); \
            goto done; \
        } \
        err = fn_80313C94(info, buf, size); \
        if (err != size) { \
            if (err == 0) { \
                err = -8; \
            } \
            fn_80314818(info); \
            goto done; \
        } \
        err = fn_80314818(info); \
        if (err != 0) goto done; \
        if (!OK(buf)) { \
            err = -0xC; \
            goto done; \
        } \
        if (!CRCOK(buf)) { \
            err = -0x100; \
            goto done; \
        }

#define READ_INTO(fn2, dst) \
        { \
            Reader r; \
            streamInitRead(&r, buf); \
            fn2(dst, &r); \
            r.vt = lbl_80380940; \
            if (r.own) { \
                gameHeapFree(r.data); \
                r.data = 0; \
                r.own = 0; \
            } \
        }



#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct SaveArg {
    s8 a;
    u8 b;
    u8 c;
    u8 pad03;
    FE10_P32(void) d;
};
#else
struct SaveArg {
    s8 a;
    u8 b;
    u8 c;
    u8 pad03;
    void* d;
};
#endif

struct SysHeader {
    u8 pad00[0x10];
    s64 time;
    u8 pad18[4];
    s32 count;
    u8 pad20[0x10];
    u8 v30;
    u8 v31;
    u8 v32;
    u8 pad33[0xD];
    u32 flags;
    u8 pad44[0x2C];
    u8 v70[0x1000];
};

extern "C" SysHeader lbl_80429400;
#define WRITE_FILE(pos, buf2) \
        u32 info[0x24]; \
        char tmp[0x40]; \
        char name[0x40]; \
        err = fn_80315C6C(tmp); \
        if (err != 0) goto done; \
        err = fn_80315A5C(tmp); \
        if (err != 0) goto done; \
        fn_80290D04(name, 0x40, lbl_80372B4C + 0x70, lbl_804CAAB0, lbl_804CAAB8); \
        err = fn_8031490C(name, info, 2, work, 0x2000); \
        if (err != 0) goto done; \
        err = fn_80313E54(info, 0, 0); \
        if (err != 0) { \
            if (err == 0) { \
                err = -8; \
            } \
            fn_80314C40(info); \
            goto done; \
        } \
        err = fn_80313D74(info, buf, 0x4000); \
        if (err != 0x4000) { \
            if (err == 0) { \
                err = -8; \
            } \
            fn_80314C40(info); \
            goto done; \
        } \
        err = fn_80313E54(info, pos, 0); \
        if (err != pos) { \
            if (err == 0) { \
                err = -8; \
            } \
            fn_80314C40(info); \
            goto done; \
        } \
        err = fn_80313D74(info, buf2, 0x18000); \
        if (err != 0x18000) { \
            if (err == 0) { \
                err = -8; \
            } \
            fn_80314C40(info); \
            goto done; \
        } \
        err = fn_80314C40(info);

#pragma use_lmw_stmw on
extern "C" {
#if TARGET_PC
void fe10_restart_saved(int slot, int battle);   /* port/rvl-extra/restart.cpp */
#endif
int saveJobWriteSlotA(SaveArg* arg) {
/*P*/
    BOOL ok;
    u8* data;
    SaveHeader* buf;
    SaveHeader* buf2;
    SysHeader* sys;
    void* work;
    s32 err;
/*E*/
    saveJobVerifyBanner(arg);
    sys = &lbl_80429400;
    data = lbl_80427820;
    ok = 0;
    sys->v31 = ok;
    sys->v30 = arg->a;
    sys->count++;
    data[0x1BC9] = sys->v30;
    buf = (SaveHeader*)heapAllocAlignedTail(0x4000, 0x40);
    buf2 = (SaveHeader*)lbl_804CBFD0;
    work = heapAllocAlignedTail(0x2000, 0x40);
    wordFill(buf, -1, 0x4000);
    wordFill(buf2, -1, 0x18000);
    {
        Reader w;
        w.vt = lbl_80380928;
        w.own = ok;
        w.data = buf;
        w.cur = buf;
        w.size = 0x4000;
        saveSystemDataWrite(data, &w);
        if (buf->magic == 0x4645313041535953ULL && buf->date == 0x20061002) {
            ok = 1;
        }
        if (ok) {
            u32* t = crcTableNew();
            buf->crc = 0;
            buf->crc = crcCalc(t, (u8*)buf, 0x4000);
            heapFreeAligned(t);
        }
        w.vt = lbl_80380940;
        if (w.own) {
            gameHeapFree(w.data);
            w.data = 0;
            w.own = 0;
        }
    }
    {
        Reader w;
        ok = 0;
        w.vt = lbl_80380928;
        w.own = ok;
        w.data = buf2;
        w.cur = buf2;
        w.size = 0x18000;
        saveGameStateToStream(&w);
        if (buf2->magic == 0x4645313041444154ULL && buf2->date == 0x20060920) {
            ok = 1;
        }
        if (ok) {
            u32* t = crcTableNew();
            buf2->crc = 0;
            buf2->crc = crcCalc(t, (u8*)buf2, 0x18000);
            heapFreeAligned(t);
        }
        w.vt = lbl_80380940;
        if (w.own) {
            gameHeapFree(w.data);
            w.data = 0;
            w.own = 0;
        }
    }
    do {
        WRITE_FILE(arg->a * 0x18000 + 0x4000, buf2)
    done:
        lbl_804CBFCC = err;
    } while (err == -3);
#if TARGET_PC
    if (err == 0) fe10_restart_saved(arg->a, 0);
#endif
    heapFreeAligned(buf);
    heapFreeAligned(work);
    return 0;
}

int saveJobWriteSuspend(SaveArg* arg) {
/*P*/
    BOOL ok;
    u8* data;
    SaveHeader* buf;
    SaveHeader* buf2;
    SysHeader* sys;
    void* work;
    s32 err;
/*E*/
    saveJobVerifyBanner(arg);
    sys = &lbl_80429400;
    data = lbl_80427820;
    BOOL one = 1;
    sys->v31 = one;
    sys->count++;
    {
        u8 a = sys->v30;
        sys->v32 = a;
        data[0x1BC9] = a;
    }
    buf = (SaveHeader*)heapAllocAlignedTail(0x4000, 0x40);
    buf2 = (SaveHeader*)lbl_804CBFD0;
    work = heapAllocAlignedTail(0x2000, 0x40);
    wordFill(buf, -1, 0x4000);
    wordFill(buf2, -1, 0x18000);
    {
        Reader w;
        ok = 0;
        w.vt = lbl_80380928;
        w.own = ok;
        w.data = buf;
        w.cur = buf;
        w.size = 0x4000;
        saveSystemDataWrite(data, &w);
        if (buf->magic == 0x4645313041535953ULL && buf->date == 0x20061002) {
            ok = one;
        }
        if (ok) {
            u32* t = crcTableNew();
            buf->crc = 0;
            buf->crc = crcCalc(t, (u8*)buf, 0x4000);
            heapFreeAligned(t);
        }
        w.vt = lbl_80380940;
        if (w.own) {
            gameHeapFree(w.data);
            w.data = 0;
            w.own = 0;
        }
    }
    {
        Reader w;
        ok = 0;
        w.vt = lbl_80380928;
        w.own = ok;
        w.data = buf2;
        w.cur = buf2;
        w.size = 0x18000;
        saveGameStateToStream(&w);
        if (buf2->magic == 0x4645313041444154ULL && buf2->date == 0x20060920) {
            ok = 1;
        }
        if (ok) {
            u32* t = crcTableNew();
            buf2->crc = 0;
            buf2->crc = crcCalc(t, (u8*)buf2, 0x18000);
            heapFreeAligned(t);
        }
        w.vt = lbl_80380940;
        if (w.own) {
            gameHeapFree(w.data);
            w.data = 0;
            w.own = 0;
        }
    }
    do {
        WRITE_FILE(arg->a * 0x18000 + 0x94000, buf2)
    done:
        lbl_804CBFCC = err;
    } while (err == -3);
#if TARGET_PC
    if (err == 0) fe10_restart_saved(arg->a, 1);
#endif
    heapFreeAligned(buf);
    heapFreeAligned(work);
    return 0;
}
}
/* WIP: saveJobWriteSlotA and saveJobWriteSuspend, siblings of saveJobWriteSlot. Everything but the preamble fits.
   The original keeps the 0 (or 1) stored to sys->v31 in r31 (r30) across the calls and reuses it for
   w.own / ok (`mr r31, r30`); here it is rematerialised, which also shifts the registers. */
/* Update: saveJobWriteSlotA is now 5 lines off. The head matches with `sys->v30 = arg->a; ...;
   data[0x1BC9] = sys->v30;`. Only `li r5,0; stb r5` should be `stb r31`: the first w.own reuses the
   0 in r31 from the top. Local copies, struct members, late-folded inlines and dead control flow all
   still get propagated. saveJobWriteSuspend needs the same (`li r30,1` kept for `mr r31,r30`). */
