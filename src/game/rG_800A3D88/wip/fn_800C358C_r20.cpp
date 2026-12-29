#include "game/names.h"
/* Round 20 draft, NOT at a counted level (check_regs.py: other): scriptTableRegister. Self-contained, complete source. Instruction count ours 125 orig 126. What differs: one unreachable b missing (see NOTES round 18). */
#include "game/rG_800A3D88/types.h"

// Script bytecode (.cmb) container and script command table. A .cmb file holds a
// header with a table of command records; numbers are big-endian on disk except
// for files with the byte-swapped flag.

#pragma auto_inline off

extern "C" {

#if TARGET_PC
struct CmbCmd {
    FE10_P32(const char) name;
    FE10_P32(const char) name2;
    FE10_P32(struct CmbFile) file;
    s8 mc;
    u8 md;
    s8 me;
    u8 pad_f;
    s16 m10;
    u16 m12;
    u16 args[1];
};
#else
struct CmbCmd {
    const char* name;
    const char* name2;
    struct CmbFile* file;
    s8 mc;
    u8 md;
    s8 me;
    u8 pad_f;
    s16 m10;
    u16 m12;
    u16 args[1];
};
#endif

#if TARGET_PC
struct CmbFile {
    char magic[4];
    char title[0x18];
    FE10_P32(CmbFile) next;
    u16 m20;
    u16 m22;
    u32 m24;
    FE10_P32(FE10_P32(CmbCmd)) cmds;  /* table of 32-bit command offsets (relocated) */
};
#else
struct CmbFile {
    char magic[4];
    char title[0x18];
    CmbFile* next;
    u16 m20;
    u16 m22;
    u32 m24;
    CmbCmd** cmds;
};
#endif

extern CmbFile* lbl_804CB6A0;
extern u16 lbl_804CB6A4;
extern u16 lbl_804CB6A6;
extern void* lbl_804CB6A8;
extern s16 lbl_804CB6AC;
extern s16 lbl_804CB6AE;
extern CmbCmd* lbl_804CB6B0;
extern u32 lbl_804CB6B8;
extern char lbl_80365E0C[];

void residentSymbolAdd(const char*, CmbCmd*);
void residentSymbolRemove(const char*);
void* heapAllocAligned(u32, int);
void wordFill(void*, int, u32);
u32 fileTableGetFlags(const char*);
CmbFile* fileLoadByName(const char*, int);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
void fileTableSetFlags(const char*, u32);
int fn_80291188(const char*, const char*);
int widescreenFlagGet();
void filePreloadByName(const char*, int);
int* residentFileLoadLinkedFlags(const char*, int);
void fileEntryReleaseInternal(const char*);
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
void fileTableIsReady(const char*);
void* residentSymbolFind(const char*);
#if TARGET_PC
FE10_PROTO char * fn_80291480(const char*, const char*);
#else
int fn_80291480(const char*, const char*);
#endif

static inline void Swap32(void* v) {
    u8* p = (u8*)v;
    u8 a, b, c;
    c = p[2];
    b = p[1];
    a = p[0];
    p[0] = p[3];
    p[1] = c;
    p[2] = b;
    p[3] = a;
}

static inline void Swap16(void* v) {
    u8* p = (u8*)v;
    u8 a = p[0];
    p[0] = p[1];
    p[1] = a;
}

void scriptTableRegister(CmbFile*, int);
BOOL scriptPoolsCreate(u32 a, int b);

BOOL scriptCmLoadScript(const char* name, int mode);


static inline void UnregCmds(CmbFile* f) {
    for (int i = 0;; i++) {
        CmbCmd* c = f->cmds[i];
        if (c == NULL) {
            break;
        }
        if (c->name != NULL) {
            residentSymbolRemove(c->name);
        }
    }
}
void scriptCmWakeupScripts();

BOOL scriptCmSleepScript(const char* name);

CmbCmd* scriptNodeNext(CmbCmd* c);


static inline const char* CharFile() {
    int w = widescreenFlagGet();
    const char* b = lbl_80365E0C;
    const char* s = b + 0x17;
    if (w != 0) {
        s = b;
    }
    return s;
}
void faceFilePreloadResident();


#if TARGET_PC
struct CharEntry {
    FE10_P32(const char) name;
    u8 pad[0x20 - 4];
    u16 flags;
    u8 pad22[0x30 - 0x22];
};
#else
struct CharEntry {
    const char* name;
    u8 pad[0x20 - 4];
    u16 flags;
    u8 pad22[0x30 - 0x22];
};
#endif

struct CharTbl {
    int n;
    u32 base;
};
void faceResidentFilesLoad(CharTbl* t);

void faceResidentFilesReload(CharTbl* t);


#if TARGET_PC
struct PidRec {
    u8 pad[0xC];
    FE10_P32(const char) pid;
};
#else
struct PidRec {
    u8 pad[0xC];
    const char* pid;
};
#endif

static inline const char* PathFmt() {
    int w = widescreenFlagGet();
    const char* b = lbl_80365E0C;
    const char* s = b + 0x34;
    if (w != 0) {
        s = b + 0x29;
    }
    return s;
}

static inline void MakePath2(PidRec* r, char* out) {
    char tmp[0x40];
    strcpy(tmp, PathFmt());
    fn_80291110(tmp, r->pid);
    strcpy(out, tmp);
}
void facePathForSheet(PidRec* r, char* out);

void faceFilePreloadForKey(PidRec* r, u32 flags);

void faceImageNameBuild(PidRec* r);


static inline void* FindFile(const char* name) {
    void* r = residentSymbolFind(name);
    if (r != NULL) {
        return r;
    }
    return residentSymbolFind(lbl_80365E0C + 0x3A);
}
void* faceIdDummy(const char* name);


extern void* lbl_803E50D0[];
void* faceSlotAt(int i);

BOOL portraitNameIsSpecial(const char* s);


void* messageTextResolve(void*);
void* portraitNameForKey(const char* name);


struct Slot {
    u8 pad[0x40];
    u8 id;
    u8 pad41[2];
    s8 m43;
};
void* faceSlotFindById(s8 v);

void facesClearSlots();


void nodeDestroy(void*);
void faceRelease(Slot* s);

void faceReleaseAlt(Slot* s);

void faceSlotRelease(int i);

void facesReleaseAll();


void fn_803080DC(u32, u32, u32, u32);
void scissorFromPackedRange(void* a, u32 v);


} // extern "C"


#pragma use_lmw_stmw off
/* ---- from rG_800A3D88/wip/fn_800C358C.cpp ---- */
extern "C" {
// 1 word short: original has an unreachable `b end` after the first infinite loop. Everything else matches. Needs Swap32/Swap16 from fn_800C358C.cpp.
#if TARGET_PC
void scriptTableRegister(CmbFile* f, int swapped) {
    /* Host: no byte swapping (the .cmb data is little-endian = native); offsets become 32-bit
       window addresses (fe10_c32 of the file base), the command table holds 32-bit slots */
    u32 base = fe10_c32(f);
    if (swapped) {
        for (int i = 0;; i++) {
            CmbCmd* c = f->cmds[i];
            if (c == NULL) {
                return;
            }
            if (c->name != NULL) {
                residentSymbolAdd(c->name, c);
            }
        }
    }
    if (f->m24 != 0) {
        f->m24 += base;
    }
    if (f->cmds.v != 0) {
        f->cmds.v += base;
    }
    f->m20 = lbl_804CB6A6;
    lbl_804CB6A6 += f->m22;
    if (lbl_804CB6A6 > lbl_804CB6A4) {
        lbl_804CB6B8 = 8;
        return;
    }
    for (int i = 0;; i++) {
        if (f->cmds[i].v == 0) {
            return;
        }
        f->cmds[i].v += base;
        CmbCmd* c = f->cmds[i];
        c->file = f;
        if (c->name.v != 0) {
            c->name.v += base;
            residentSymbolAdd(c->name, c);
        }
        if (c->name2.v != 0) {
            c->name2.v += base;
        }
    }
}
#else
void scriptTableRegister(CmbFile* f, int swapped) {
    if (swapped) {
        for (int i = 0;; i++) {
            CmbCmd* c = f->cmds[i];
            if (c == NULL) {
                return;
            }
            if (c->name != NULL) {
                residentSymbolAdd(c->name, c);
            }
            continue;
            return;
        }
    } else {
        if (f->m24 != 0) {
            f->m24 += (u32)f;
        }
        if (f->cmds != NULL) {
            f->cmds = (CmbCmd**)((u32)f->cmds + (u32)f);
        }
        f->m20 = lbl_804CB6A6;
        lbl_804CB6A6 += f->m22;
        if (lbl_804CB6A6 > lbl_804CB6A4) {
            lbl_804CB6B8 = 8;
            return;
        }
        for (int i = 0;; i++) {
            if (f->cmds[i] == NULL) {
                return;
            }
            Swap32(&f->cmds[i]);
            f->cmds[i] = (CmbCmd*)((u32)f + (u32)f->cmds[i]);
            CmbCmd* c = f->cmds[i];
            Swap32(&c->name);
            Swap32(&c->name2);
            Swap16(&c->m12);
            Swap16(&c->m10);
            if (c->mc != 0) {
                u16* a = c->args;
                for (int j = 0; j < c->me; j++, a++) {
                    Swap16(a);
                }
            }
            c->file = f;
            if (c->name != NULL) {
                c->name += (u32)f;
                residentSymbolAdd(c->name, c);
            }
            if (c->name2 != NULL) {
                c->name2 += (u32)f;
            }
        }
    }
}
#endif
}
