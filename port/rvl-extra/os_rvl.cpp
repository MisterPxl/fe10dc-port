/* os_rvl.cpp: RVL OS for fe10_host (P3, docs/port/P3_BOOT.md 5): threads, scheduler,
 * interrupts, time, alarms, message queues, mutexes, conditions, semaphores; plus VI, SC,
 * cache and reset functions with plausible values.
 *
 * Thread model (PORT_PLAN 4.6): every OS thread is a host thread, but only one of them
 * runs game code at a time: the one that owns the "CPU" (gCpu, a host mutex, plus gCur).
 * The scheduler is the Wii's: the highest-priority ready thread runs (lower number =
 * higher priority), equal priorities do not preempt each other, a thread runs until it
 * blocks or a higher-priority thread becomes ready. Switching = handing gCur to another
 * thread and waiting on one's own condition variable.
 *
 * Interrupts: a host timer thread keeps the alarm list (OSSetAlarm, OSSleepTicks, the VI
 * retrace interrupt at 59.94 Hz). When an alarm is due it sets gPending; the handlers then
 * run on the CPU, either in the running thread at the next "poll point" (any call into
 * this layer: OSRestoreInterrupts/OSEnableInterrupts, OSGetTime/OSGetTick, mutexes,
 * messages, VI calls) while interrupts are enabled, or by the timer thread itself when the
 * CPU is idle (every thread blocked). OSDisableInterrupts only suppresses delivery (there
 * is no other CPU). A thread that spins without calling into the OS never sees interrupts;
 * the game's loops all call OS/VI functions.
 *
 * Wii objects (OSThread 0x318, OSMutex 0x18, OSMessageQueue 0x20, OSAlarm 0x30, ...) live
 * in game memory with the Wii size; the host keeps its state in side tables keyed by the
 * object address and does not write into them, except the OSThread fields game code may
 * read (state 0x2C8, suspend 0x2CC, priority 0x2D0/0x2D4, native byte order).
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <atomic>
#include <deque>
#include <string>
#include <unordered_map>
#include <vector>

#include "fe10/host.h"
#include "fe10/scripts.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <timeapi.h>
#else
#include <pthread.h>
#include <strings.h>
#include <unistd.h>
#include <dlfcn.h>
#include <signal.h>
#ifdef __APPLE__
#include <mach-o/getsect.h>
#include <mach-o/dyld.h>
#else
#include <ucontext.h>
#endif
#endif

#ifdef FE10_PRELAUNCH
#include "fe10/prelaunch.hpp"
#endif

/* P3 round 2: this layer's code lives in its own section (preemption only interrupts game code) */
#if defined(__APPLE__)
#pragma clang section text="__TEXT,__fe10os"
#elif defined(_WIN32)
#pragma clang section text=".fe10os"
#elif defined(__linux__)
/* a C-identifier section name: the linker defines __start_fe10os / __stop_fe10os */
#pragma clang section text="fe10os"
#endif

#if defined(_WIN32) && defined(__x86_64__)
struct Win64StackCtx {
    void* stackLow;       /* +0x00 */
    void* stackHigh;      /* +0x08 */
    void (*body)(void*);  /* +0x10 */
    void* arg;            /* +0x18 */
    uint64_t savedRsp;    /* +0x20 */
    uint64_t savedBase;   /* +0x28 */
    uint64_t savedLimit;  /* +0x30 */
};
static_assert(offsetof(Win64StackCtx, stackLow)   == 0x00, "Win64StackCtx layout");
static_assert(offsetof(Win64StackCtx, stackHigh)  == 0x08, "Win64StackCtx layout");
static_assert(offsetof(Win64StackCtx, body)       == 0x10, "Win64StackCtx layout");
static_assert(offsetof(Win64StackCtx, arg)        == 0x18, "Win64StackCtx layout");
static_assert(offsetof(Win64StackCtx, savedRsp)   == 0x20, "Win64StackCtx layout");
static_assert(offsetof(Win64StackCtx, savedBase)  == 0x28, "Win64StackCtx layout");
static_assert(offsetof(Win64StackCtx, savedLimit) == 0x30, "Win64StackCtx layout");

extern "C" {
void fe10_win64_run_on_stack(Win64StackCtx* c);
[[noreturn]] void fe10_win64_exit_stack(Win64StackCtx* c);
void fe10_win64_preempt_trampoline(void);
void fe10_win64_preempt_poll(void);
void fe10_game_text_begin(void);
void fe10_game_text_end(void);
void fe10_stubs_text_begin(void);
void fe10_stubs_text_end(void);
}

__asm__(
    ".section .fe10os,\"xr\"\n"
    ".globl fe10_win64_run_on_stack\n"
    "fe10_win64_run_on_stack:\n"
    "    pushq %rbp\n"
    "    pushq %rbx\n"
    "    pushq %rsi\n"
    "    pushq %rdi\n"
    "    pushq %r12\n"
    "    pushq %r13\n"
    "    pushq %r14\n"
    "    pushq %r15\n"
    "    subq  $8, %rsp\n"
    "    movq  %rsp, 0x20(%rcx)\n"
    "    movq  %gs:0x08, %rax\n"
    "    movq  %rax, 0x28(%rcx)\n"
    "    movq  %gs:0x10, %rax\n"
    "    movq  %rax, 0x30(%rcx)\n"
    "    movq  %rcx, %r12\n"
    "    movq  0x00(%r12), %rdx\n"
    "    movq  0x08(%r12), %rax\n"
    "    andq  $-16, %rax\n"
    "    movq  %rax, %gs:0x08\n"
    "    movq  %rdx, %gs:0x10\n"
    "    subq  $64, %rax\n"
    "    movq  %rax, %rsp\n"
    "    movq  0x18(%r12), %rcx\n"
    "    movq  0x10(%r12), %rax\n"
    "    callq *%rax\n"
    "    movq  %r12, %rcx\n"
    ".globl fe10_win64_exit_stack\n"
    "fe10_win64_exit_stack:\n"
    "    movq  0x20(%rcx), %rsp\n"
    "    movq  0x28(%rcx), %rax\n"
    "    movq  %rax, %gs:0x08\n"
    "    movq  0x30(%rcx), %rax\n"
    "    movq  %rax, %gs:0x10\n"
    "    addq  $8, %rsp\n"
    "    popq  %r15\n"
    "    popq  %r14\n"
    "    popq  %r13\n"
    "    popq  %r12\n"
    "    popq  %rdi\n"
    "    popq  %rsi\n"
    "    popq  %rbx\n"
    "    popq  %rbp\n"
    "    retq\n"
    ".globl fe10_win64_preempt_trampoline\n"
    "fe10_win64_preempt_trampoline:\n"
    "    pushfq\n"
    "    pushq %rax\n"
    "    pushq %rcx\n"
    "    pushq %rdx\n"
    "    pushq %r8\n"
    "    pushq %r9\n"
    "    pushq %r10\n"
    "    pushq %r11\n"
    "    pushq %rbp\n"
    "    movq  %rsp, %rbp\n"
    "    andq  $-16, %rsp\n"
    "    subq  $128, %rsp\n"
    "    movdqa %xmm0, 32(%rsp)\n"
    "    movdqa %xmm1, 48(%rsp)\n"
    "    movdqa %xmm2, 64(%rsp)\n"
    "    movdqa %xmm3, 80(%rsp)\n"
    "    movdqa %xmm4, 96(%rsp)\n"
    "    movdqa %xmm5, 112(%rsp)\n"
    "    callq fe10_win64_preempt_poll\n"
    "    movdqa 32(%rsp), %xmm0\n"
    "    movdqa 48(%rsp), %xmm1\n"
    "    movdqa 64(%rsp), %xmm2\n"
    "    movdqa 80(%rsp), %xmm3\n"
    "    movdqa 96(%rsp), %xmm4\n"
    "    movdqa 112(%rsp), %xmm5\n"
    "    movq  %rbp, %rsp\n"
    "    popq  %rbp\n"
    "    popq  %r11\n"
    "    popq  %r10\n"
    "    popq  %r9\n"
    "    popq  %r8\n"
    "    popq  %rdx\n"
    "    popq  %rcx\n"
    "    popq  %rax\n"
    "    popfq\n"
    "    retq\n"
    ".text\n"
);
#endif

namespace {

/* ---------------- platform sync / time primitives ---------------- */
#ifdef _WIN32
using OsMutex = SRWLOCK;
using OsCond = CONDITION_VARIABLE;
using OsThread = HANDLE;
#define OS_MUTEX_INIT SRWLOCK_INIT
#define OS_COND_INIT CONDITION_VARIABLE_INIT
inline void osMutexLock(OsMutex* m) { AcquireSRWLockExclusive(m); }
inline void osMutexUnlock(OsMutex* m) { ReleaseSRWLockExclusive(m); }
inline bool osMutexTryLock(OsMutex* m) { return TryAcquireSRWLockExclusive(m) != 0; }
inline void osCondInit(OsCond* c) { InitializeConditionVariable(c); }
inline void osCondSignal(OsCond* c) { WakeConditionVariable(c); }
inline void osCondWait(OsCond* c, OsMutex* m) { SleepConditionVariableSRW(c, m, INFINITE, 0); }
inline void osCondTimedWaitNs(OsCond* c, OsMutex* m, uint64_t ns) {
    DWORD ms = (DWORD)(ns / 1000000ull);
    if (ms == 0 && ns >= 500000ull) ms = 1;
    if (ms == 0) {
        ReleaseSRWLockExclusive(m);
        SwitchToThread();
        AcquireSRWLockExclusive(m);
    } else {
        SleepConditionVariableSRW(c, m, ms, 0);
    }
}
inline void osSleepUs(unsigned us) {
    DWORD ms = (us + 999u) / 1000u;
    if (ms == 0) SwitchToThread();
    else Sleep(ms);
}
#else
using OsMutex = pthread_mutex_t;
using OsCond = pthread_cond_t;
using OsThread = pthread_t;
#define OS_MUTEX_INIT PTHREAD_MUTEX_INITIALIZER
#define OS_COND_INIT PTHREAD_COND_INITIALIZER
inline void osMutexLock(OsMutex* m) { pthread_mutex_lock(m); }
inline void osMutexUnlock(OsMutex* m) { pthread_mutex_unlock(m); }
inline bool osMutexTryLock(OsMutex* m) { return pthread_mutex_trylock(m) == 0; }
inline void osCondInit(OsCond* c) { pthread_cond_init(c, NULL); }
inline void osCondSignal(OsCond* c) { pthread_cond_signal(c); }
inline void osCondWait(OsCond* c, OsMutex* m) { pthread_cond_wait(c, m); }
inline void osCondTimedWaitNs(OsCond* c, OsMutex* m, uint64_t ns) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    uint64_t t = (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec + ns;
    ts.tv_sec = (time_t)(t / 1000000000ull);
    ts.tv_nsec = (long)(t % 1000000000ull);
    pthread_cond_timedwait(c, m, &ts);
}
inline void osSleepUs(unsigned us) { usleep(us); }
#endif

/* ---------------- time ---------------- */
const uint64_t kTimerHz = 243000000 / 4;   /* OS_TIMER_CLOCK: bus clock / 4 */
uint64_t sTimeBase;                          /* OSTime at host start (ticks since 2000-01-01) */
uint64_t monoNs() {
#ifdef _WIN32
    static LARGE_INTEGER freq = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (uint64_t)((unsigned __int128)(uint64_t)c.QuadPart * 1000000000ull / (uint64_t)freq.QuadPart);
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
#endif
}
uint64_t sMono0;
/* FE10_SPEED=N (testing): the console clock runs N times faster than the host clock (retrace,
   alarms, OSGetTime), so the game advances N frames per 1/60 s while the host keeps up */
uint64_t speed() {
    static uint64_t s = [] { const char* e = getenv("FE10_SPEED"); int v = e ? atoi(e) : 1; return (uint64_t)(v > 0 ? v : 1); }();
    return s;
}
/* Turbo (mod menu, input.cpp fe10_os_set_turbo): the console clock can run faster than the host
   clock at run time. The clock is piecewise linear: since host time sMono0 + gSeg.mono it runs
   gSeg.rate (x1000) times faster, starting from tick gSeg.tick. A change starts a new segment,
   so OSGetTime stays monotonic. Seqlock: readers retry while a writer is busy. */
struct ClockSeg { uint64_t mono, tick, rate; };
ClockSeg gSeg{0, 0, 1000};
std::atomic<uint32_t> gSegSeq{0};
ClockSeg clockSeg() {
    for (;;) {
        uint32_t a = gSegSeq.load(std::memory_order_acquire);
        if (a & 1) continue;
        ClockSeg s = gSeg;
        std::atomic_thread_fence(std::memory_order_acquire);
        if (gSegSeq.load(std::memory_order_relaxed) == a) return s;
    }
}
/* Fast forward (FE10_FAST=1, the turbo setting "Max", fe10_os_set_fast; docs/port/P4_GFX.md
   "Fast forward"): while every game thread is blocked (CPU idle, typically everyone waits for
   the next VI retrace) or only the idle function spins, and no interrupt is pending, the
   console clock moves straight to the next alarm instead of waiting for it. Game code itself still sees time pass at the
   normal rate while it runs, and every retrace is delivered on its own, so the game behaves as
   at normal speed (frame-keyed FE10_AUTOPRESS / FE10_SHOT hit the same frames) and simply runs
   as fast as the host can compute and draw the frames. gSkip = ticks the clock has jumped. */
std::atomic<int> gFast{0};
std::atomic<uint64_t> gSkip{0};
std::atomic<uint64_t> gSkipCount{0};
uint64_t ticksAt(const ClockSeg& s, uint64_t mono) {
    uint64_t dt = mono - sMono0 - s.mono;
    return sTimeBase + s.tick + gSkip.load(std::memory_order_acquire) +
           (uint64_t)((unsigned __int128)dt * speed() * s.rate * 243 / 4000000);
}
uint64_t ticksNow() { ClockSeg s = clockSeg(); return ticksAt(s, monoNs()); }
uint64_t ticksToNs(int64_t t) { return t <= 0 ? 0 : (uint64_t)t * 4000000 / 243 / speed() / clockSeg().rate; }

/* ---------------- threads ---------------- */
enum { ST_READY = 1, ST_RUNNING = 2, ST_WAITING = 4, ST_MORIBUND = 8 };

struct HQueue;
struct HThread {
    void* wii;                 /* OSThread* */
    int prio, basePrio;
    int state;
    int suspend;
    uint64_t seq;              /* FIFO order among equal priorities */
    OsCond cv;
    OsThread host;
    bool started;
    void* (*fn)(void*);
    void* arg;
    void* val;
    bool detached;
    bool exited = false;      /* host thread called pthread_exit / exited custom stack */
    bool recycled = false;    /* its window stack went to a newer thread */
    bool cancelled = false;   /* OSCancelThread by another thread: waitCpu ends the host thread */
    bool inPoke = false;      /* inside preemptHandler (signal context) */
    HQueue* waitq;
    void* stack;
    size_t stackSize;
    const char* name;
    bool intr = true;          /* saved interrupt-enable state (MSR[EE] of the context) */
#if defined(_WIN32) && defined(__x86_64__)
    Win64StackCtx winCtx{};
#endif
};
struct HQueue { std::vector<HThread*> t; };

OsMutex gCpu = OS_MUTEX_INIT;
HThread* gCur;                         /* owner of the CPU (NULL: idle) */
std::vector<HThread*> gThreads;
std::unordered_map<uintptr_t, HThread*> gByWii;
uint64_t gSeq;
int gSchedDisabled;
bool gIntrEnabled = true;
bool gInIrq;
std::atomic<int> gPending;
thread_local HThread* tSelf;
OsCond gIdleCv = OS_COND_INIT;

template <class T> T& side(std::unordered_map<uintptr_t, T*>& m, const void* key) {
    T*& p = m[(uintptr_t)fe10_wptr(key)];
    if (!p) p = new T();
    return *p;
}

void mirror(HThread* t) {
    /* the OSThread fields game code may look at (native byte order) */
    if (!t->wii) return;
    uint8_t* w = (uint8_t*)t->wii;
    uint16_t st = (uint16_t)(t->state == ST_RUNNING ? 2 : t->state);
    memcpy(w + 0x2C8, &st, 2);
    int32_t v = t->suspend;
    memcpy(w + 0x2CC, &v, 4);
    v = t->prio;
    memcpy(w + 0x2D0, &v, 4);
    v = t->basePrio;
    memcpy(w + 0x2D4, &v, 4);
}

HThread* pickReady() {
    HThread* best = NULL;
    for (HThread* t : gThreads)
        if (t->state == ST_READY && t->suspend <= 0 &&
            (!best || t->prio < best->prio || (t->prio == best->prio && t->seq < best->seq)))
            best = t;
    return best;
}

void makeReady(HThread* t) {
    t->state = ST_READY;
    t->seq = ++gSeq;
    mirror(t);
}

#ifdef _WIN32
DWORD WINAPI winThreadEntry(LPVOID p);
#else
void* threadMain(void* p);
#endif
void exitThread(void* val);
std::unordered_map<uintptr_t, HQueue*> gJoin;   /* OSThread* -> OSJoinThread waiters */

/* give the CPU to n (may be NULL: idle). Called with gCpu held. */
OsCond gTimerCv = OS_COND_INIT;   /* wakes the timer thread (timerMain) */
HThread* gIdleThr;   /* the OSSetIdleFunction thread (priority 31) */
void handTo(HThread* n) {
    HThread* old = gCur;
    if (old) old->intr = gIntrEnabled;
    if (old && old->state == ST_RUNNING) makeReady(old);
    gCur = n;
    if (!n) {
        osCondSignal(&gIdleCv);
        return;
    }
    n->state = ST_RUNNING;
    mirror(n);
    /* fast forward: the CPU goes to the spinning idle thread, so wake the timer thread now: it
       pokes the idle thread (preemptIfSpinning -> idleSkip) instead of sleeping until the next
       alarm's real time first (that wait was more than half of a fast frame) */
    if (n == gIdleThr && gFast.load(std::memory_order_relaxed)) osCondSignal(&gTimerCv);
    if (!n->started) {
        n->started = true;
#ifdef _WIN32
        n->host = CreateThread(NULL, 0, winThreadEntry, n, 0, NULL);
        if (!n->host) { fprintf(stderr, "fe10: CreateThread failed (%lu)\n", (unsigned long)GetLastError()); abort(); }
#else
        pthread_attr_t at;
        pthread_attr_init(&at);
        pthread_attr_setstack(&at, n->stack, n->stackSize);
        /* the timer thread's poke waits until the thread is set up (threadMain): the first use of
           tSelf allocates, and preemptHandler using it inside that allocation locked up malloc */
        sigset_t usr2, before;
        sigemptyset(&usr2);
        sigaddset(&usr2, SIGUSR2);
        pthread_sigmask(SIG_BLOCK, &usr2, &before);
        if (pthread_create(&n->host, &at, threadMain, n)) { perror("pthread_create"); abort(); }
        pthread_sigmask(SIG_SETMASK, &before, NULL);
        pthread_attr_destroy(&at);
#endif
    } else {
        osCondSignal(&n->cv);
    }
}

/* wait until this thread owns the CPU again. Called with gCpu held. */
void waitCpu(HThread* self) {
    while (gCur != self) {
        osCondWait(&self->cv, &gCpu);
        /* OSCancelThread: end the host thread, so that its window stack is used again (the movie player
           cancels its three threads after every movie: 12 MB each time, "window full" after about 38).
           Not out of a signal handler: there it stays parked, as before */
        if (self->cancelled && !self->inPoke && gCur != self) {
            self->exited = true;
            osMutexUnlock(&gCpu);
#if defined(_WIN32) && defined(__x86_64__)
            fe10_win64_exit_stack(&self->winCtx);
#else
            pthread_exit(NULL);
#endif
        }
    }
    gIntrEnabled = self->intr;
    self->state = ST_RUNNING;
    mirror(self);
}

/* reschedule point of the running thread (gCpu held, self == the caller) */
void resched() {
    HThread* self = tSelf;
    if (gInIrq || !self) return;          /* interrupt context: the delivery code reschedules */
    if (gSchedDisabled > 0 && self->state == ST_RUNNING) return;
    HThread* n = pickReady();
    if (self->state == ST_RUNNING) {
        if (!n || n->prio >= self->prio) return;
    }
    if (n == self) {                       /* blocked and woken again before switching */
        self->state = ST_RUNNING;
        gCur = self;
        return;
    }
    handTo(n);
    waitCpu(self);
}

void sleepOn(HQueue& q) {
    HThread* self = tSelf;
    self->state = ST_WAITING;
    self->waitq = &q;
    q.t.push_back(self);
    mirror(self);
    resched();
}
void wakeAll(HQueue& q) {
    std::vector<HThread*> v;
    v.swap(q.t);
    for (HThread* t : v) {
        t->waitq = NULL;
        if (t->state == ST_WAITING) makeReady(t);
    }
    if (!v.empty()) resched();
}

/* ---------------- alarms / interrupts ---------------- */
typedef void (*AlarmHandler)(void* alarm, void* context);
struct HAlarm {
    AlarmHandler handler;
    uint64_t fire;       /* OSTime */
    uint64_t period;
    bool armed;
    uint32_t userData;
    uint64_t tag;
};
OsMutex gTimerMx = OS_MUTEX_INIT;
std::unordered_map<uintptr_t, HAlarm*> gAlarms;   /* OSAlarm* -> state (guarded by gTimerMx) */
uint8_t gDummyContext[0x2C8];

void deliver();

/* runs pending interrupt handlers on the CPU (gCpu held); then reschedules */
std::atomic<unsigned> gPollSeq;
/* fast forward, idle thread at a poll point: the game's idle function (taskRootIdleFunction runs the
   background process tree in a loop) only uses up the rest of the frame, so here the clock
   moves on to the next alarm and the handlers run right away (gCpu held, interrupts on) */
void idleSkip() {
    uint64_t next = UINT64_MAX;
    osMutexLock(&gTimerMx);
    for (auto& kv : gAlarms)
        if (kv.second->armed && kv.second->fire < next) next = kv.second->fire;
    osMutexUnlock(&gTimerMx);
    if (next == UINT64_MAX) return;
    uint64_t now = ticksNow();
    if (next > now) {
        gSkip.fetch_add(next - now, std::memory_order_acq_rel);
        gSkipCount++;
    }
    gPending = 1;
}
std::atomic<bool> gIdlePass{true};
void poll();
extern "C" void* lbl_803E4E60[10];   /* rJ process tree roots (host pointers); tree 9 = background */
/* taskRootIdleFunction: one idle-loop pass done. Fast forward with an empty background tree (the pass
   ran nothing): skip right here. Waiting for the timer thread's poke (SIGUSR2) cost ~2 ms of
   each ~2.4 ms fast frame on a loaded Mac (thread wakeups of a few hundred us, pokes landing in
   host code are ignored). With background processes (AI turn decisions) the pokes still decide,
   as before. */
extern "C" void fe10_idle_pass(void) {
    gIdlePass = true;
    if (gFast.load(std::memory_order_relaxed) && !lbl_803E4E60[9] && tSelf && tSelf == gIdleThr) poll();
    /* pending interrupts (posted callbacks: AI DMA blocks of the movie audio, DVD completions)
       run at the next idle pass, as on the Wii, where they preempt the idle loop at once. The
       idle thread spends most of its time in this function (OS layer), where the preemption
       signal (preemptHandler) never polls, so they waited for a signal that happened to land
       in game code (2 ms at best, tens of ms on a loaded Mac). */
    else if (gPending.load(std::memory_order_relaxed) && tSelf && tSelf == gIdleThr) poll();
}
void poll() {
    gPollSeq++;
    /* one skip per pass of the idle loop (fe10_idle_pass): the idle thread also runs real work
       (the background process tree, e.g. the AI's turn decision), whose many mutex polls must
       not each skip a frame (FE10_FAST made every AI decision cost ~2000 frames) */
    if (gFast.load(std::memory_order_relaxed) && tSelf && tSelf == gIdleThr && gIntrEnabled && !gInIrq &&
        !gPending.load() && gIdlePass.exchange(false))
        idleSkip();
    if (gPending.load() && gIntrEnabled && !gInIrq) {
        deliver();
        resched();
    }
}

/* deferred interrupt callbacks (DVD completion etc.: fe10_irq_post) */
OsMutex gPostMx = OS_MUTEX_INIT;
std::vector<std::pair<void (*)(void*), void*>> gPosted;

void deliver() {
    gPending = 0;
    std::vector<std::pair<void (*)(void*), void*>> posted;
    osMutexLock(&gPostMx);
    posted.swap(gPosted);
    osMutexUnlock(&gPostMx);
    uint64_t now = ticksNow();
    std::vector<std::pair<void*, AlarmHandler>> due;
    osMutexLock(&gTimerMx);
    for (auto& kv : gAlarms) {
        HAlarm* a = kv.second;
        if (a->armed && a->fire <= now) {
            due.push_back({(void*)kv.first, a->handler});
            if (a->period) {
                while (a->fire <= now) a->fire += a->period;
            } else {
                a->armed = false;
            }
        }
    }
    osMutexUnlock(&gTimerMx);
    bool en = gIntrEnabled;
    gInIrq = true;
    gIntrEnabled = false;
    for (auto& p : posted) p.first(p.second);
    for (auto& d : due)
        if (d.second) d.second(d.first, gDummyContext);
    gInIrq = false;
    gIntrEnabled = en;
}

/* Preemption (P3 round 2): a game thread that spins without calling into this layer (the
   rT/rJ process-tree thread taskRootIdleFunction runs `for (;;) taskRootUpdate(9);`) would hold the CPU
   forever; on the Wii the next interrupt preempts it. When interrupts are pending and the
   running thread has not polled for 2 ms, the timer thread interrupts it (SIGUSR2 on macOS,
   SuspendThread + GetThreadContext/SetThreadContext trampoline on Win64); the handler
   polls (runs the handlers, may switch threads) only if the thread was interrupted in game
   code outside this layer's section. Host library code (malloc, CRT) and this layer are
   never interrupted that way. */
uintptr_t sOsLo, sOsHi, sImgLo, sImgHi, sGameLo, sGameHi, sStubLo, sStubHi;
#ifdef _WIN32
void pokeThreadWin64(HThread* c) {
    if (!c || !c->started || c->exited || !c->host || !sGameLo) return;
    if (SuspendThread(c->host) == (DWORD)-1) return;
    CONTEXT ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.ContextFlags = CONTEXT_CONTROL;
    if (GetThreadContext(c->host, &ctx)) {
        uintptr_t pc = (uintptr_t)ctx.Rip;
        bool inGame = (pc >= sGameLo && pc < sGameHi) ||
                      (sStubLo && pc >= sStubLo && pc < sStubHi);
        bool inOs = sOsLo && pc >= sOsLo && pc < sOsHi;
        uintptr_t sp = (uintptr_t)ctx.Rsp;
        uintptr_t stkLo = (uintptr_t)c->stack;
        uintptr_t stkHi = stkLo + c->stackSize;
        if (inGame && !inOs && gCur == c && !gInIrq && gIntrEnabled &&
            sp >= stkLo + 4096 && sp <= stkHi) {
            ctx.Rsp -= 8;
            *(uint64_t*)(uintptr_t)ctx.Rsp = ctx.Rip;
            ctx.Rip = (DWORD64)(uintptr_t)&fe10_win64_preempt_trampoline;
            SetThreadContext(c->host, &ctx);
        }
    }
    ResumeThread(c->host);
}
void initPreempt() {
    HMODULE mod = GetModuleHandleA(NULL);
    if (mod) {
        const uint8_t* base = (const uint8_t*)mod;
        const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)base;
        if (dos->e_magic == IMAGE_DOS_SIGNATURE) {
            const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
            if (nt->Signature == IMAGE_NT_SIGNATURE) {
                const IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
                for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++) {
                    uintptr_t s = (uintptr_t)base + sec[i].VirtualAddress;
                    uintptr_t sz = sec[i].Misc.VirtualSize ? sec[i].Misc.VirtualSize : sec[i].SizeOfRawData;
                    if (strncmp((const char*)sec[i].Name, ".fe10os", 8) == 0) {
                        sOsLo = s;
                        sOsHi = s + sz;
                    } else if (strncmp((const char*)sec[i].Name, ".text", 8) == 0) {
                        sImgLo = s;
                        sImgHi = s + sz;
                    }
                }
            }
        }
    }
    uintptr_t sb = (uintptr_t)&fe10_stubs_text_begin;
    uintptr_t se = (uintptr_t)&fe10_stubs_text_end;
    if (sb && se && sb < se) {
        sStubLo = sb;
        sStubHi = se;
    }
    uintptr_t b = (uintptr_t)&fe10_game_text_begin;
    uintptr_t e = (uintptr_t)&fe10_game_text_end;
    if (b && e && b < e) {
        sGameLo = b;
        sGameHi = e;
    } else {
        fprintf(stderr, "fe10: game text markers missing or out of order: Win64 preemption disabled\n");
    }
}
void preemptIfSpinning() {
    static unsigned lastSeq;
    static uint64_t since;
    static const bool noPreempt = getenv("FE10_NO_PREEMPT") != nullptr;   /* getenv locks and scans the environment */
    if (!gPending.load() || noPreempt) return;
    unsigned q = gPollSeq.load();
    uint64_t now = monoNs();
    if (q != lastSeq) { lastSeq = q; since = now; return; }
    if (now - since < 2000000ull) return;
    HThread* c = gCur;
    if (c && c->started) pokeThreadWin64(c);
    since = now;
}
#else
void preemptHandler(int, siginfo_t*, void* uc) {
    HThread* self = tSelf;
    if (!self || gCur != self || gInIrq || !gIntrEnabled) return;
#if defined(__aarch64__) && defined(__APPLE__)
    uintptr_t pc = (uintptr_t)((ucontext_t*)uc)->uc_mcontext->__ss.__pc;
    if (pc < sImgLo || pc >= sImgHi || (pc >= sOsLo && pc < sOsHi)) return;
    /* P4: and only inside the game objects (host_link.py markers): inlined libc++ code of this
       layer and Aurora's GX code are in __text too */
    if (sGameLo && (pc < sGameLo || pc >= sGameHi) && (pc < sStubLo || pc >= sStubHi)) return;
#elif defined(__linux__) && defined(__x86_64__)
    /* Linux x86-64 (docs/port/LINUX.md): the interrupted rip from the signal's ucontext */
    uintptr_t pc = (uintptr_t)((ucontext_t*)uc)->uc_mcontext.gregs[REG_RIP];
    if (pc < sImgLo || pc >= sImgHi || (pc >= sOsLo && pc < sOsHi)) return;
    if (sGameLo && (pc < sGameLo || pc >= sGameHi) && (pc < sStubLo || pc >= sStubHi)) return;
    /* and only on its own window stack (not on a signal or library stack) */
    uintptr_t sp = (uintptr_t)((ucontext_t*)uc)->uc_mcontext.gregs[REG_RSP];
    if (sp < (uintptr_t)self->stack + 4096 || sp > (uintptr_t)self->stack + self->stackSize) return;
#else
    (void)uc;
    return;
#endif
    int e = errno;
    self->inPoke = true;
    poll();
    self->inPoke = false;
    errno = e;
}
#ifdef __linux__
} /* namespace */
extern "C" char __start_fe10os[] __attribute__((weak)), __stop_fe10os[] __attribute__((weak));
extern "C" char __executable_start[], etext[];
namespace {
#endif
void initPreempt() {
#ifdef __linux__
    sOsLo = (uintptr_t)__start_fe10os;
    sOsHi = (uintptr_t)__stop_fe10os;
    sImgLo = (uintptr_t)__executable_start;
    sImgHi = (uintptr_t)etext;
#else
    const struct mach_header_64* mh = (const struct mach_header_64*)_dyld_get_image_header(0);
    unsigned long n = 0;
    uint8_t* os = getsectiondata(mh, "__TEXT", "__fe10os", &n);
    sOsLo = (uintptr_t)os;
    sOsHi = sOsLo + n;
    unsigned long m = 0;
    uint8_t* tx = getsectiondata(mh, "__TEXT", "__text", &m);
    sImgLo = (uintptr_t)tx;
    sImgHi = sImgLo + m;
#endif
    void* sb = dlsym(RTLD_DEFAULT, "fe10_stubs_text_begin");
    void* se = dlsym(RTLD_DEFAULT, "fe10_stubs_text_end");
    if (sb && se && (uintptr_t)sb < (uintptr_t)se) {
        sStubLo = (uintptr_t)sb;
        sStubHi = (uintptr_t)se;
    }
    void* b = dlsym(RTLD_DEFAULT, "fe10_game_text_begin");
    void* e = dlsym(RTLD_DEFAULT, "fe10_game_text_end");
    if (b && e && (uintptr_t)b < (uintptr_t)e) {
        sGameLo = (uintptr_t)b;
        sGameHi = (uintptr_t)e;
    } else {
        fprintf(stderr, "fe10: game text markers missing: preemption checks the image only\n");
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = preemptHandler;
    sa.sa_flags = SA_SIGINFO | SA_RESTART;
    sigaction(SIGUSR2, &sa, NULL);
}
void preemptIfSpinning() {
    static unsigned lastSeq;
    static uint64_t since;
    static const bool noPreempt = getenv("FE10_NO_PREEMPT") != nullptr;   /* getenv locks and scans the environment */
    if (!gPending.load() || noPreempt) return;
    unsigned q = gPollSeq.load();
    uint64_t now = monoNs();
    if (q != lastSeq) { lastSeq = q; since = now; return; }
    if (now - since < 2000000ull) return;
    HThread* c = gCur;
    if (c && c->started && !c->exited && c->host) pthread_kill(c->host, SIGUSR2);
    since = now;
}
#endif

/* fast forward: CPU idle -> jump the clock by `dt` ticks (timer thread, gTimerMx held). Only
   while no game thread owns the CPU and nothing is pending, so no game code sees the jump
   happen in the middle of its work. */
bool skipIdle(uint64_t dt) {
    if (!osMutexTryLock(&gCpu)) return false;
    bool idle = !gCur && !gPending.load();
    if (idle) {
        osMutexLock(&gPostMx);
        idle = gPosted.empty();
        osMutexUnlock(&gPostMx);
    }
    if (idle) {
        gSkip.fetch_add(dt, std::memory_order_acq_rel);
        gSkipCount++;
    }
    osMutexUnlock(&gCpu);
    return idle;
}

extern uint32_t gRetraceCount;   /* VI section below */
void timerLoop() {
    osMutexLock(&gTimerMx);
    for (;;) {
        uint64_t next = UINT64_MAX;
        for (auto& kv : gAlarms)
            if (kv.second->armed && kv.second->fire < next) next = kv.second->fire;
        uint64_t now = ticksNow();
        if (next > now && next != UINT64_MAX && !gPending.load() && gFast.load() && skipIdle(next - now))
            now = ticksNow();
        if (next > now && !gPending.load()) {
            uint64_t ns = next == UINT64_MAX ? 50000000ull : ticksToNs((int64_t)(next - now));
            if (ns > 50000000ull) ns = 50000000ull;
            /* fast forward: the idle thread spins in game code without calling into this layer;
               make it poll (preempt -> poll -> idleSkip), retry every 50 us */
            HThread* idle = gIdleThr;
            if (gFast.load() && idle && gCur == idle && idle->started) {
                /* FE10_FAST_IDLE_US=N: let the idle function (background process tree, rJ
                   tree 9; empty in the scenes tested) spin N us per frame before the jump */
                static uint32_t idleRetrace = ~0u;
                static uint64_t idleSince;
                static const uint64_t idleNs = [] {
                    const char* e = getenv("FE10_FAST_IDLE_US");
                    return (uint64_t)(e ? atoi(e) : 0) * 1000;
                }();
                uint64_t m = monoNs();
                if (idleRetrace != gRetraceCount) { idleRetrace = gRetraceCount; idleSince = m; }
                if (m - idleSince >= idleNs) {
#ifdef _WIN32
                    pokeThreadWin64(idle);
#else
                    /* not started yet (host 0) or gone: glibc's pthread_kill dereferences the handle */
                    if (idle->started && !idle->exited && idle->host) pthread_kill(idle->host, SIGUSR2);
#endif
                }
                /* FE10_FAST_POKE_NS=N: how long the timer waits before poking the spinning idle thread again.
                   Win64: a poke suspends the thread and reads its context (no signals), which stalls it;
                   every 50 us that held fast mode at ~400 frames/s, every 1 ms gives ~880 (bot, chapter
                   id 5: player phase, enemy phase and btest); the idle pass polls by itself anyway when
                   the background tree is empty (fe10_idle_pass) */
#ifdef _WIN32
                static const uint64_t pokeDefault = 1000000;
#else
                static const uint64_t pokeDefault = 50000;
#endif
                static const uint64_t pokeNs = [] { const char* e = getenv("FE10_FAST_POKE_NS"); return (uint64_t)(e ? atoi(e) : pokeDefault); }();
                if (ns > pokeNs) ns = pokeNs;
            }
            osCondTimedWaitNs(&gTimerCv, &gTimerMx, ns);
            continue;
        }
        gPending = 1;
        osMutexUnlock(&gTimerMx);
        /* idle CPU: deliver here; otherwise the running thread polls */
        if (osMutexTryLock(&gCpu)) {
            if (!gCur) {
                deliver();
                HThread* n = pickReady();
                if (n) handTo(n);
            }
            osMutexUnlock(&gCpu);
        }
        if (gFast.load()) {
            /* fast forward: a 200 us sleep here was most of a fast frame (the idle thread had
               just jumped the clock and delivered; the next poke waited for this sleep). Wait
               briefly on gTimerCv instead: handTo wakes it when the CPU goes to the idle thread. */
            osMutexLock(&gTimerMx);
            osCondTimedWaitNs(&gTimerCv, &gTimerMx, 20000);
            osMutexUnlock(&gTimerMx);
        } else {
            osSleepUs(200);   /* let the running thread poll */
        }
        preemptIfSpinning();
        osMutexLock(&gTimerMx);
    }
}
#ifdef _WIN32
DWORD WINAPI timerMainWin(LPVOID) { timerLoop(); return 0; }
#else
void* timerMain(void*) { timerLoop(); return NULL; }
#endif

/* new clock rate (x1000); wakes the timer thread so it re-plans its sleep */
void setClockRate(uint64_t rate) {
    static OsMutex mx = OS_MUTEX_INIT;
    osMutexLock(&mx);
    uint64_t mono = monoNs();
    ClockSeg old = clockSeg();
    if (old.rate != rate) {
        ClockSeg n{mono - sMono0, ticksAt(old, mono) - sTimeBase - gSkip.load(), rate};
        gSegSeq.fetch_add(1, std::memory_order_acq_rel);
        gSeg = n;
        gSegSeq.fetch_add(1, std::memory_order_release);
        osMutexLock(&gTimerMx);
        osCondSignal(&gTimerCv);
        osMutexUnlock(&gTimerMx);
    }
    osMutexUnlock(&mx);
}

void setAlarm(void* alarm, uint64_t fire, uint64_t period, AlarmHandler h) {
    osMutexLock(&gTimerMx);
    HAlarm& a = side(gAlarms, alarm);
    a.handler = h;
    a.fire = fire;
    a.period = period;
    a.armed = true;
    osCondSignal(&gTimerCv);
    osMutexUnlock(&gTimerMx);
}

#ifdef _WIN32
void threadBodyWin64(void* p) {
    HThread* self = (HThread*)p;
    osMutexLock(&gCpu);
    waitCpu(self);
    void* r = self->fn(self->arg);
    exitThread(r);
}
DWORD WINAPI winThreadEntry(LPVOID p) {
    HThread* self = (HThread*)p;
    tSelf = self;
    self->winCtx.stackLow = self->stack;
    self->winCtx.stackHigh = (uint8_t*)self->stack + self->stackSize;
    self->winCtx.body = threadBodyWin64;
    self->winCtx.arg = self;
    fe10_win64_run_on_stack(&self->winCtx);
    return 0;
}
#else
void* threadMain(void* p) {
    HThread* self = (HThread*)p;
    tSelf = self;
    sigset_t usr2;   /* blocked since handTo */
    sigemptyset(&usr2);
    sigaddset(&usr2, SIGUSR2);
    pthread_sigmask(SIG_UNBLOCK, &usr2, NULL);
    osMutexLock(&gCpu);
    waitCpu(self);
    void* r = self->fn(self->arg);
    exitThread(r);
    return NULL;
}
#endif

/* ---------------- VI ---------------- */
typedef void (*VIRetraceCallback)(uint32_t count);
VIRetraceCallback gPreCb, gPostCb;
uint32_t gRetraceCount;
unsigned gFlushes;   /* VIFlush calls = rendered frames (FE10_TRACE_FAST) */
HQueue gRetraceQ;
uint8_t gViAlarm[0x30];
void viInterrupt(void*, void*) {
    gRetraceCount++;
    static const bool traceFast = getenv("FE10_TRACE_FAST") != nullptr;
    if (traceFast && gRetraceCount % 300 == 0) {
        std::string run;
        for (HThread* t : gThreads)
            if (t->state == ST_READY || t->state == ST_RUNNING) run += std::string(" ") + (t->name ? t->name : "?") + "/" + std::to_string(t->prio) + (t == gCur ? "*" : "");
        fprintf(stderr, "fe10: fast retrace %u flushes %u skips %llu skipped %.1f s ready:%s\n", gRetraceCount, gFlushes,
                (unsigned long long)gSkipCount.load(), gSkip.load() / (double)kTimerHz, run.c_str());
    }
    if (gPreCb) gPreCb(gRetraceCount);
    if (gPostCb) gPostCb(gRetraceCount);
    wakeAll(gRetraceQ);
}

/* thread exit (gCpu held): wakes joiners, hands the CPU on, ends the host thread */
void exitThread(void* val) {
    HThread* self = tSelf;
    self->val = val;
    self->state = ST_MORIBUND;
    mirror(self);
    auto it = gJoin.find((uintptr_t)self->wii);
    if (it != gJoin.end()) {
        for (HThread* t : it->second->t)
            if (t->state == ST_WAITING) makeReady(t);
        it->second->t.clear();
    }
    self->exited = true;
    handTo(pickReady());
    osMutexUnlock(&gCpu);
#if defined(_WIN32) && defined(__x86_64__)
    fe10_win64_exit_stack(&self->winCtx);
#else
    pthread_exit(NULL);
#endif
}

} /* namespace */

#if defined(_WIN32) && defined(__x86_64__)
extern "C" void fe10_win64_preempt_poll(void) {
    HThread* self = tSelf;
    if (!self || gCur != self || gInIrq || !gIntrEnabled) return;
    DWORD err = GetLastError();
    int e = errno;
    poll();
    errno = e;
    SetLastError(err);
}
#endif

extern "C" {

/* Queue `fn(arg)` to run as an interrupt handler (next poll point of the running thread,
   or the timer thread if the CPU is idle). Used by the DVD layer for completions. */
void fe10_irq_post(void (*fn)(void*), void* arg) {
    osMutexLock(&gPostMx);
    gPosted.push_back({fn, arg});
    osMutexUnlock(&gPostMx);
    gPending = 1;
    osMutexLock(&gTimerMx);
    osCondSignal(&gTimerCv);
    osMutexUnlock(&gTimerMx);
}

/* ---------------- host entry ---------------- */
/* Runs `fn` as the default OS thread (priority 16, a window stack) and waits forever. */
#ifdef FE10_AURORA
extern "C" int fe10_gfx_active(void);
extern "C" int fe10_gfx_pump(void);
#endif
/* Window closed or Cmd+Q. exit() would run the C++ static destructors (mutexes, maps) while
   the game threads keep running, and the next use of a destroyed mutex aborts: every quit
   ended in a crash report. Instead take the CPU, so no game code runs (a save being written
   by game code is finished first: the game holds the CPU while it writes), stop the sound
   output and leave with _exit. If the game does not give the CPU back within 2 s, leave
   anyway. */
#ifdef _WIN32
extern "C" __attribute__((weak)) void fe10_snd_output_stop(void) {}
extern "C" __attribute__((weak)) void fe10_builds_quit(void) {}
extern "C" __attribute__((weak)) void fe10_update_clean_exit(void) {}
#else
extern "C" __attribute__((weak)) void fe10_snd_output_stop(void);
extern "C" __attribute__((weak)) void fe10_builds_quit(void);
extern "C" __attribute__((weak)) void fe10_update_clean_exit(void);
#endif
[[noreturn]] static void quitClean(void) {
    /* modtools.cpp: temporary disc files. Before the CPU is taken: a game thread stopped inside its
       lock would hold it for good */
    if (fe10_builds_quit) fe10_builds_quit();
    if (fe10_update_clean_exit) fe10_update_clean_exit();   /* update.cpp */
    int parked = 0; /* 1: this thread holds the CPU lock, so no game thread is running */
    for (int i = 0; i < 200 && !parked; i++) {
        parked = osMutexTryLock(&gCpu) ? 1 : 0;
        if (!parked) osSleepUs(10000);
    }
    fe10_scripts_shutdown(parked);
    if (fe10_snd_output_stop) fe10_snd_output_stop();
    fflush(NULL);
#ifdef FE10_PRELAUNCH
    if (fe10_launcher_requested()) fe10_exit_with(fe10_return_to_launcher);
#endif
    fe10_exit_now();
}

void fe10_os_run_main(int (*fn)(void)) {
#ifdef _WIN32
    timeBeginPeriod(1);
#endif
    sMono0 = monoNs();
    sTimeBase = ((uint64_t)time(NULL) - 946684800ull) * kTimerHz;
    if (const char* f = getenv("FE10_FAST"); f && atoi(f) > 0) {
        gFast = 1;
        fprintf(stderr, "fe10: fast forward on (FE10_FAST)\n");
    }
    initPreempt();
#ifdef _WIN32
    HANDLE tt = CreateThread(NULL, 0, timerMainWin, NULL, 0, NULL);
    if (!tt) { fprintf(stderr, "fe10: CreateThread(timer) failed (%lu)\n", (unsigned long)GetLastError()); abort(); }
    CloseHandle(tt);
#else
    pthread_t tt;
    pthread_create(&tt, NULL, timerMain, NULL);
#endif
    HThread* t = new HThread();
    osCondInit(&t->cv);
    t->wii = fe10_alloc(0x318, 32);
    t->prio = t->basePrio = 16;
    t->stackSize = 16u << 20;
    t->stack = fe10_alloc(t->stackSize, 16384);
    t->fn = [](void* f) -> void* { return (void*)(intptr_t)((int (*)(void))f)(); };
    t->arg = (void*)fn;
    t->name = "main";
    gThreads.push_back(t);
    gByWii[(uintptr_t)t->wii] = t;
    /* VI retrace interrupt */
    setAlarm(gViAlarm, ticksNow() + kTimerHz / 60, kTimerHz * 1001 / 60000, viInterrupt);
    osMutexLock(&gCpu);
    handTo(t);
#ifdef FE10_AURORA
    if (fe10_gfx_active()) {
        /* P4: the process main thread owns the window: pump its events (gx_aurora.cpp) */
        osMutexUnlock(&gCpu);
        for (;;) {
#ifdef FE10_PRELAUNCH
            if (fe10_launcher_requested()) quitClean();
#endif
            if (!fe10_gfx_pump()) {
                fprintf(stderr, "fe10: window closed\n");
                quitClean();
            }
            osSleepUs(4000);
        }
    }
#endif
    for (;;) osCondWait(&gIdleCv, &gCpu);  /* never returns: exit() ends the process */
}

/* ---------------- interrupts ---------------- */
int OSDisableInterrupts(void) {
    int old = gIntrEnabled;
    gIntrEnabled = false;
    return old;
}
int OSEnableInterrupts(void) {
    int old = gIntrEnabled;
    gIntrEnabled = true;
    poll();
    return old;
}
int OSRestoreInterrupts(int level) {
    int old = gIntrEnabled;
    gIntrEnabled = level != 0;
    if (gIntrEnabled) poll();
    return old;
}

/* ---------------- time ---------------- */
int64_t OSGetTime(void) {
    poll();
    return (int64_t)ticksNow();
}
uint32_t OSGetTick(void) {
    poll();
    return (uint32_t)ticksNow();
}
int64_t __OSGetSystemTime(void) { return (int64_t)ticksNow(); }

/* ---------------- threads ---------------- */
void* OSGetCurrentThread(void) { return tSelf ? tSelf->wii : NULL; }

int OSCreateThread(void* thread, void* (*fn)(void*), void* arg, void* stackTop, uint32_t stackSize, int prio,
                   uint16_t attr) {
    if (prio < 0 || prio > 31) return 0;
    HThread* t = new HThread();
    osCondInit(&t->cv);
    thread = fe10_wptr(thread);
    t->wii = thread;
    t->prio = t->basePrio = prio;
    t->state = ST_READY;
    t->suspend = 1;
    t->fn = fn;
    t->arg = arg;
    t->detached = attr & 1;
    /* host code needs more stack than the Wii's 4-16 KB; a window stack keeps stack
       addresses 32-bit representable */
    t->stackSize = 4u << 20;
    t->stack = NULL;
    /* reuse the window stack of a thread that has ended (the loaders start one per request; 4 MB
       each filled the window after a few chapters) */
    for (HThread* o : gThreads)
        if (o->exited && !o->recycled && o->started && o->stackSize == t->stackSize) {
#ifdef _WIN32
            WaitForSingleObject(o->host, INFINITE);
            CloseHandle(o->host);
            o->host = NULL;
#else
            pthread_join(o->host, NULL);   /* it has called pthread_exit: returns at once */
#endif
            o->recycled = true;
            t->stack = o->stack;
            break;
        }
    if (!t->stack) t->stack = fe10_alloc(t->stackSize, 16384);
    (void)stackTop;
    (void)stackSize;
    auto old = gByWii.find((uintptr_t)thread);
    if (old != gByWii.end()) old->second->wii = NULL;
    gByWii[(uintptr_t)thread] = t;
    gThreads.push_back(t);
    mirror(t);
    return 1;
}
static HThread* H(void* thread) {
    auto it = gByWii.find((uintptr_t)fe10_wptr(thread));
    return it == gByWii.end() ? NULL : it->second;
}
int32_t OSResumeThread(void* thread) {
    HThread* t = H(thread);
    if (!t) return 0;
    int32_t old = t->suspend--;
    if (t->suspend < 0) t->suspend = 0;
    if (old == 1 && t->state == ST_READY) t->seq = ++gSeq;
    mirror(t);
    if (old == 1) resched();
    return old;
}
int32_t OSSuspendThread(void* thread) {
    HThread* t = H(thread);
    if (!t) return 0;
    int32_t old = t->suspend++;
    mirror(t);
    if (old == 0 && t == tSelf) {
        t->state = ST_READY;   /* not runnable while suspended */
        t->seq = ++gSeq;
        handTo(pickReady());
        waitCpu(t);
    }
    return old;
}
int OSIsThreadSuspended(void* thread) { HThread* t = H(thread); return t && t->suspend > 0; }
int OSIsThreadTerminated(void* thread) { HThread* t = H(thread); return !t || t->state == ST_MORIBUND; }
int OSGetThreadPriority(void* thread) { HThread* t = H(thread); return t ? t->prio : 0; }
int OSSetThreadPriority(void* thread, int prio) {
    HThread* t = H(thread);
    if (!t || prio < 0 || prio > 31) return 0;
    t->prio = t->basePrio = prio;
    mirror(t);
    resched();
    return 1;
}
void OSYieldThread(void) {
    HThread* self = tSelf;
    HThread* n = pickReady();
    if (n && n->prio <= self->prio) {
        handTo(n);
        waitCpu(self);
    }
}
static std::unordered_map<uintptr_t, HQueue*> gQueues;   /* OSThreadQueue* -> waiters */
void OSInitThreadQueue(void* q) { side(gQueues, q).t.clear(); }
void OSSleepThread(void* q) { sleepOn(side(gQueues, q)); }
void OSWakeupThread(void* q) { wakeAll(side(gQueues, q)); }
int OSJoinThread(void* thread, void** val) {
    HThread* t = H(thread);
    if (!t) return 0;
    while (t->state != ST_MORIBUND) sleepOn(side(gJoin, thread));
    if (val) *val = t->val;
    return 1;
}
void OSDetachThread(void* thread) { HThread* t = H(thread); if (t) t->detached = true; }
void OSExitThread(void* val) { exitThread(val); }
void OSCancelThread(void* thread) {
    HThread* t = H(thread);
    if (!t) return;
    if (t == tSelf) exitThread(NULL);
    /* another thread: it never runs again; its host thread ends in waitCpu */
    if (t->waitq) {
        auto& v = t->waitq->t;
        for (size_t i = 0; i < v.size(); i++) if (v[i] == t) { v.erase(v.begin() + i); break; }
    }
    t->state = ST_MORIBUND;
    mirror(t);
    if (t->started && !t->exited) {
        t->cancelled = true;
        osCondSignal(&t->cv);
    }
    wakeAll(side(gJoin, thread));
}
int32_t OSDisableScheduler(void) { return gSchedDisabled++; }
int32_t OSEnableScheduler(void) { return gSchedDisabled--; }
void OSSleepTicks(int64_t ticks) {
    HThread* self = tSelf;
    uint8_t* alarm = new uint8_t[0x30];
    HQueue& q = *new HQueue;   /* not on the stack: the alarm of a cancelled thread can still fire */
    static std::unordered_map<uintptr_t, HQueue*> sSleepQ;
    /* interrupts off while the map changes: the alarm callback reads it from interrupt context,
       and the preemption signal can land in this (inlined libc++) code, which lies outside the
       __fe10os section and therefore counts as game code (P4: crash in a rehash) */
    int lvl = OSDisableInterrupts();
    sSleepQ[(uintptr_t)alarm] = &q;
    setAlarm(alarm, ticksNow() + (uint64_t)(ticks > 0 ? ticks : 0), 0, [](void* a, void*) {
        auto it = sSleepQ.find((uintptr_t)a);
        if (it != sSleepQ.end()) wakeAll(*it->second);
    });
    /* interrupts stay off until this thread is in q (as in VIWaitForRetrace): with them on here, another
       thread could run first and the alarm fire with q still empty; the thread then slept forever
       (map load hang: the main thread waiting for a file that was already loaded) */
    while (self->state != ST_MORIBUND) {
        osMutexLock(&gTimerMx);
        bool armed = gAlarms[(uintptr_t)alarm]->armed;
        osMutexUnlock(&gTimerMx);
        if (!armed) break;
        sleepOn(q);
    }
    osMutexLock(&gTimerMx);
    delete gAlarms[(uintptr_t)alarm];
    gAlarms.erase((uintptr_t)alarm);
    osMutexUnlock(&gTimerMx);
    sSleepQ.erase((uintptr_t)alarm);
    OSRestoreInterrupts(lvl);
    delete[] alarm;
    delete &q;
}
/* OSSetIdleFunction(fn, param, stack, size): the idle thread runs at the lowest priority */
void* OSSetIdleFunction(void (*fn)(void*), void* param, void* stack, uint32_t size) {
    static uint8_t sIdle[0x318];
    if (!fn) return NULL;
    OSCreateThread(sIdle, (void* (*)(void*))fn, param, stack, size, 31, 1);
    if (!gThreads.empty()) gIdleThr = gThreads.back();   /* the one just created */
    OSResumeThread(sIdle);
    return sIdle;
}

/* ---------------- mutex / cond / semaphore ---------------- */
struct HMutex { HThread* owner; int count; HQueue q; };
static std::unordered_map<uintptr_t, HMutex*> gMutex;
void OSInitMutex(void* m) {
    HMutex& x = side(gMutex, m);
    x.owner = NULL;
    x.count = 0;
}
void OSLockMutex(void* m) {
    poll();
    HMutex& x = side(gMutex, m);
    while (x.owner && x.owner != tSelf) sleepOn(x.q);
    x.owner = tSelf;
    x.count++;
}
int OSTryLockMutex(void* m) {
    HMutex& x = side(gMutex, m);
    if (x.owner && x.owner != tSelf) return 0;
    x.owner = tSelf;
    x.count++;
    return 1;
}
void OSUnlockMutex(void* m) {
    HMutex& x = side(gMutex, m);
    if (x.owner != tSelf) return;
    if (--x.count <= 0) {
        x.count = 0;
        x.owner = NULL;
        wakeAll(x.q);
    }
    poll();
}
static std::unordered_map<uintptr_t, HQueue*> gConds;
void OSInitCond(void* c) { side(gConds, c).t.clear(); }
void OSWaitCond(void* c, void* m) {
    HMutex& x = side(gMutex, m);
    int n = x.owner == tSelf ? x.count : 0;
    if (n) {
        x.count = 0;
        x.owner = NULL;
        wakeAll(x.q);
    }
    sleepOn(side(gConds, c));
    if (n) {
        while (x.owner && x.owner != tSelf) sleepOn(x.q);
        x.owner = tSelf;
        x.count = n;
    }
}
void OSSignalCond(void* c) { wakeAll(side(gConds, c)); }
struct HSema { int count; HQueue q; };
static std::unordered_map<uintptr_t, HSema*> gSema;
void OSInitSemaphore(void* s, int32_t count) { side(gSema, s).count = count; }
int32_t OSWaitSemaphore(void* s) {
    HSema& x = side(gSema, s);
    while (x.count <= 0) sleepOn(x.q);
    return x.count--;
}
int32_t OSTryWaitSemaphore(void* s) {
    HSema& x = side(gSema, s);
    int32_t c = x.count;
    if (c > 0) x.count--;
    return c;
}
int32_t OSSignalSemaphore(void* s) {
    HSema& x = side(gSema, s);
    int32_t c = x.count++;
    wakeAll(x.q);
    return c;
}
int32_t OSGetSemaphoreCount(void* s) { return side(gSema, s).count; }

/* ---------------- message queues ---------------- */
/* OSMessage is void* (8 bytes on the host): OSReceiveMessage stores a host pointer-sized
   value. Game code that declares its message variable as u32 would be overrun (none seen). */
struct HMsgQ { std::deque<void*> q; int cap; HQueue send, recv; };
static std::unordered_map<uintptr_t, HMsgQ*> gMsgQ;
void OSInitMessageQueue(void* mq, void* array, int32_t count) {
    (void)array;
    HMsgQ& x = side(gMsgQ, mq);
    x.q.clear();
    x.cap = count;
}
int OSSendMessage(void* mq, void* msg, int32_t flags) {
    poll();
    static const bool traceMsg = getenv("FE10_TRACE_MSG") != nullptr;
    if (traceMsg) {
        uintptr_t m = (uintptr_t)msg;
        fprintf(stderr, "fe10: msg %p <- %p", mq, msg);
        if (m - fe10_win < 0x100000000ull)
            fprintf(stderr, " [%08x %08x %08x]", ((uint32_t*)msg)[0], ((uint32_t*)msg)[1], ((uint32_t*)msg)[2]);
        fprintf(stderr, " from %p\n", __builtin_return_address(0));
    }
    HMsgQ& x = side(gMsgQ, mq);
    while ((int)x.q.size() >= x.cap) {
        if (!(flags & 1)) return 0;
        sleepOn(x.send);
    }
    x.q.push_back(msg);
    wakeAll(x.recv);
    return 1;
}
int OSJamMessage(void* mq, void* msg, int32_t flags) {
    HMsgQ& x = side(gMsgQ, mq);
    while ((int)x.q.size() >= x.cap) {
        if (!(flags & 1)) return 0;
        sleepOn(x.send);
    }
    x.q.push_front(msg);
    wakeAll(x.recv);
    return 1;
}
int OSReceiveMessage(void* mq, void** msg, int32_t flags) {
    poll();
    HMsgQ& x = side(gMsgQ, mq);
    while (x.q.empty()) {
        if (!(flags & 1)) return 0;
        sleepOn(x.recv);
    }
    void* v = x.q.front();
    x.q.pop_front();
    if (msg) *(void**)fe10_wptr(msg) = v;
    wakeAll(x.send);
    return 1;
}

/* ---------------- alarms ---------------- */
void OSCreateAlarm(void* alarm) {
    osMutexLock(&gTimerMx);
    HAlarm& a = side(gAlarms, alarm);
    a.armed = false;
    a.handler = NULL;
    osMutexUnlock(&gTimerMx);
}
void OSSetAlarm(void* alarm, int64_t tick, void (*h)(void*, void*)) {
    setAlarm(alarm, ticksNow() + (uint64_t)(tick > 0 ? tick : 0), 0, h);
}
void OSSetPeriodicAlarm(void* alarm, int64_t start, int64_t period, void (*h)(void*, void*)) {
    uint64_t now = ticksNow(), f = (uint64_t)start;
    if (period > 0)
        while (f <= now) f += (uint64_t)period;
    setAlarm(alarm, f, (uint64_t)period, h);
}
void OSCancelAlarm(void* alarm) {
    osMutexLock(&gTimerMx);
    auto it = gAlarms.find((uintptr_t)fe10_wptr(alarm));
    if (it != gAlarms.end()) it->second->armed = false;
    osMutexUnlock(&gTimerMx);
}
void OSSetAlarmUserData(void* alarm, uint32_t d) {
    osMutexLock(&gTimerMx);
    side(gAlarms, alarm).userData = d;
    osMutexUnlock(&gTimerMx);
}
uint32_t OSGetAlarmUserData(void* alarm) {
    osMutexLock(&gTimerMx);
    uint32_t d = side(gAlarms, alarm).userData;
    osMutexUnlock(&gTimerMx);
    return d;
}

/* ---------------- report / panic ---------------- */
void OSReport(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fputs("OSReport: ", stderr);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}
void OSVReport(const char* fmt, va_list ap) { vfprintf(stderr, fmt, ap); }
void OSPanic(const char* file, int line, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "OSPanic %s:%d: ", file ? file : "?", line);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    fe10_stub_called("OSPanic (game called OSPanic)");
}
void OSFatal(uint32_t fg, uint32_t bg, const char* msg) {
    (void)fg;
    (void)bg;
    fprintf(stderr, "OSFatal: %s\n", msg ? msg : "");
    abort();
}

/* ---------------- reset / power / console ---------------- */
uint32_t OSGetResetCode(void) { return 0; }
static void* gResetCb;
static void* gPowerCb;
void* OSSetResetCallback(void* cb) { void* o = gResetCb; gResetCb = cb; return o; }
void* OSSetPowerCallback(void* cb) { void* o = gPowerCb; gPowerCb = cb; return o; }
uint32_t OSGetConsoleType(void) { return 0x10000006; /* retail RVL */ }

/* ---------------- system font (IPL ROM font: not available on the host) ----------------
   The game builds a glyph cache from it (glyphWidthTableBuild). Until a font is provided the glyphs
   are blank with a fixed advance width; good enough to boot. */
uint16_t OSGetFontEncode(void) { return 0; /* OS_FONT_ENCODE_ANSI (US disc) */ }
int OSLoadFont(void* fontData, void* temp) { (void)fontData; (void)temp; return 1; }
int OSInitFont(void* fontData) { (void)fontData; return 1; }
const char* OSGetFontTexel(const char* s, void* image, int32_t pos, int32_t stride, int32_t* width) {
    (void)image; (void)pos; (void)stride;
    if (width) *width = 12;
    if (!s || !*s) return s;
    return s + 1;
}
const char* OSGetFontWidth(const char* s, int32_t* width) {
    if (width) *width = 12;
    return s && *s ? s + 1 : s;
}

/* ---------------- caches (no-ops on the host) ----------------
   Writing a range back to memory is also how the game says that texture pixels changed:
   gx_aurora.cpp sets this hook (null in a build without graphics). */
void (*fe10_on_dcflush)(const void*, uint32_t);
void DCFlushRange(void* p, uint32_t n) { if (fe10_on_dcflush) fe10_on_dcflush(p, n); }
void DCFlushRangeNoSync(void* p, uint32_t n) { DCFlushRange(p, n); }
void DCStoreRange(void* p, uint32_t n) { DCFlushRange(p, n); }
void DCStoreRangeNoSync(void* p, uint32_t n) { DCFlushRange(p, n); }
void DCInvalidateRange(void*, uint32_t) {}
void DCZeroRange(void* p, uint32_t n) { memset(p, 0, n); }
void ICInvalidateRange(void*, uint32_t) {}
void ICFlashInvalidate(void) {}
void LCEnable(void) {}
void LCDisable(void) {}
/* locked cache (16 KB at 0xE0000000 on the Wii): a host buffer. Game code only passes LC
   addresses as 32-bit values to LCLoadBlocks / LCStoreBlocks and to the paired-single
   skinning routines (fn_8000E974.c), which map them with fe10_lc_ptr. A block count of 0
   means 128 blocks (4 KB). */
static uint8_t fe10_lc[0x4000] __attribute__((aligned(32)));
extern "C" void* fe10_lc_ptr(uint32_t a) { return fe10_lc + (a & 0x3FFF); }
void LCLoadBlocks(void* dst, void* src, uint32_t n) {
    memcpy(fe10_lc_ptr((uint32_t)(uintptr_t)dst), src, (n ? n : 128) * 32);
}
void LCStoreBlocks(void* dst, void* src, uint32_t n) {
    memcpy(dst, fe10_lc_ptr((uint32_t)(uintptr_t)src), (n ? n : 128) * 32);
}
uint32_t LCQueueWait(uint32_t n) { (void)n; return 0; }

/* ---------------- SC (system config): plausible defaults ---------------- */
int32_t SCCheckStatus(void) { return 0; /* SC_STATUS_OK */ }
/* SC_ASPECT_RATIO_16x9 = 1 when settings.ini says graphics.aspect = 16:9 (fe10/mods.h) */
extern "C" int fe10_aspect_boot(void);
uint8_t SCGetAspectRatio(void) { return fe10_aspect_boot() == 2 ? 1 : 0; }
uint8_t SCGetLanguage(void) { return 1; /* English */ }
uint8_t SCGetSoundMode(void) { return 1; /* stereo */ }
uint8_t SCGetEuRgb60Mode(void) { return 0; }
uint8_t SCGetProgressiveMode(void) { return 0; }
uint8_t SCGetScreenSaverMode(void) { return 1; }
int SCGetProductArea(void) { return 1; /* USA */ }

/* ---------------- VI: timing only (no video output before Aurora) ---------------- */
#ifdef FE10_AURORA
/* P4: Aurora's vi.cpp defines VIInit/VIConfigure/VIConfigurePan/VIGetTvFormat/VIFlush (its
   VIConfigure sets the render mode GX uses); the game's VIFlush (Wii address) is forwarded
   here (gen_data.py: fe10_<name> wins) and ends/begins the frame (gx_aurora.cpp). */
void fe10_gfx_frame(void);
void fe10_VIFlush(void) { poll(); gFlushes++; fe10_gfx_frame(); }
#else
void VIInit(void) {}
void VIConfigure(const void*) {}
void VIConfigurePan(uint16_t, uint16_t, uint16_t, uint16_t) {}
void VIFlush(void) { poll(); }
#endif
void VISetNextFrameBuffer(void*) {}
void* VIGetCurrentFrameBuffer(void) { return NULL; }
void* VIGetNextFrameBuffer(void) { return NULL; }
void VISetBlack(int) {}
uint32_t VIGetRetraceCount(void) { poll(); return gRetraceCount; }
void fe10_heapcheck(int frame);
void VIWaitForRetrace(void) {
    fe10_heapcheck((int)gRetraceCount);
    /* FE10_TRACE_FRAMES=1: progress line every 300 waits (all threads) */
    static int sTrace = getenv("FE10_TRACE_FRAMES") ? 1 : 0;
    static uint32_t sWaits;
    if (sTrace && ++sWaits % 300 == 0)
        fprintf(stderr, "fe10: VIWaitForRetrace x%u, retrace %u\n", sWaits, gRetraceCount);
    poll();
    uint32_t c = gRetraceCount;
    int lvl = OSDisableInterrupts();
    while (gRetraceCount == c) sleepOn(gRetraceQ);
    OSRestoreInterrupts(lvl);
}
void fe10_vi_wait(void) { VIWaitForRetrace(); }   /* gx_aurora.cpp: there the name is Aurora's */
void* VISetPreRetraceCallback(void* cb) { void* o = (void*)gPreCb; gPreCb = (VIRetraceCallback)cb; return o; }
void* VISetPostRetraceCallback(void* cb) { void* o = (void*)gPostCb; gPostCb = (VIRetraceCallback)cb; return o; }
#ifndef FE10_AURORA
uint32_t VIGetTvFormat(void) { return 0; /* NTSC */ }
#endif
uint32_t VIGetDTVStatus(void) { return 0; }
uint32_t VIGetNextField(void) { return 1; }
uint32_t VIGetScanMode(void) { return 0; }
uint32_t VIGetVSyncTimingTest(void) { return 0; }
void VISetVSyncTimingTest(uint32_t) {}
int VIEnableDimming(int) { return 0; }
void VISetTimeToDimming(uint32_t) {}
void VISetTrapFilter(uint8_t) {}
void VISetGamma(uint32_t) {}

} /* extern "C" */


/* ---------------- MWCC runtime helpers (runtime.c) and MSL extras, by address name ----------
   Game code calls the 64-bit helpers explicitly (m2c / drafts spell out `__div2i(a, b)`). */
extern "C" {
int64_t fn_8028C418(int64_t a, int64_t b) { return b ? a / b : 0; }            /* __div2i */
uint64_t fn_8028C32C(uint64_t a, uint64_t b) { return b ? a / b : 0; }         /* __div2u */
int64_t fn_8028C634(int64_t a, int64_t b) { return b ? a % b : 0; }            /* __mod2i */
uint64_t fn_8028C550(uint64_t a, uint64_t b) { return b ? a % b : 0; }         /* __mod2u */
int64_t fn_8028C740(int64_t a, int s) { return (int64_t)((uint64_t)a << (s & 63)); } /* __shl2i */
float fn_8028C764(int64_t a) { return (float)a; }                               /* __cvt_sll_flt */
/* __cvt_fp2unsigned: on the Wii the value arrives in f1 (always double precision there); every
   game caller declares it `(f32)`, so on the host the argument comes in s0, not d0. Taking a
   double read garbage (mostly 0): the table rotation mode 7 of rA matrixFromEulerDegrees then gave
   identity rotations and the map unit models stood in their raw, unrotated joint pose. */
uint32_t fn_8028C1A0(float f) { double d = f; return d <= 0 ? 0 : d >= 4294967295.0 ? 0xFFFFFFFFu : (uint32_t)d; }
uint64_t fn_8028C818(double d) { return d <= 0 ? 0 : (uint64_t)d; }           /* __cvt_dbl_usll */
uint64_t fn_8028C8E4(double d) { return d <= 0 ? 0 : (uint64_t)d; }           /* __cvt_dbl_ull */
#ifdef _WIN32
int fn_80291C44(const char* a, const char* b) { return _stricmp(a, b); }       /* stricmp */
#else
int fn_80291C44(const char* a, const char* b) { return strcasecmp(a, b); }      /* stricmp */
#endif
char* fn_80291CEC(int v, char* s, int radix) {                                 /* itoa */
    char tmp[40];
    unsigned u = (v < 0 && radix == 10) ? (unsigned)-v : (unsigned)v;
    int i = 0;
    do { int d = (int)(u % (unsigned)radix); tmp[i++] = (char)(d < 10 ? '0' + d : 'a' + d - 10); u /= (unsigned)radix; } while (u);
    char* p = s;
    if (v < 0 && radix == 10) *p++ = '-';
    while (i) *p++ = tmp[--i];
    *p = 0;
    return s;
}
int __read_console(int h, unsigned char* buf, size_t* n, void* ref) { (void)h; (void)buf; (void)ref; *n = 0; return 0; }
int __write_console(int h, unsigned char* buf, size_t* n, void* ref) { (void)h; (void)ref; fwrite(buf, 1, *n, stderr); return 0; }
int __close_console(int h) { (void)h; return 0; }
}

/* Fast forward on/off (see gFast). Any thread. */
extern "C" void fe10_os_set_fast(int on) {
    if (gFast.exchange(on ? 1 : 0) == (on ? 1 : 0)) return;
    fprintf(stderr, "fe10: fast forward %s\n", on ? "on" : "off");
    osMutexLock(&gTimerMx);
    osCondSignal(&gTimerCv);
    osMutexUnlock(&gTimerMx);
}
extern "C" int fe10_os_fast(void) { return gFast.load(); }
/* console time since start in ns (clock rate, turbo and fast-forward jumps included): the
   sound mixer paces itself by it while fast forward is on */
extern "C" uint64_t fe10_os_console_ns(void) {
    return (ticksNow() - sTimeBase) * 4000 / 243;   /* ticks at 60.75 MHz -> ns (was 1000x too large) */
}

/* Turbo (input.cpp): the game runs `factor` times faster than real time (1 = normal). Works on
   top of FE10_SPEED. Any thread. */
extern "C" void fe10_os_set_turbo(float factor) {
    if (!(factor >= 0.25f)) factor = 1.f;
    if (factor > 8.f) factor = 8.f;
    setClockRate((uint64_t)(factor * 1000.f + 0.5f));
}
