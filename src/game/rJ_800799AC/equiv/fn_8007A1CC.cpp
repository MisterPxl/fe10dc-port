#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): cardOpenAndStartRead. Self-contained. fn_800799AC.cpp with exported bodies removed plus the draft from wip/fn_80079D90.cpp. Moved (harmless): li r6,0 (constant argument) scheduled two slots earlier. */
/* CRC32 and the NAND save-file process. */
#include "game/rJ_800799AC/proc.h"

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct SaveFile {
    u8 buf[0xA000];
    int fd;        /* 0xA000 */
    volatile int result; /* 0xA004 written by NAND callbacks */
    int size;      /* 0xA008 stat result */
    u8 padA00C[0xC];
    u8 opened;     /* 0xA018 */
    u8 dirOpen;    /* 0xA019 */
    u8 busy;       /* 0xA01A */
    u8 padA01B;
    u8 cmdBlock[0x14]; /* 0xA01C */
    u32 tick;      /* 0xA030 */
    FE10_P32(void) data;    /* 0xA034 */
};
#else
struct SaveFile {
    u8 buf[0xA000];
    int fd;        /* 0xA000 */
    volatile int result; /* 0xA004 written by NAND callbacks */
    int size;      /* 0xA008 stat result */
    u8 padA00C[0xC];
    u8 opened;     /* 0xA018 */
    u8 dirOpen;    /* 0xA019 */
    u8 busy;       /* 0xA01A */
    u8 padA01B;
    u8 cmdBlock[0x14]; /* 0xA01C */
    u32 tick;      /* 0xA030 */
    void* data;    /* 0xA034 */
};
#endif

extern "C" {

extern SaveFile lbl_803CD8E0;
extern const char lbl_80362390[];
extern u8 lbl_803808A0[];
extern u8 lbl_803808F0[];

void procScriptGotoState(Proc* p, int label);
Proc* procCreate(void* script, Proc* parent);
Proc* spriteCreateActive(void* script, Proc* parent);
void nodeDestroy(Proc* p);
int fn_802F55B0(int fd, int index, char* name);
int fn_80291188(const char* a, const char* b);
int fn_8028E6E0(const char* a, const char* b, int n);
int fn_802F4E04(int fd, int index, void* out);
int fn_802F1C8C(int fd);
int fn_802F4318(int a, int b, int* out);
int fn_802F4A64(int fd, void* buf, void (*a)(int), void (*b)(int));
int fn_802F4224(int fd, void (*cb)(int));
int fn_802F531C(void* block, void* data, int size, int x, void (*cb)(int));
int fn_802F4FE8(void* block);
int fn_802F4C08(int fd);
u32 OSGetTick(void);
void crc32BuildTable(u32* table);

u32 crc32Buffer(u32* table, const u8* data, int len);


#pragma use_lmw_stmw on

int cardFileFindAndOpen(int fd, const char* name, void* out);

#pragma use_lmw_stmw off

int cardHasWorkOutstanding(void);


void cardOpDone(int);
void cardDetached(int);

int cardErrorJump(Proc* p);

int scriptMCResult(void);

void cardWorkSetResult(int r);

int cardImageNotPlaceholder(const char* s);


static inline BOOL isDone(void) {
    int t = 1;
    if (lbl_803CD8E0.result != -1 && lbl_803CD8E0.busy == 0) {
        t = 0;
    }
    return t;
}

static inline BOOL isOk(void) {
    int t = 0;
    if (lbl_803CD8E0.result == 0 && lbl_803CD8E0.busy == 0) {
        t = 1;
    }
    return t;
}
int cardProbe(Proc* p);

void cardMount(Proc* p);

void cardCheckAfterOp(Proc* p);

void cardSetMountedOnResult(void);

void cardStartTickRecord(void);

Proc* mcMountStart(Proc* parent);


static inline BOOL checkError(Proc* p) {
    if (lbl_803CD8E0.result < 0) {
        procScriptGotoState(p, 0x63);
        lbl_803CD8E0.busy = 0;
        return 1;
    }
    return 0;
}
void cardReadFinish(Proc* p);

Proc* procMcReadSpawn(void* data, Proc* parent);



/* Small heap block object */
struct Block {
    void* p;   /* 0x00 */
    void* end; /* 0x04 */
    void* v8;  /* 0x08 */
    u8 owns;   /* 0x0C */
    u8 pad[3];
    void* vt;  /* 0x10 */
};

extern u8 lbl_80380940[];
void gameHeapFree(void* p);
void fn_80079210(void* p);

static inline void blockDtor(Block* b) {
    if (b != 0) {
        b->vt = lbl_80380940;
        if (b->owns != 0) {
            gameHeapFree(b->p);
            b->p = 0;
            b->owns = 0;
        }
    }
}
Block* memRegionAltDtor(Block* b, int del);

Block* memRegionExtDtor(Block* b, int del);

void* memRegionBegin(Block* b);

Block* memRegionDtor(Block* b, int del);

void* memRegionEnd(Block* b);

int memRegionSize(Block* b);

void* memRegionExtGetWord08(Block* b);


void* heapAllocAligned(int size, int align);
void heapFreeAligned(void* p);
void* inputBufferAlloc(int size);

int inputBufferFree(void* p);


extern int lbl_804CB5BC;
void controllerReset(u8* o, int v);

void controllerSetKind(u8* o, int v);

void controllerSetLastKind(u8* o, int v);

int controllerKind(u8* o);

void inputGlobalFlagsSet(int m);

void inputGlobalFlagsClear(int m);

int inputGlobalFlagsTest(int m);


}

#pragma use_lmw_stmw off
/* ---- from rJ_800799AC/wip/fn_80079D90.cpp ---- */
extern "C" {


void cardOpenAndStartRead(Proc* p) {
    if (checkError(p)) {
        return;
    }
    lbl_803CD8E0.result = cardFileFindAndOpen(lbl_803CD8E0.fd, lbl_80362390 + 8, lbl_803CD8E0.cmdBlock);
    switch (lbl_803CD8E0.result) {
    case -4:
        nodeDestroy(p);
        break;
    default:
        lbl_803CD8E0.dirOpen = 1;
        lbl_803CD8E0.busy = 1;
        lbl_803CD8E0.result = fn_802F531C(lbl_803CD8E0.cmdBlock, lbl_803CD8E0.data, 0x26000, 0, cardOpDone);
        if (lbl_803CD8E0.result < 0) {
            procScriptGotoState(p, 0x63);
            lbl_803CD8E0.busy = 0;
        }
        break;
    }
}
}
