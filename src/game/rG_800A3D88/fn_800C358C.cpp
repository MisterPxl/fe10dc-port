#include "game/names.h"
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
#if TARGET_PC
FE10_PROTO int fileTableIsReady(const char*);
#else
void fileTableIsReady(const char*);
#endif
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
#if TARGET_PC
void fe10_scripts_cmb_table(void); /* port/mods (lot E2): the mods' .cmb host builtins */
#endif

BOOL scriptPoolsCreate(u32 a, int b) {
    lbl_804CB6A4 = a;
    lbl_804CB6B8 = 0;
    lbl_804CB6A0 = NULL;
    lbl_804CB6A6 = 0;
    lbl_804CB6A8 = heapAllocAligned(a * 4, 0x40);
    if (lbl_804CB6A8 == NULL) {
        lbl_804CB6B8 = 4;
        return 0;
    }
    lbl_804CB6AC = b;
    lbl_804CB6AE = 0;
    u32 sz = b * 16;
    lbl_804CB6B0 = (CmbCmd*)heapAllocAligned(sz, 0x40);
    wordFill(lbl_804CB6B0, 0, sz);
    if (lbl_804CB6B0 == NULL) {
        lbl_804CB6B8 = 4;
        return 0;
    }
#if TARGET_PC
    fe10_scripts_cmb_table(); /* port/mods (lot E2): mod builtins take the first free slots */
#endif
    return 1;
}

BOOL scriptCmLoadScript(const char* name, int mode) {
    u32 flag = (fileTableGetFlags(name) >> 22) & 1;
    CmbFile* f = fileLoadByName(name, mode);
#if TARGET_PC
    if (0) { /* host: .cmb files are little-endian on disc = native order; the Wii swaps them */
#else
    if (flag == 0) {
#endif
        u8* p = (u8*)f;
        Swap32(p + 0x18);
        Swap32(p + 0x1C);
        Swap16(p + 0x22);
        Swap32(p + 0x24);
        Swap32(p + 0x28);
    }
    lbl_804CB6B8 = 0;
    CmbFile* h = lbl_804CB6A0;
    if (h == NULL) {
        lbl_804CB6A0 = f;
    } else {
        CmbFile* n;
        while ((n = h->next) != NULL) {
            h = n;
        }
        h->next = f;
    }
    scriptTableRegister(f, flag);
    fileTableSetFlags(name, 0x400000);
    return 1;
}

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

void scriptCmWakeupScripts() {
    for (CmbFile* f = lbl_804CB6A0; f != NULL; f = f->next) {
        if (f->magic[0] == 'c' && f->magic[1] == 'm' && f->magic[2] == 'b' && f->magic[3] == 'S') {
            f->magic[3] = ' ';
            for (int i = 0;; i++) {
                CmbCmd* c = f->cmds[i];
                if (c == NULL) {
                    break;
                }
                if (c->name != NULL) {
                    residentSymbolAdd(c->name, c);
                }
            }
        }
    }
}

BOOL scriptCmSleepScript(const char* name) {
    CmbFile* f;
    if (name == NULL || *name == 0) {
        f = lbl_804CB6A0;
        CmbFile* n;
        while ((n = f->next) != NULL) {
            f = n;
        }
        if (f == NULL) {
            return 0;
        }
    } else {
        for (f = lbl_804CB6A0; f != NULL; f = f->next) {
            if (fn_80291188(f->title, name) == 0) {
                goto found;
            }
        }
        return 0;
    }
found:
    f->magic[3] = 'S';
    for (int i = 0;; i++) {
        CmbCmd* c = f->cmds[i];
        if (c == NULL) {
            break;
        }
        if (c->name != NULL) {
            residentSymbolRemove(c->name);
        }
    }
    return 1;
}

CmbCmd* scriptNodeNext(CmbCmd* c) {
    if (c == NULL) {
        return lbl_804CB6A0->cmds[0];
    }
    CmbFile* f = c->file;
    CmbCmd* n = f->cmds[c->m10 + 1];
    if (n != NULL) {
        return n;
    }
    for (f = f->next; f != NULL; f = f->next) {
        if (f->magic[3] != 'S') {
            break;
        }
    }
    if (f == NULL) {
        return NULL;
    }
    return f->cmds[0];
}

static inline const char* CharFile() {
    int w = widescreenFlagGet();
    const char* b = lbl_80365E0C;
    const char* s = b + 0x17;
    if (w != 0) {
        s = b;
    }
    return s;
}

void faceFilePreloadResident() {
    filePreloadByName(CharFile(), 0xC20);
}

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

#if TARGET_PC
void faceResidentFilesLoad(CharTbl* t) {
    /* Host: the character file is IS-container data: big-endian, relocated pointers are
       32-bit big-endian window addresses */
    int* h = residentFileLoadLinkedFlags(CharFile(), 0x20);
    t->n = fe10_ld32(h);
    t->base = fe10_ld32(h + 1);
    for (int i = 0, off = 0; i < t->n; off += 0x30, i++) {
        u8* e = (u8*)fe10_p32(t->base + off);
        residentSymbolAdd((const char*)fe10_p32(fe10_ld32(e)), (CmbCmd*)e);
        if (fe10_ld16(e + 0x20) & 4) {
            residentSymbolAdd((const char*)fe10_p32(fe10_ld32(e + 4)), (CmbCmd*)e);
        }
    }
}
#else
void faceResidentFilesLoad(CharTbl* t) {
    int* h = residentFileLoadLinkedFlags(CharFile(), 0x20);
    t->n = h[0];
    t->base = h[1];
    CharEntry* e;
    int off;
    int i;
    i = 0;
    off = 0;
    for (; i < t->n; off += 0x30, i++) {
        e = (CharEntry*)(t->base + off);
#if TARGET_PC
        residentSymbolAdd(((const char*)fe10_p32(*(u32*)(t->base + off))), (CmbCmd*)e);
#else
        residentSymbolAdd(*(const char**)(t->base + off), (CmbCmd*)e);
#endif
        if (e->flags & 4) {
#if TARGET_PC
            residentSymbolAdd(((const char*)fe10_p32(*(u32*)((u8*)e + 4))), (CmbCmd*)e);
#else
            residentSymbolAdd(*(const char**)((u8*)e + 4), (CmbCmd*)e);
#endif
        }
    }
}
#endif

void faceResidentFilesReload(CharTbl* t) {
    {
        int w = widescreenFlagGet() == 0;
        const char* b = lbl_80365E0C;
        const char* s = b + 0x17;
        if (w) {
            s = b;
        }
        fileEntryReleaseInternal(s);
    }
    int* h = residentFileLoadLinkedFlags(CharFile(), 0x20);
#if TARGET_PC
    t->n = fe10_ld32(h);
    t->base = fe10_ld32(h + 1);
#else
    t->n = h[0];
    t->base = h[1];
#endif
}

#if TARGET_PC
struct PidRec {          /* person record in FE10Data (big-endian file data) */
    u8 pad[0xC];
    FE10_BP32(const char) pid;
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

void facePathForSheet(PidRec* r, char* out) {
    MakePath2(r, out);
}

void faceFilePreloadForKey(PidRec* r, u32 flags) {
    char out[0x40];
    MakePath2(r, out);
    filePreloadByName(out, (u16)(flags & ~0x40) | 0x80);
}

#if TARGET_PC
int faceImageNameBuild(PidRec* r) {
    char out[0x40];
    MakePath2(r, out);
    return fileTableIsReady(out);
}
#else
void faceImageNameBuild(PidRec* r) {
    char out[0x40];
    MakePath2(r, out);
    fileTableIsReady(out);
}
#endif

static inline void* FindFile(const char* name) {
    void* r = residentSymbolFind(name);
    if (r != NULL) {
        return r;
    }
    return residentSymbolFind(lbl_80365E0C + 0x3A);
}

void* faceIdDummy(const char* name) {
    return FindFile(name);
}

extern void* lbl_803E50D0[];

void* faceSlotAt(int i) {
    return lbl_803E50D0[i];
}

BOOL portraitNameIsSpecial(const char* s) {
    return fn_80291480(s, lbl_80365E0C + 0x44) != 0;
}

void* messageTextResolve(void*);

void* portraitNameForKey(const char* name) {
#if TARGET_PC
    return messageTextResolve(fe10_p32(fe10_ld32((u8*)FindFile(name) + 8))); /* face record: big-endian file data */
#else
    return messageTextResolve(*(void**)((u8*)FindFile(name) + 8));
#endif
}

struct Slot {
    u8 pad[0x40];
    u8 id;
    u8 pad41[2];
    s8 m43;
};

void* faceSlotFindById(s8 v) {
    int k = v;
    if (k < 0) {
        return NULL;
    }
    void** t;
    Slot* s;
    int i;
    t = lbl_803E50D0;
    i = 0;
    for (; i < 8; t++, i++) {
        s = (Slot*)*t;
        if (s != NULL && k == s->m43) {
            return lbl_803E50D0[i];
        }
    }
    return NULL;
}

void facesClearSlots() {
    lbl_803E50D0[0] = NULL;
    lbl_803E50D0[1] = NULL;
    lbl_803E50D0[2] = NULL;
    lbl_803E50D0[3] = NULL;
    lbl_803E50D0[4] = NULL;
    lbl_803E50D0[5] = NULL;
    lbl_803E50D0[6] = NULL;
    lbl_803E50D0[7] = NULL;
}

void nodeDestroy(void*);

void faceRelease(Slot* s) {
    if (s != NULL) {
        void** p = &lbl_803E50D0[s->id];
        if (*p != NULL) {
            nodeDestroy(*p);
        }
        *p = NULL;
    }
}

void faceReleaseAlt(Slot* s) {
    if (s != NULL) {
        void** p = &lbl_803E50D0[s->id];
        if (*p != NULL) {
            nodeDestroy(*p);
        }
        *p = NULL;
    }
}

void faceSlotRelease(int i) {
    if (lbl_803E50D0[i] != NULL) {
        nodeDestroy(lbl_803E50D0[i]);
    }
    lbl_803E50D0[i] = NULL;
}

void facesReleaseAll() {
    void* z = NULL;
    void** t = lbl_803E50D0;
    for (int i = 0; i < 8; i++, t++) {
        if (*t != NULL) {
            nodeDestroy(*t);
        }
        *t = z;
    }
}

void fn_803080DC(u32, u32, u32, u32);

void scissorFromPackedRange(void* a, u32 v) {
    fn_803080DC(v >> 16, 0, v & 0xFFFF, 0x1E0);
}

} // extern "C"
