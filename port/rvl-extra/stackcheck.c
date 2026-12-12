/* -DFE10_STACK_CHECK=ON (diagnostic builds): every function with a local whose address is taken checks
   a guard word before it returns. This handler names the function that let its frame be overrun, at its
   own return, instead of the crash some frames later in an innocent caller. Symbolize the address with
   llvm-symbolizer --obj=fe10_host.exe. Defining both symbols here keeps the runtime's silent abort out. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

uintptr_t __stack_chk_guard = (uintptr_t)0x5a17c0de00ff0a0dull;

__attribute__((noreturn, no_stack_protector)) void __stack_chk_fail(void) {
    const uintptr_t* sp = (const uintptr_t*)__builtin_frame_address(0);
    int i;
    fprintf(stderr, "fe10: exception: stack overrun detected in %p\n", __builtin_return_address(0));
    for (i = 0; i < 64; i += 4)
        fprintf(stderr, "  %p: %016llx %016llx %016llx %016llx\n", (const void*)(sp + i),
                (unsigned long long)sp[i], (unsigned long long)sp[i + 1],
                (unsigned long long)sp[i + 2], (unsigned long long)sp[i + 3]);
    fflush(stderr);
    *(volatile int*)(uintptr_t)-16 = 0;   /* into the crash handler: backtrace and report */
    _Exit(99);
}
