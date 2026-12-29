#include "game/names.h"
#include "game/rS_8023FD30/types.h"

/* Save-file worker thread starters. One thread (sThread) and one arg block are shared; each
   starter fills the arg, creates the thread on a job function, starts a waiting proc when
   given a parent, then resumes the thread. The statics reproduce the pooled base. */
struct JobArg {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
    s32 d;
    s32 e;
    s32 f;
};

#if TARGET_PC
/* host: the pooled objects themselves (other files wait on lbl_8042A470 and read lbl_80427820) */
extern "C" u8 lbl_80427810[];
extern "C" u8 lbl_8042A470[];
#define sHeader (lbl_80427810)
#define sData0 (lbl_80427810 + 0x10)
#define sData1 (lbl_80427810 + 0x1BF0)
#define sThread (lbl_8042A470)
#define sStack (lbl_8042A470 + 0x318)
#define sArg (*(JobArg*)(lbl_8042A470 + 0x4318))
#else
static u8 sHeader[0x10];         /* +0x0000 lbl_80427810 */
static u8 sData0[0x1BE0];        /* +0x0010 lbl_80427820 */
static u8 sData1[0x1070];        /* +0x1BF0 lbl_80429400 */
static u8 sThread[0x318];        /* +0x2C60 lbl_8042A470 */
static u8 sStack[0x4000];        /* +0x2F78 */
static JobArg sArg;              /* +0x6F78 */
#endif

void rS_saveKeep(void** p) {
    p[0] = sHeader;
    p[1] = sData0;
    p[2] = sData1;
}

extern "C" {

extern char lbl_803910F0[];
void fn_8031FC48(void*, void*, void*, void*, s32, s32, s32);
void fn_803202B0(void*);
void spriteCreateActive(void*, void*);

#define JOB_DECL(name) void name(void*);

JOB_DECL(saveJobCheckFree)
JOB_DECL(saveJobVerifyBannerEntry)
JOB_DECL(saveJobFormat)
JOB_DECL(saveJobEraseAll)
JOB_DECL(saveJobLoadSystemFile)
JOB_DECL(saveJobWriteSlot)
JOB_DECL(saveJobLoadSlotA)
JOB_DECL(saveJobWriteSlotA)
JOB_DECL(saveJobEraseSlotA)
JOB_DECL(saveJobCopySlotA)
JOB_DECL(saveJobReadSlotHeaderA)
JOB_DECL(saveJobLoadSuspend)
JOB_DECL(saveJobWriteSuspend)
JOB_DECL(saveJobEraseSuspend)
JOB_DECL(saveJobReadSuspendHeader)
JOB_DECL(saveJobCheckSystemFile)

#define JOB_RUN(job) \
    fn_8031FC48(sThread, job, &sArg, sStack + 0x4000, 0x4000, 0x18, 1); \
    if (parent != 0) { \
        spriteCreateActive(lbl_803910F0, parent); \
    } \
    fn_803202B0(sThread);

void saveStartCheckFree(s32 a, void* parent) {
    *(s32*)&sArg = a;
    JOB_RUN(saveJobCheckFree)
}

void saveStartVerifyBanner(void* parent) { JOB_RUN(saveJobVerifyBannerEntry) }
void saveStartFormat(void* parent) { JOB_RUN(saveJobFormat) }
void saveStartEraseAll(void* parent) { JOB_RUN(saveJobEraseAll) }
void saveStartLoadSystemFile(void* parent) { JOB_RUN(saveJobLoadSystemFile) }

void saveStartWriteSlot(u8 a, u8 c, s32 d, void* parent) {
    sArg.a = a;
    sArg.c = c;
    sArg.d = d;
    JOB_RUN(saveJobWriteSlot)
}

#define JOB_A(addr, job) \
    void fn_##addr(u8 a, void* parent) { \
        sArg.a = a; \
        JOB_RUN(job) \
    }

JOB_A(8024B764, fn_802488B8)
JOB_A(8024B7E8, fn_80248CCC)
JOB_A(8024B86C, fn_802493B4)

void saveStartCopySlotA(u8 a, u8 b, void* parent) {
    sArg.a = a;
    sArg.b = b;
    JOB_RUN(saveJobCopySlotA)
}

void saveStartReadSlotHeaderA(u8 a, s32 e, void* parent) {
    sArg.a = a;
    sArg.e = e;
    JOB_RUN(saveJobReadSlotHeaderA)
}

JOB_A(8024BA00, fn_80249FF4)
JOB_A(8024BA84, fn_8024A410)
JOB_A(8024BB08, fn_8024AB04)

void saveStartReadSuspendHeader(u8 a, s32 e, void* parent) {
    sArg.a = a;
    sArg.e = e;
    JOB_RUN(saveJobReadSuspendHeader)
}

void saveStartCheckSystemFile(void* parent) { JOB_RUN(saveJobCheckSystemFile) }

}
