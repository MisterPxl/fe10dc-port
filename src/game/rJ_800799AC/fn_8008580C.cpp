#include "game/names.h"
/* Process system: tree walks and the script interpreter. */
#include "game/rJ_800799AC/proc.h"

extern "C" {

extern u8 lbl_803E4E88[0x20];
extern Proc lbl_803D9A58[0x100];
extern void** lbl_803E4EA8[8];
Proc* procMatchIfOwner(Proc* p, Proc* parent);
Proc* procCreate(void* script, Proc* parent);

#pragma use_lmw_stmw on
/* Proc_FindChildOfClass */
Proc* procFindChildByOwner(void* script, Proc* parent) {
    int i;
    Proc* p;
    ProcLock* lock = (ProcLock*)lbl_803E4E88;
    Proc* result = 0;
    lock->lock();
    p = lbl_803D9A58;
    for (i = 0; i < 0x100; i++, p++) {
        if (p->script == script && (result = procMatchIfOwner(p, parent)) != 0) {
            break;
        }
    }
    lock->unlock();
    return result;
}

#pragma push
#pragma inline_depth(3)
/* Proc_WalkSiblings */
void nodeTreeTraverse(Proc* p, ProcFunc f) {
    if (p->prev != 0) {
        nodeTreeTraverse(p->prev, f);
    }
    f(p);
    if (p->child != 0) {
        nodeTreeTraverse(p->child, f);
    }
}
#pragma pop
#pragma use_lmw_stmw off

/* Proc_GetIndex */
u8 nodeTableIndexOf(Proc* p) {
    return p - lbl_803D9A58;
}

Proc* nodeTableAt(int i) {
    return &lbl_803D9A58[i];
}

#if TARGET_PC   /* the script command that ran last, for the crash report (os_min.cpp) */
extern const void* fe10_last_cmd;
extern u32 fe10_last_cmd_word;
#endif
/* RunProcessScript */
void nodeRunOpcodes(Proc* p) {
    typedef int (*Cmd)(Proc*);
    void*** t;
    if (p->script == 0) {
        return;
    }
    if (p->lockCnt != 0) {
        return;
    }
    if (p->pause != 0) {
        return;
    }
    if (p->loop != 0) {
        return;
    }
    t = lbl_803E4EA8;
    do {
        u32 w = *p->cur;
#if TARGET_PC
        fe10_last_cmd = t[(w >> 8) & 7][w & 0xFF], fe10_last_cmd_word = w;
#endif
        if (((Cmd)t[(w >> 8) & 7][w & 0xFF])(p) == 0) {
            return;
        }
    } while (p->script != 0 && p->lockCnt == 0 && p->pause == 0);
}

/* Script commands. Every command returns nonzero to keep interpreting. */
int nodeReadByteTo2a(Proc* p) {
    p->mark = (u16)(*p->cur++ >> 16);
    return 1;
}

int nodeOpSetGroup(Proc* p) {
    p->layer = (u16)(*p->cur++ >> 16);
    return 1;
}

int nodeOpSetName(Proc* p) {
#if TARGET_PC
    p->name = (const char*)fe10_p32(p->cur[1]);
#else
    p->name = (const char*)p->cur[1];
#endif
    p->cur += 2;
    return 1;
}

int nodeOpSetDestroyHook(Proc* p) {
#if TARGET_PC
    p->onEnd = (ProcFunc)fe10_p32(p->cur[1]);
#else
    p->onEnd = (ProcFunc)p->cur[1];
#endif
    p->cur += 2;
    return 1;
}

int nodeOpSetLateUpdate(Proc* p) {
#if TARGET_PC
    p->onIdle = (ProcFunc)fe10_p32(p->cur[1]);
#else
    p->onIdle = (ProcFunc)p->cur[1];
#endif
    p->cur += 2;
    return 1;
}

int nodeOpDeferWhileParentBusy(Proc* p) {
    p->flags |= PROC_SYNC;
    p->cur++;
    return 1;
}

int nodeOpNop(Proc* p) {
    p->cur++;
    return 1;
}

void nodeWaitTick(Proc* p) {
}

int nodeOpWaitFrames(Proc* p) {
    int t = (s16)(*p->cur++ >> 16);
    if (t == 0) {
        return 0;
    }
    p->sleep = t;
    p->loop = nodeWaitTick;
    return 0;
}

int nodeOpBlockUntilUnblocked(Proc* p) {
    p->loop = nodeWaitTick;
    p->cur++;
    return 0;
}


/* Goto: jumps to label, same search as procScriptGotoState */
static inline void gotoLabel(Proc* p, int label) {
    u32 w;
    u32* c = p->script;
    while ((w = *c) != 0) {
        if ((w & 0xFFF) == 1 && (s16)(w >> 16) == label) {
            p->cur = c;
            p->loop = 0;
            return;
        }
        c = (u32*)((u8*)c + ((w >> 10) & 0x3C));
    }
}

int nodeOpGotoLabel(Proc* p) {
    gotoLabel(p, (*p->cur >> 16) & 0xFF);
    return 1;
}

int nodeOpWaitThenGotoLabel(Proc* p) {
    int label = (*p->cur >> 16) & 0xFF;
    if (p->sleep >= 0) {
        if (--p->sleep == 0) {
            u32* c = p->script;
            u32 w;
            while ((w = *c) != 0) {
                if ((w & 0xFFF) == 1 && (s16)(w >> 16) == label) {
                    p->cur = c;
                    p->loop = 0;
                    goto end;
                }
                c = (u32*)((u8*)c + ((w >> 10) & 0x3C));
            }
        }
    }
end:
    return 1;
}

int nodeOpJumpScript(Proc* p) {
#if TARGET_PC
    p->script = (u32*)fe10_p32(p->cur[1]);
#else
    p->script = (u32*)p->cur[1];
#endif
    p->cur = p->script;
    p->loop = 0;
    return 1;
}

#if TARGET_PC
extern "C" void fe10_proc_null_call(const void* p, const void* script, const void* cur);
extern "C" int fe10_hc_level;
extern "C" const void* fe10_hc_script;
extern "C" const void* fe10_hc_fn;
extern "C" void fe10_heapcheck(int frame);   /* gx_aurora.cpp: reports, then the call faults */
#endif
typedef int (*CmdFn)(Proc*);
typedef int (*CmdFn1)(Proc*, int);
typedef int (*CmdFn2)(Proc*, int, int);

int nodeOpCallOnce(Proc* p) {
#if TARGET_PC
    CmdFn f = (CmdFn)fe10_p32(p->cur[1]);
    if (f == 0) fe10_proc_null_call(p, (const void*)p->script, (const void*)p->cur);
    if (fe10_hc_level >= 2) {
        p->cur += 2;
        f(p);
        fe10_hc_script = (const void*)p->script;
        fe10_hc_fn = (const void*)f;
        fe10_heapcheck(-4);
        return 1;
    }
#else
    CmdFn f = (CmdFn)p->cur[1];
#endif
    p->cur += 2;
    f(p);
    return 1;
}

int nodeOpGotoLabelIf(Proc* p) {
#if TARGET_PC
    if (((CmdFn)fe10_p32(p->cur[1]))(p) != 0)
#else
    if (((CmdFn)p->cur[1])(p) != 0)
#endif
    {
        gotoLabel(p, (*p->cur >> 16) & 0xFF);
    } else {
        p->cur += 2;
    }
    return 1;
}

int nodeOpGotoLabelUnless(Proc* p) {
#if TARGET_PC
    if (((CmdFn)fe10_p32(p->cur[1]))(p) == 0)
#else
    if (((CmdFn)p->cur[1])(p) == 0)
#endif
    {
        gotoLabel(p, (*p->cur >> 16) & 0xFF);
    } else {
        p->cur += 2;
    }
    return 1;
}

int nodeOpCallSelf(Proc* p) {
#if TARGET_PC
    CmdFn f = (CmdFn)fe10_p32(p->cur[1]);
#else
    CmdFn f = (CmdFn)p->cur[1];
#endif
    p->cur += 2;
    return f(p);
}

int nodeOpCallYieldIf(Proc* p) {
#if TARGET_PC
    CmdFn f = (CmdFn)fe10_p32(p->cur[1]);
#else
    CmdFn f = (CmdFn)p->cur[1];
#endif
    p->cur += 2;
    return f(p) == 0;
}

int nodeOpWaitWhile(Proc* p) {
#if TARGET_PC
    if (((CmdFn)fe10_p32(p->cur[1]))(p) != 0)
#else
    if (((CmdFn)p->cur[1])(p) != 0)
#endif
    {
        return 0;
    }
    p->cur += 2;
    return 1;
}

int nodeOpWaitUntil(Proc* p) {
#if TARGET_PC
    if (((CmdFn)fe10_p32(p->cur[1]))(p) == 0)
#else
    if (((CmdFn)p->cur[1])(p) == 0)
#endif
    {
        return 0;
    }
    p->cur += 2;
    return 1;
}

int nodeOpCallHalf(Proc* p) {
    u32* c = p->cur;
    int a = (s16)(c[0] >> 16);
#if TARGET_PC   /* code handle -> host function */
    CmdFn1 f = (CmdFn1)fe10_p32(c[1]);
#else
    CmdFn1 f = (CmdFn1)c[1];
#endif
    p->cur += 2;
    return f(p, a);
}

int nodeOpCallSplitWord(Proc* p) {
    u32 v = p->cur[2];
    p->cur += 3;
#if TARGET_PC
    return ((CmdFn2)fe10_p32(v))(p, (s16)v, (s16)(v >> 16));
#else
    return ((CmdFn2)v)(p, (s16)v, (s16)(v >> 16));
#endif
}

int nodeOpCallPtr(Proc* p) {
    u32* c = p->cur;
    int a = c[2];
#if TARGET_PC   /* code handle -> host function */
    CmdFn1 f = (CmdFn1)fe10_p32(c[1]);
#else
    CmdFn1 f = (CmdFn1)c[1];
#endif
    p->cur += 3;
    return f(p, a);
}

int nodeOpCallPtrHalf(Proc* p) {
    u32* c = p->cur;
    int b = (s16)(c[0] >> 16);
    int a = c[2];
#if TARGET_PC   /* code handle -> host function */
    CmdFn2 f = (CmdFn2)fe10_p32(c[1]);
#else
    CmdFn2 f = (CmdFn2)c[1];
#endif
    p->cur += 3;
    return f(p, a, b);
}

int nodeOpSetUpdate(Proc* p) {
#if TARGET_PC
    p->loop = (ProcFunc)fe10_p32(p->cur[1]);
#else
    p->loop = (ProcFunc)p->cur[1];
#endif
    p->cur += 2;
    return 0;
}

int nodeOpSetTimer(Proc* p) {
    p->sleep = (u16)(*p->cur++ >> 16);
    return 1;
}

int nodeOpSpawnChild(Proc* p) {
#if TARGET_PC
    procCreate((void*)fe10_p32(p->cur[1]), p);
#else
    procCreate((void*)p->cur[1], p);
#endif
    p->cur += 2;
    return 1;
}

int nodeOpSpawnActiveChild(Proc* p) {
#if TARGET_PC
    Proc* q = procCreate((void*)fe10_p32(p->cur[1]), p);
#else
    Proc* q = procCreate((void*)p->cur[1], p);
#endif
    if (q->script != 0) {
        q->flags |= PROC_BLOCKING;
        q->parent->lockCnt++;
    }
    p->cur += 2;
    return 0;
}

int nodeOpSpawnWithPriority(Proc* p) {
#if TARGET_PC
    procCreate((void*)fe10_p32(p->cur[1]), (Proc*)(s16)(*p->cur >> 16));
#else
    procCreate((void*)p->cur[1], (Proc*)(s16)(*p->cur >> 16));
#endif
    p->cur += 2;
    return 1;
}

static inline Proc* findClass(void* script) {
    Proc* result = 0;
    ProcLock* lock = (ProcLock*)lbl_803E4E88;
    Proc* q;
    int i;
    lock->lock();
    q = lbl_803D9A58;
    for (i = 0; i < 0x100; i++, q++) {
        if (q->script == script) {
            result = q;
            break;
        }
    }
    lock->unlock();
    return result;
}

/* Wait while any instance exists */
int nodeOpWaitScriptGone(Proc* p) {
#if TARGET_PC
    if (findClass((void*)fe10_p32(p->cur[1])) != 0)
#else
    if (findClass((void*)p->cur[1]) != 0)
#endif
    {
        return 0;
    }
    p->cur += 2;
    return 1;
}

int nodeOpUnblockAllOfScript(Proc* p) {
#if TARGET_PC
    void* script = (void*)fe10_p32(p->cur[1]);
#else
    void* script = (void*)p->cur[1];
#endif
    int i;
    Proc* q = lbl_803D9A58;
    for (i = 0; i < 0x100; i++, q++) {
        if (q->script == script) {
            q->loop = 0;
        }
    }
    p->cur += 2;
    return 1;
}

int nodeOpReturnZero(Proc* p) {
    return 0;
}

int nodeOpReleaseParent(Proc* p) {
    if (p->flags & PROC_BLOCKING) {
        p->flags &= ~PROC_BLOCKING;
        p->parent->lockCnt--;
    }
    p->cur++;
    return 1;
}

static inline Proc* findName(const char* name) {
    Proc* q = lbl_803D9A58;
    int i;
    for (i = 0; i < 0x100; i++, q++) {
        if (q->script != 0) {
            const char* s1 = q->name;
            const char* s2 = name;
            int r;
            while (*s1 | *s2) {
                if (*s1 != *s2) {
                    r = *s1 - *s2;
                    goto done;
                }
                s1++;
                s2++;
            }
            r = 0;
        done:
            if (r == 0) {
                return q;
            }
        }
    }
    return 0;
}

int nodeOpWaitNamedGone(Proc* p) {
#if TARGET_PC
    if (findName((const char*)fe10_p32(p->cur[1])) != 0)
#else
    if (findName((const char*)p->cur[1]) != 0)
#endif
    {
        return 0;
    }
    p->cur += 2;
    return 1;
}

int nodeOpUnblockNamed(Proc* p) {
#if TARGET_PC
    Proc* q = findName((const char*)fe10_p32(p->cur[1]));
#else
    Proc* q = findName((const char*)p->cur[1]);
#endif
    if (q != 0) {
        q->loop = 0;
    }
    p->cur += 2;
    return 1;
}

int nodeOpMarkExpendable(Proc* p) {
    p->flags |= PROC_KILLABLE;
    p->cur++;
    return 1;
}

int nodeOpWaitMilliseconds(Proc* p) {
    int t = (s16)(*p->cur++ >> 16);
    if (t == 0) {
        return 0;
    }
    p->sleep = t / (1000.0f / 60.0f);
    p->loop = nodeWaitTick;
    return 0;
}

void scriptTableSlotSet(int i, void** table) {
    lbl_803E4EA8[i] = table;
}

void procChildCountInc(Proc* p) {
    p->lockCnt++;
}

void procChildCountDec(Proc* p) {
    p->lockCnt--;
}

u8 procHoldCountGet(Proc* p) {
    return p->pause;
}

void procHoldCountInc(Proc* p) {
    p->pause++;
}

void procHoldCountDec(Proc* p) {
    p->pause--;
}

#pragma use_lmw_stmw on
Proc* nodeTableFirstResultForScript(void* script, Proc* (*f)(Proc*, void*), void* arg) {
    Proc* result = 0;
    ProcLock* lock = (ProcLock*)lbl_803E4E88;
    Proc* q;
    int i;
    lock->lock();
    q = lbl_803D9A58;
    for (i = 0; i < 0x100; i++, q++) {
        if (q->script == script && (result = f(q, arg)) != 0) {
            break;
        }
    }
    lock->unlock();
    return result;
}
#pragma use_lmw_stmw off

}
