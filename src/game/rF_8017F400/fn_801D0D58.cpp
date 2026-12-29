/* fn_801D0D58 (round 22, agent r22b): exact.
 * Event script VM: call a script function. Drops the callee's argument count
 * (fn+0xD, s8) from the stack as its locals base, reserves its local count (fn+0x12),
 * pushes the caller's pc, fn, globalsTop and locals, enters the function
 * (pc = fn+4 code pointer), sets globalsTop to lbl_804CB6A8 + the script's global index
 * (fn+8 -> +0x20, u16) and zeroes the non-argument locals.
 * Built with tools/equiv/mkself.py from rR_80175E5C/fn_801D0EC0.cpp (the interpreter that
 * calls it) and the fragment in rR_80175E5C/wip/fn_801D0EC0.cpp. The pushes must go
 * through an inline (`*vm->sp++ = v`), and the loop start must read the field as s8.
 */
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
FE10_PROTO void fn_800C3584(p32arg);
FE10_PROTO u8* fn_80076F54(p32arg);
#else
void fn_800C3584(int);
u8* fn_80076F54(int);
#endif
void fn_801D20D4(VM*, u8*);
void fn_801D2378(VM*);
void fn_801D0D58(VM*, u8*);

static inline int StrEq(const char* a, const char* b) {
    while (*a || *b) {
        if (*a++ != *b++) return 0;
    }
    return *a == *b;
}



#define BIN(expr) { int b = Pop(); int a = Pop(); Push(expr); continue; }

void fn_801D0EC0(VM* vm);


#if TARGET_PC
FE10_PROTO void * fn_800C3558(void);
FE10_PROTO void fn_800C3560(p32arg);
#else
int fn_800C3558();
void fn_800C3560(int);
#endif

typedef long long NW;   /* register-wide on every host: `long` has 32 bits on Win64 */
static inline NW NARG(int a) { return a ? (NW)fe10_p32((u32)a) : 0; }  /* low 32 bits = the int */
extern "C" int fe10_watch_on;
extern "C" void fe10_watch_check(const void* script, const void* fn);
#define CALLN(T, args) { int r = (int)((NW (*) T)fe10_p32(F(fn, u32, 4))) args; if (fe10_watch_on) fe10_watch_check(0, fe10_p32(F(fn, u32, 4))); int* s = vm->sp; *s = r; vm->sp = s + 1; break; }

void fn_801D20D4(VM* vm, u8* fn);

void fn_801D0C20(VM* vm);

int fn_801D0C88(VM* vm, const char* name);


}

/* ---- from build/tmp/r22b/fr_q5.cpp ---- */
extern "C" {
extern "C" {
static inline void push_(VM* vm, int v) { *vm->sp++ = v; }
#define PU(v) push_(vm, v)
void fe10_scripts_event_begin(const void* header); /* port/mods: an event (trigger kind != 0) starts */
void fn_801D0D58(VM* vm, u8* fn) {
    if (vm->pc == NULL && F(fn, u8, 0xC) != 0) fe10_scripts_event_begin(fn); /* top-level entry */
    int n = F(fn, s16, 0x12);
    int* args = vm->sp - (s8)F(fn, u8, 0xD);
    vm->sp = args + n;
    PU((int)vm->pc);
    PU((int)vm->fn);
    PU(vm->globalsTop);
    PU((int)vm->locals);
    vm->pc = FPTR(fn, 4);
    vm->fn = fn;
    vm->globalsTop = PI(lbl_804CB6A8 + F(FPTR(fn, 8), u16, 0x20));
    vm->locals = args;
    int i;
    for (i = F(fn, s8, 0xD); i < F(fn, s16, 0x12); i++) vm->locals[i] = 0;
}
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
FE10_PROTO void fn_800C3584(p32arg);
FE10_PROTO u8* fn_80076F54(p32arg);
#else
void fn_800C3584(int);
u8* fn_80076F54(int);
#endif
void fn_801D20D4(VM*, u8*);
void fn_801D2378(VM*);
void fn_801D0D58(VM*, u8*);

static inline int StrEq(const char* a, const char* b) {
    while (*a || *b) {
        if (*a++ != *b++) return 0;
    }
    return *a == *b;
}



#define BIN(expr) { int b = Pop(); int a = Pop(); Push(expr); continue; }

void fn_801D0EC0(VM* vm);


#if TARGET_PC
FE10_PROTO void * fn_800C3558(void);
FE10_PROTO void fn_800C3560(p32arg);
#else
int fn_800C3558();
void fn_800C3560(int);
#endif

#define CALLN(T, args) { int r = ((int (*) T)F(fn, void*, 4)) args; int* s = vm->sp; *s = r; vm->sp = s + 1; break; }

void fn_801D20D4(VM* vm, u8* fn);

void fn_801D0C20(VM* vm);

int fn_801D0C88(VM* vm, const char* name);


}

/* ---- from build/tmp/r22b/fr_q5.cpp ---- */
extern "C" {
extern "C" {
static inline void push_(VM* vm, int v) { *vm->sp++ = v; }
#define PU(v) push_(vm, v)
void fn_801D0D58(VM* vm, u8* fn) {
    int n = F(fn, s16, 0x12);
    int* args = vm->sp - (s8)F(fn, u8, 0xD);
    vm->sp = args + n;
    PU((int)vm->pc);
    PU((int)vm->fn);
    PU(vm->globalsTop);
    PU((int)vm->locals);
    vm->pc = F(fn, u8*, 4);
    vm->fn = fn;
    vm->globalsTop = (int)(lbl_804CB6A8 + F(F(fn, u8*, 8), u16, 0x20));
    vm->locals = args;
    int i;
    for (i = F(fn, s8, 0xD); i < F(fn, s16, 0x12); i++) vm->locals[i] = 0;
}
}
}
#endif
