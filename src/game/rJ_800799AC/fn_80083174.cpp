#include "game/names.h"
/* Process system: queries, the per-frame runner and the script interpreter.
 * Functions that inline Proc_End are in fn_80081A90.cpp. */
#include "game/rJ_800799AC/proc.h"

extern "C" {

extern u8 lbl_803E4E88[0x20];
extern Proc* lbl_803E4E60[10];
extern Proc* lbl_803E4A58[];
extern Proc** lbl_804CB5C8;
extern Proc lbl_803D9A58[0x100];
extern void* lbl_803E4EA8[8];
extern const f32 lbl_804CD140;
extern const f64 lbl_804CD148;
void nodeRunOpcodes(Proc* p);
Proc* procCreate(void* script, Proc* parent);

/* Proc_SetBlocking */
void nodeHoldParent(Proc* p) {
    Proc* parent = p->parent;
    if (parent == 0) {
        return;
    }
    p->flags |= PROC_BLOCKING;
    parent->lockCnt++;
}

/* Proc_ClearBlocking */
void nodeReleaseParent(Proc* p) {
    if (!(p->flags & PROC_BLOCKING)) {
        return;
    }
    p->flags &= ~PROC_BLOCKING;
    p->parent->lockCnt--;
}

/* Proc_CountFree */
int nodeUsedCount(void) {
    int n;
    ((ProcLock*)lbl_803E4E88)->lock();
    n = lbl_804CB5C8 - lbl_803E4A58;
    ((ProcLock*)lbl_803E4E88)->unlock();
    return n;
}

#if TARGET_PC
extern "C" int fe10_watch_on;                                          /* gx_aurora.cpp: FE10_WATCH */
extern "C" void fe10_watch_check(const void* script, const void* fn);
#endif
/* Proc_RunTree */
#if TARGET_PC   /* the process callback that ran last, for the crash report (os_min.cpp) */
extern const void* fe10_last_proc;
extern u32 fe10_last_fn;
#define FE10_NOTE_CALL(p, slot) (fe10_last_proc = (p), fe10_last_fn = *(u32*)((u8*)(p) + (slot)))
#endif
void nodeUpdate(Proc* p) {
    if (p->prev != 0) {
        nodeUpdate(p->prev);
    }
    if (p->script == 0) {
        return;
    }
    if (p->pause != 0) {
        return;
    }
    if (p->lockCnt == 0 && (!(p->flags & PROC_SYNC) || p->parent->lockCnt == 0)) {
        for (;;) {
            if (p->loop == 0) {
                nodeRunOpcodes(p);
            }
            if (p->loop != 0) {
                if (p->sleep >= 0) {
                    if (--p->sleep < 0) {
                        p->loop = 0;
                        continue;
                    }
                }
#if TARGET_PC
                FE10_NOTE_CALL(p, 0x10);
#endif
                p->loop(p);
#if TARGET_PC
                if (fe10_watch_on) fe10_watch_check((const void*)p->script, (const void*)p->loop);
#endif
            }
            break;
        }
        if (p->flags & PROC_ENDED) {
            return;
        }
    }
    if (p->onIdle != 0) {
#if TARGET_PC
        FE10_NOTE_CALL(p, 0xC);
#endif
        p->onIdle(p);
#if TARGET_PC
        if (fe10_watch_on) fe10_watch_check((const void*)p->script, (const void*)p->onIdle);
#endif
    }
    if (p->child != 0) {
        nodeUpdate(p->child);
    }
}

/* Proc_RunRoot */
void taskRootUpdate(int tree) {
    if (lbl_803E4E60[tree] != 0) {
        nodeUpdate(lbl_803E4E60[tree]);
    }
}

/* Proc_Break: leave the current repeat function */
void nodeUnblock(Proc* p) {
    p->loop = 0;
}

/* Proc_Find */
Proc* procFindByScript(void* script) {
    Proc* result = 0;
    ProcLock* lock = (ProcLock*)lbl_803E4E88;
    Proc* p;
    int i;
    lock->lock();
    p = lbl_803D9A58;
    for (i = 0; i < 0x100; i++, p++) {
#if TARGET_PC   /* compare 32-bit forms: a script in the host image is reached through its window alias */
        if (p->script.v == fe10_c32((const void*)script)) {
#else
        if (p->script == script) {
#endif
            result = p;
            break;
        }
    }
    lock->unlock();
    return result;
}

/* Proc_Count */
int nodeCountWithScript(void* script) {
    int n = 0;
    ProcLock* lock = (ProcLock*)lbl_803E4E88;
    Proc* p;
    int i;
    lock->lock();
    p = lbl_803D9A58;
    for (i = 0; i < 0x100; i++, p++) {
#if TARGET_PC   /* compare 32-bit forms: a script in the host image is reached through its window alias */
        if (p->script.v == fe10_c32((const void*)script)) {
#else
        if (p->script == script) {
#endif
            n++;
        }
    }
    lock->unlock();
    return n;
}

/* Proc_Goto: jump to label */
void procScriptGotoState(Proc* p, int label) {
    u32 w;
    u32* c = p->script;
#if TARGET_PC
    if (c == 0) return;   /* an ended process, from the end of a timer that knew it (muTackleSpawnWithCallback); the Wii reads 0 at address 0 */
#endif
    while ((w = *c) != 0) {
        if ((w & 0xFFF) == 1 && (s16)(w >> 16) == label) {
            p->cur = c;
            p->loop = 0;
            return;
        }
        c = (u32*)((u8*)c + ((w >> 10) & 0x3C));
    }
}

void nodeSetDestroyHook(Proc* p, ProcFunc f) {
    p->onEnd = f;
}

void nodeSetFrameHook(Proc* p, ProcFunc f) {
    p->onIdle = f;
}

/* Proc_ForEach */
void nodeTableForEachLive(ProcFunc f) {
    Proc* p = lbl_803D9A58;
    int i = 0;
    do {
        if (p->script != 0) {
            f(p);
        }
        i++;
        p++;
    } while (i < 0x100);
}

/* Proc_ForEachOfClass */
void nodeTableForEachWithDescriptor(void* script, ProcFunc f) {
    Proc* p = lbl_803D9A58;
    int i = 0;
    do {
#if TARGET_PC   /* compare 32-bit forms: a script in the host image is reached through its window alias */
        if (p->script.v == fe10_c32((const void*)script)) {
#else
        if (p->script == script) {
#endif
            f(p);
        }
        i++;
        p++;
    } while (i < 0x100);
}

/* Proc_BreakAllOfClass */
void nodeTableUnblockByScript(void* script) {
    Proc* p = lbl_803D9A58;
    int i;
    for (i = 0; i < 0x100; i++, p++) {
#if TARGET_PC   /* compare 32-bit forms: a script in the host image is reached through its window alias */
        if (p->script.v == fe10_c32((const void*)script)) {
#else
        if (p->script == script) {
#endif
            p->loop = 0;
        }
    }
}


static inline int nameCmp(const char* s1, const char* s2) {
    while (*s1 | *s2) {
        if (*s1 != *s2) {
            return *s1 - *s2;
        }
        s1++;
        s2++;
    }
    return 0;
}

/* Proc_FindByName */
Proc* nodeTableFindByName(const char* name) {
    Proc* p = lbl_803D9A58;
    int i;
    for (i = 0; i < 0x100; i++, p++) {
        if (p->script != 0 && nameCmp(p->name, name) == 0) {
            return p;
        }
    }
    return 0;
}

Proc* procMatchIfOwner(Proc* p, Proc* parent) {
    if (p->parent == parent) {
        return p;
    }
    return 0;
}

}
