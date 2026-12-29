#include "game/names.h"
/* The event script bytecode interpreter. */
#include "game/rR_80175E5C/types.h"

#if TARGET_PC
struct VM {
    FE10_P32(int) stackBase;
    int s04;
    FE10_P32(u8) fn;
    FE10_P32(u8) pc;
    int globalsTop;
    FE10_P32(int) locals;
    FE10_P32(int) sp;
    s8 halt;
    s8 argc;
    u8 s1E;
    s8 s1F;

};
#else
struct VM {
    int* stackBase;
    int s04;
    u8* fn;
    u8* pc;
    int globalsTop;
    int* locals;
    int* sp;
    s8 halt;
    s8 argc;
    u8 s1E;
    s8 s1F;

};
#endif

#if TARGET_PC
#define Push(v) (*vm->sp++ = (v))
#define Pop() (*--vm->sp)
#define Fetch8() ((s8)*vm->pc++)
static inline int Fetch16_(VM* vm) {
    int v = (s8)*vm->pc++ << 8;
    v += *vm->pc++;
    return v;
}
#define Fetch16() Fetch16_(vm)
static inline int Fetch32_(VM* vm) {
    u32 v = *vm->pc++ << 24;
    v += *vm->pc++ << 16;
    v += *vm->pc++ << 8;
    v += *vm->pc++;
    return v;
}
#if TARGET_PC
#define F(p, t, o) (*(fe10_field_t<t>*)((u8*)(p) + (o)))   /* pointer fields: 32-bit slots */
#else
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#endif
/* Host (P4): the VM keeps the Wii model: stack slots, globals and locals are 32-bit ints, and
   ints that hold addresses are window addresses. IP/PI convert, FPTR reads a 32-bit pointer
   field (CmbCmd/CmbFile are Wii layout), natives get 64-bit arguments (NARG). */
#define FPTR(p, o) ((u8*)fe10_p32(*(u32*)((u8*)(p) + (o))))
#define IP(T, x) ((T)fe10_p32((u32)(x)))
#define PI(p) ((int)fe10_c32((const void*)(p)))
#define STRBASE F(FPTR(vm->fn, 8), int, 0x24)

extern "C" {
extern int* lbl_804CB6A8;
#if TARGET_PC
void fe10_scripts_event_end(const void* header, int result); /* port/mods: a top-level script function returned */
FE10_PROTO void scriptVmSetStatus(p32arg);
#else
void scriptVmSetStatus(int);
#endif
#if TARGET_PC
FE10_PROTO u8* residentSymbolFind(p32arg);
#else
u8* residentSymbolFind(int);
#endif
void scriptVmCallNative(VM*, u8*);
void scriptVmNopHandler(VM*);
void scriptVmPushFrame(VM*, u8*);

static inline int StrEq(const char* a, const char* b) {
    while (*a || *b) {
        if (*a++ != *b++) return 0;
    }
    return *a == *b;
}



#define BIN(expr) { int b = Pop(); int a = Pop(); Push(expr); continue; }
void scriptVmRun(VM* vm) {
    vm->halt = 0;
    scriptVmSetStatus(0);
    while (vm->halt == 0) {
        int ret;
        switch (*vm->pc++) {
        case 1:
            Push(vm->locals[Fetch8()]);
            continue;
        case 2:
            Push(vm->locals[Fetch16()]);
            continue;
        case 3: {
            int i = Pop();
            int k = Fetch8();
            Push(vm->locals[k + i]);
            continue;
        }
        case 4: {
            int k = Fetch16();
            int i = Pop();
            Push(vm->locals[k + i]);
            continue;
        }
        case 5: {
            int i = Pop();
            Push((IP(int*, vm->locals[Fetch8()]))[i]);
            continue;
        }
        case 6: {
            int i = Pop();
            Push((IP(int*, vm->locals[Fetch16()]))[i]);
            continue;
        }
        case 7:
            Push(PI(&vm->locals[Fetch8()]));
            continue;
        case 8:
            Push(PI(&vm->locals[Fetch16()]));
            continue;
        case 9: {
            int i = Pop();
            Push(PI((&vm->locals[Fetch8()] + i)));
            continue;
        }
        case 10: {
            int i = Pop();
            Push(PI((&vm->locals[Fetch16()] + i)));
            continue;
        }
        case 0xB: {
            int i = Pop();
            Push(PI(&(IP(int*, vm->locals[Fetch8()]))[i]));
            continue;
        }
        case 0xC: {
            int i = Pop();
            Push(PI(&(IP(int*, vm->locals[Fetch16()]))[i]));
            continue;
        }
        case 0xD:
            { int k = Fetch8(); Push(lbl_804CB6A8[k]); }
            continue;
        case 0xE:
            Push(lbl_804CB6A8[Fetch16()]);
            continue;
        case 0xF: {
            int i = Pop();
            int k = Fetch8();
            Push(lbl_804CB6A8[k + i]);
            continue;
        }
        case 0x10: {
            int k = Fetch16();
            int i = Pop();
            Push(lbl_804CB6A8[k + i]);
            continue;
        }
        case 0x11: {
            int i = Pop();
            int k = Fetch8();
            Push((IP(int*, lbl_804CB6A8[k]))[i]);
            continue;
        }
        case 0x12: {
            int i = Pop();
            Push((IP(int*, lbl_804CB6A8[Fetch16()]))[i]);
            continue;
        }
        case 0x13:
            { int k = Fetch8(); Push(PI(&lbl_804CB6A8[k])); }
            continue;
        case 0x14:
            Push(PI(&lbl_804CB6A8[Fetch16()]));
            continue;
        case 0x15: {
            int i = Pop();
            int k = Fetch8();
            Push(PI((&lbl_804CB6A8[k] + i)));
            continue;
        }
        case 0x16: {
            int i = Pop();
            Push(PI((&lbl_804CB6A8[Fetch16()] + i)));
            continue;
        }
        case 0x17: {
            int i = Pop();
            int k = Fetch8();
            Push(PI(&(IP(int*, lbl_804CB6A8[k]))[i]));
            continue;
        }
        case 0x18: {
            int i = Pop();
            Push(PI(&(IP(int*, lbl_804CB6A8[Fetch16()]))[i]));
            continue;
        }
        case 0x19:
            Push(Fetch8());
            continue;
        case 0x1A:
            Push(Fetch16());
            continue;
        case 0x1B: {
            Push(Fetch32_(vm));
            continue;
        }
        case 0x1C:
            { int k = Fetch8(); Push(STRBASE + k); }
            continue;
        case 0x1D:
            Push(STRBASE + Fetch16());
            continue;
        case 0x1E: {
            int v = Fetch32_(vm);
            Push(STRBASE + v);
            continue;
        }
        case 0x1F: {
            int* s = vm->sp;
            Push(*IP(int*, s[-1]));
            continue;
        }
        case 0x44: {
            int v = vm->sp[-1];
            *vm->sp++ = v;
            continue;
        }
        case 0x20:
            vm->sp--;
            continue;
        case 0x21: {
            int v = Pop();
            *IP(int*, Pop()) = v;
            Push(v);
            continue;
        }
        case 0x47: {
            int v = Pop();
            *IP(int*, Pop()) = v;
            continue;
        }
        case 0x22: BIN(a + b)
        case 0x23: BIN(a - b)
        case 0x24: BIN(a * b)
        case 0x25: BIN(a / b)
        case 0x26: BIN(a % b)
        case 0x27: {
            int a = Pop();
            Push(-a);
            continue;
        }
        case 0x28: {
            int a = Pop();
            Push(~a);
            continue;
        }
        case 0x29: {
            int a = Pop();
            Push(!a);
            continue;
        }
        case 0x2A: BIN(a | b)
        case 0x2B: BIN(b & a)
        case 0x2C: BIN(b ^ a)
        case 0x2D: BIN(a << b)
        case 0x2E: BIN(a >> b)
        case 0x42:
            {
                int v = *IP(int*, *(vm->sp - 1));
                vm->sp--;
                *IP(int*, *vm->sp) = v + 1;
            }
            continue;
        case 0x43:
            {
                int v = *IP(int*, *(vm->sp - 1));
                vm->sp--;
                *IP(int*, *vm->sp) = v - 1;
            }
            continue;
        case 0x2F: BIN(a == b)
        case 0x30: BIN(a != b)
        case 0x31: BIN(a < b)
        case 0x32: BIN(a <= b)
        case 0x33: BIN(a > b)
        case 0x34: BIN(a >= b)
        case 0x35: {
            char* b = IP(char*, Pop());
            char* a = IP(char*, Pop());
            Push(StrEq(a, b));
            continue;
        }
        case 0x36: {
            char* b = IP(char*, Pop());
            char* a = IP(char*, Pop());
            Push(!StrEq(a, b));
            continue;
        }
        case 0x37: {
            int i = Fetch8();
            if (i < 0) i = ((i & 0x7F) << 8) + *vm->pc++;
            scriptVmPushFrame(vm, IP(u8*, ((u32*)IP(u8*, F(FPTR(vm->fn, 8), u32, 0x28)))[i]));
            continue;
        }
        case 0x38: {
            u8* e = residentSymbolFind(STRBASE + Fetch16());
            int n = (s8)*vm->pc++;
            if (e == NULL) {
                vm->sp -= n;
                Push(0);
                scriptVmSetStatus(0);
            } else if (F(e, int, 8) == 0) {
                scriptVmCallNative(vm, e);
            } else {
                scriptVmPushFrame(vm, e);
            }
            continue;
        }
        case 0x39:
            ret = Pop();
        common: {
            u8* done = vm->fn; /* the returning function's header (port/mods event end) */
            int n = F(vm->fn, s16, 0x12) * 4;
            vm->sp = (int*)((u8*)vm->locals + n) + 3;
            vm->locals = IP(int*, *vm->sp--);
            vm->globalsTop = *vm->sp--;
            vm->fn = IP(u8*, *vm->sp--);
            vm->pc = IP(u8*, *vm->sp);
            vm->sp = (int*)((u8*)vm->sp - n);
            Push(ret);
            if (vm->pc != NULL) continue;
            fe10_scripts_event_end(done, ret);
            return;
        }
        case 0x45:
            ret = 0;
            goto common;
        case 0x46:
            ret = 1;
            goto common;
        case 0x3A: {
            int k = Fetch16();
            vm->pc = (u8*)vm->pc + (k - 2);
            continue;
        }
        case 0x3B:
            if (Pop() == 0) {
                vm->pc += 2;
            } else {
                int k = Fetch16();
                vm->pc = (u8*)vm->pc + (k - 2);
            }
            continue;
        case 0x3C:
            if (Pop() == 0) {
                vm->pc += 2;
            } else {
                Push(1);
                int k = Fetch16();
                vm->pc = (u8*)vm->pc + (k - 2);
            }
            continue;
        case 0x3D:
            if (Pop() != 0) {
                vm->pc += 2;
            } else {
                int k = Fetch16();
                vm->pc = (u8*)vm->pc + (k - 2);
            }
            continue;
        case 0x3E:
            if (Pop() != 0) {
                vm->pc += 2;
            } else {
                Push(0);
                int k = Fetch16();
                vm->pc = (u8*)vm->pc + (k - 2);
            }
            continue;
        case 0x3F:
            vm->halt = 1;
            continue;
        case 0x40:
            vm->pc += 4;
            continue;
        case 0x41: {
            int n = Fetch8();
            vm->sp -= n;
            continue;
        }
        default:
            scriptVmNopHandler(vm);
            continue;
        }
    }
    if (vm->halt) {
        Push(0);
        scriptVmSetStatus(6);
    }
}

#if TARGET_PC
FE10_PROTO p32ret scriptVmGetCurrent(void);
#else
int scriptVmGetCurrent();
#endif
#if TARGET_PC
FE10_PROTO void scriptVmSetCurrent(p32arg);
#else
void scriptVmSetCurrent(int);
#endif

typedef long long NW;   /* register-wide on every host: `long` has 32 bits on Win64 */
static inline NW NARG(int a) { return a ? (NW)fe10_p32((u32)a) : 0; }  /* low 32 bits = the int */
void fe10_trace_vm(void* f, int argc, const int* a);
extern "C" int fe10_watch_on;
extern "C" void fe10_watch_check(const void* script, const void* fn);
extern "C" int fe10_scripts_cmb_call(unsigned word, int argc, const void* vm, const int* args); /* port/mods (lot E2) */
/* The commands that a campaign adds, whose function word is 0xFE11xxxx (port/editor/campaign_shop.cpp). */
extern "C" { int (*fe10_campaign_command)(unsigned word, const int* args) = 0; }
#define CALLN(T, args) { int r = (int)((NW (*) T)fe10_p32(F(fn, u32, 4))) args; if (fe10_watch_on) fe10_watch_check(0, fe10_p32(F(fn, u32, 4))); int* s = vm->sp; *s = r; vm->sp = s + 1; break; }
void scriptVmCallNative(VM* vm, u8* fn) {
    int saved = scriptVmGetCurrent();
    scriptVmSetCurrent(PI(vm));
    vm->s1E = 1;
    vm->s1F = 0;
    vm->sp -= (s8)F(fn, u8, 0xD);
    int* a = vm->sp;
    /* port/mods (lot E2): a mod's host builtin; its function word is a sentinel handle
       0xFE10xxxx (fe_events_cmb_logic.hpp), not a function address */
    if ((F(fn, u32, 4) & 0xFFFF0000u) == 0xFE100000u) {
        int r = fe10_scripts_cmb_call(F(fn, u32, 4), (s8)F(fn, u8, 0xD), vm, a);
        int* s = vm->sp; *s = r; vm->sp = s + 1;
    } else if ((F(fn, u32, 4) & 0xFFFF0000u) == 0xFE110000u) {
        int r = fe10_campaign_command ? fe10_campaign_command(F(fn, u32, 4), a) : 0;
        int* s = vm->sp; *s = r; vm->sp = s + 1;
    } else {
    fe10_trace_vm(fe10_p32(F(fn, u32, 4)), (s8)F(fn, u8, 0xD), a);   /* FE10_TRACE_VM=1 */
    switch ((s8)F(fn, u8, 0xD)) {
    case 0: CALLN((), ())
    case 1: CALLN((NW), (NARG(a[0])))
    case 2: CALLN((NW, NW), (NARG(a[0]), NARG(a[1])))
    case 3: CALLN((NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2])))
    case 4: CALLN((NW, NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2]), NARG(a[3])))
    case 5: CALLN((NW, NW, NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2]), NARG(a[3]), NARG(a[4])))
    case 6: CALLN((NW, NW, NW, NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2]), NARG(a[3]), NARG(a[4]), NARG(a[5])))
    case 7: CALLN((NW, NW, NW, NW, NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2]), NARG(a[3]), NARG(a[4]), NARG(a[5]), NARG(a[6])))
    case 8: CALLN((NW, NW, NW, NW, NW, NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2]), NARG(a[3]), NARG(a[4]), NARG(a[5]), NARG(a[6]), NARG(a[7])))
    case 9: CALLN((NW, NW, NW, NW, NW, NW, NW, NW, NW), (NARG(a[0]), NARG(a[1]), NARG(a[2]), NARG(a[3]), NARG(a[4]), NARG(a[5]), NARG(a[6]), NARG(a[7]), NARG(a[8])))
    }
    }
    if (vm->s1F == 0) scriptVmSetCurrent(saved);
}

void scriptVmFrameInit(VM* vm) {
    vm->sp = vm->stackBase;
    vm->globalsTop = 0;
    vm->locals = 0;
    vm->pc = 0;
    vm->fn = 0;
    vm->halt = 0;
    vm->argc = 0;
}

int scriptVmLoadByName(VM* vm, const char* name) {
    scriptVmSetStatus(0);
    u8* e = residentSymbolFind(PI(name));
    if (e == NULL) {
        scriptVmSetStatus(5);
        int n = vm->argc;
        int* s = vm->sp;
        vm->argc = 0;
        vm->sp = s + n;
        return 0;
    }
    vm->argc = 0;
    if (F(e, int, 8) == 0) {
        scriptVmCallNative(vm, e);
        return *--vm->sp;
    }
    scriptVmPushFrame(vm, e);
    scriptVmRun(vm);
    return *--vm->sp;
}

}
#else
#define Push(v) (*vm->sp++ = (v))
#define Pop() (*--vm->sp)
#define Fetch8() ((s8)*vm->pc++)
static inline int Fetch16_(VM* vm) {
    int v = (s8)*vm->pc++ << 8;
    v += *vm->pc++;
    return v;
}
#define Fetch16() Fetch16_(vm)
static inline int Fetch32_(VM* vm) {
    u32 v = *vm->pc++ << 24;
    v += *vm->pc++ << 16;
    v += *vm->pc++ << 8;
    v += *vm->pc++;
    return v;
}
#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#define STRBASE F(F(vm->fn, u8*, 8), int, 0x24)

extern "C" {
extern int* lbl_804CB6A8;
#if TARGET_PC
FE10_PROTO void scriptVmSetStatus(p32arg);
#else
void scriptVmSetStatus(int);
#endif
#if TARGET_PC
FE10_PROTO u8* residentSymbolFind(p32arg);
#else
u8* residentSymbolFind(int);
#endif
void scriptVmCallNative(VM*, u8*);
void scriptVmNopHandler(VM*);
void scriptVmPushFrame(VM*, u8*);

static inline int StrEq(const char* a, const char* b) {
    while (*a || *b) {
        if (*a++ != *b++) return 0;
    }
    return *a == *b;
}



#define BIN(expr) { int b = Pop(); int a = Pop(); Push(expr); continue; }
void scriptVmRun(VM* vm) {
    vm->halt = 0;
    scriptVmSetStatus(0);
    while (vm->halt == 0) {
        int ret;
        switch (*vm->pc++) {
        case 1:
            Push(vm->locals[Fetch8()]);
            continue;
        case 2:
            Push(vm->locals[Fetch16()]);
            continue;
        case 3: {
            int i = Pop();
            int k = Fetch8();
            Push(vm->locals[k + i]);
            continue;
        }
        case 4: {
            int k = Fetch16();
            int i = Pop();
            Push(vm->locals[k + i]);
            continue;
        }
        case 5: {
            int i = Pop();
            Push(((int*)vm->locals[Fetch8()])[i]);
            continue;
        }
        case 6: {
            int i = Pop();
            Push(((int*)vm->locals[Fetch16()])[i]);
            continue;
        }
        case 7:
            Push((int)&vm->locals[Fetch8()]);
            continue;
        case 8:
            Push((int)&vm->locals[Fetch16()]);
            continue;
        case 9: {
            int i = Pop();
            Push((int)(&vm->locals[Fetch8()] + i));
            continue;
        }
        case 10: {
            int i = Pop();
            Push((int)(&vm->locals[Fetch16()] + i));
            continue;
        }
        case 0xB: {
            int i = Pop();
            Push((int)&((int*)vm->locals[Fetch8()])[i]);
            continue;
        }
        case 0xC: {
            int i = Pop();
            Push((int)&((int*)vm->locals[Fetch16()])[i]);
            continue;
        }
        case 0xD:
            { int k = Fetch8(); Push(lbl_804CB6A8[k]); }
            continue;
        case 0xE:
            Push(lbl_804CB6A8[Fetch16()]);
            continue;
        case 0xF: {
            int i = Pop();
            int k = Fetch8();
            Push(lbl_804CB6A8[k + i]);
            continue;
        }
        case 0x10: {
            int k = Fetch16();
            int i = Pop();
            Push(lbl_804CB6A8[k + i]);
            continue;
        }
        case 0x11: {
            int i = Pop();
            int k = Fetch8();
            Push(((int*)lbl_804CB6A8[k])[i]);
            continue;
        }
        case 0x12: {
            int i = Pop();
            Push(((int*)lbl_804CB6A8[Fetch16()])[i]);
            continue;
        }
        case 0x13:
            { int k = Fetch8(); Push((int)&lbl_804CB6A8[k]); }
            continue;
        case 0x14:
            Push((int)&lbl_804CB6A8[Fetch16()]);
            continue;
        case 0x15: {
            int i = Pop();
            int k = Fetch8();
            Push((int)(&lbl_804CB6A8[k] + i));
            continue;
        }
        case 0x16: {
            int i = Pop();
            Push((int)(&lbl_804CB6A8[Fetch16()] + i));
            continue;
        }
        case 0x17: {
            int i = Pop();
            int k = Fetch8();
            Push((int)&((int*)lbl_804CB6A8[k])[i]);
            continue;
        }
        case 0x18: {
            int i = Pop();
            Push((int)&((int*)lbl_804CB6A8[Fetch16()])[i]);
            continue;
        }
        case 0x19:
            Push(Fetch8());
            continue;
        case 0x1A:
            Push(Fetch16());
            continue;
        case 0x1B: {
            Push(Fetch32_(vm));
            continue;
        }
        case 0x1C:
            { int k = Fetch8(); Push(STRBASE + k); }
            continue;
        case 0x1D:
            Push(STRBASE + Fetch16());
            continue;
        case 0x1E: {
            int v = Fetch32_(vm);
            Push(STRBASE + v);
            continue;
        }
        case 0x1F: {
            int* s = vm->sp;
            Push(*(int*)s[-1]);
            continue;
        }
        case 0x44: {
            int v = vm->sp[-1];
            *vm->sp++ = v;
            continue;
        }
        case 0x20:
            vm->sp--;
            continue;
        case 0x21: {
            int v = Pop();
            *(int*)Pop() = v;
            Push(v);
            continue;
        }
        case 0x47: {
            int v = Pop();
            *(int*)Pop() = v;
            continue;
        }
        case 0x22: BIN(a + b)
        case 0x23: BIN(a - b)
        case 0x24: BIN(a * b)
        case 0x25: BIN(a / b)
        case 0x26: BIN(a % b)
        case 0x27: {
            int a = Pop();
            Push(-a);
            continue;
        }
        case 0x28: {
            int a = Pop();
            Push(~a);
            continue;
        }
        case 0x29: {
            int a = Pop();
            Push(!a);
            continue;
        }
        case 0x2A: BIN(a | b)
        case 0x2B: BIN(b & a)
        case 0x2C: BIN(b ^ a)
        case 0x2D: BIN(a << b)
        case 0x2E: BIN(a >> b)
        case 0x42:
            {
                int v = *(int*)*(vm->sp - 1);
                vm->sp--;
                *(int*)*vm->sp = v + 1;
            }
            continue;
        case 0x43:
            {
                int v = *(int*)*(vm->sp - 1);
                vm->sp--;
                *(int*)*vm->sp = v - 1;
            }
            continue;
        case 0x2F: BIN(a == b)
        case 0x30: BIN(a != b)
        case 0x31: BIN(a < b)
        case 0x32: BIN(a <= b)
        case 0x33: BIN(a > b)
        case 0x34: BIN(a >= b)
        case 0x35: {
            char* b = (char*)Pop();
            char* a = (char*)Pop();
            Push(StrEq(a, b));
            continue;
        }
        case 0x36: {
            char* b = (char*)Pop();
            char* a = (char*)Pop();
            Push(!StrEq(a, b));
            continue;
        }
        case 0x37: {
            int i = Fetch8();
            if (i < 0) i = ((i & 0x7F) << 8) + *vm->pc++;
            scriptVmPushFrame(vm, ((u8**)F(F(vm->fn, u8*, 8), int, 0x28))[i]);
            continue;
        }
        case 0x38: {
            u8* e = residentSymbolFind(STRBASE + Fetch16());
            int n = (s8)*vm->pc++;
            if (e == NULL) {
                vm->sp -= n;
                Push(0);
                scriptVmSetStatus(0);
            } else if (F(e, int, 8) == 0) {
                scriptVmCallNative(vm, e);
            } else {
                scriptVmPushFrame(vm, e);
            }
            continue;
        }
        case 0x39:
            ret = Pop();
        common: {
            int n = F(vm->fn, s16, 0x12) * 4;
            vm->sp = (int*)((u8*)vm->locals + n) + 3;
            vm->locals = (int*)*vm->sp--;
            vm->globalsTop = *vm->sp--;
            vm->fn = (u8*)*vm->sp--;
            vm->pc = (u8*)*vm->sp;
            vm->sp = (int*)((u8*)vm->sp - n);
            Push(ret);
            if (vm->pc != NULL) continue;
            return;
        }
        case 0x45:
            ret = 0;
            goto common;
        case 0x46:
            ret = 1;
            goto common;
        case 0x3A: {
            int k = Fetch16();
            vm->pc = (u8*)(k + (int)vm->pc - 2);
            continue;
        }
        case 0x3B:
            if (Pop() == 0) {
                vm->pc += 2;
            } else {
                int k = Fetch16();
                vm->pc = (u8*)(k + (int)vm->pc - 2);
            }
            continue;
        case 0x3C:
            if (Pop() == 0) {
                vm->pc += 2;
            } else {
                Push(1);
                int k = Fetch16();
                vm->pc = (u8*)(k + (int)vm->pc - 2);
            }
            continue;
        case 0x3D:
            if (Pop() != 0) {
                vm->pc += 2;
            } else {
                int k = Fetch16();
                vm->pc = (u8*)(k + (int)vm->pc - 2);
            }
            continue;
        case 0x3E:
            if (Pop() != 0) {
                vm->pc += 2;
            } else {
                Push(0);
                int k = Fetch16();
                vm->pc = (u8*)(k + (int)vm->pc - 2);
            }
            continue;
        case 0x3F:
            vm->halt = 1;
            continue;
        case 0x40:
            vm->pc += 4;
            continue;
        case 0x41: {
            int n = Fetch8();
            vm->sp -= n;
            continue;
        }
        default:
            scriptVmNopHandler(vm);
            continue;
        }
    }
    if (vm->halt) {
        Push(0);
        scriptVmSetStatus(6);
    }
}

#if TARGET_PC
FE10_PROTO p32ret scriptVmGetCurrent(void);
#else
int scriptVmGetCurrent();
#endif
#if TARGET_PC
FE10_PROTO void scriptVmSetCurrent(p32arg);
#else
void scriptVmSetCurrent(int);
#endif

#define CALLN(T, args) { int r = ((int (*) T)F(fn, void*, 4)) args; int* s = vm->sp; *s = r; vm->sp = s + 1; break; }
void scriptVmCallNative(VM* vm, u8* fn) {
    int saved = scriptVmGetCurrent();
    scriptVmSetCurrent((int)vm);
    vm->s1E = 1;
    vm->s1F = 0;
    vm->sp -= (s8)F(fn, u8, 0xD);
    int* a = vm->sp;
    switch ((s8)F(fn, u8, 0xD)) {
    case 0: CALLN((), ())
    case 1: CALLN((int), (a[0]))
    case 2: CALLN((int, int), (a[0], a[1]))
    case 3: CALLN((int, int, int), (a[0], a[1], a[2]))
    case 4: CALLN((int, int, int, int), (a[0], a[1], a[2], a[3]))
    case 5: CALLN((int, int, int, int, int), (a[0], a[1], a[2], a[3], a[4]))
    case 6: CALLN((int, int, int, int, int, int), (a[0], a[1], a[2], a[3], a[4], a[5]))
    case 7: CALLN((int, int, int, int, int, int, int), (a[0], a[1], a[2], a[3], a[4], a[5], a[6]))
    case 8: CALLN((int, int, int, int, int, int, int, int), (a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]))
    case 9: CALLN((int, int, int, int, int, int, int, int, int), (a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]))
    }
    if (vm->s1F == 0) scriptVmSetCurrent(saved);
}

void scriptVmFrameInit(VM* vm) {
    vm->sp = vm->stackBase;
    vm->globalsTop = 0;
    vm->locals = 0;
    vm->pc = 0;
    vm->fn = 0;
    vm->halt = 0;
    vm->argc = 0;
}

int scriptVmLoadByName(VM* vm, const char* name) {
    scriptVmSetStatus(0);
    u8* e = residentSymbolFind((int)name);
    if (e == NULL) {
        scriptVmSetStatus(5);
        int n = vm->argc;
        int* s = vm->sp;
        vm->argc = 0;
        vm->sp = s + n;
        return 0;
    }
    vm->argc = 0;
    if (F(e, int, 8) == 0) {
        scriptVmCallNative(vm, e);
        return *--vm->sp;
    }
    scriptVmPushFrame(vm, e);
    scriptVmRun(vm);
    return *--vm->sp;
}

}
#endif
