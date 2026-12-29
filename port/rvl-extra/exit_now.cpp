/* End the process at once. In a file of its own: the launcher and its tests use nand_host.cpp without
   os_rvl.cpp. */
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdlib.h>
#else
#include <unistd.h>
#endif

/* Windows: _exit (ExitProcess) first ends all other threads wherever they are and then runs the unload
   code of every DLL; the graphics driver's can wait there for a lock such a thread held */
extern "C" __attribute__((noreturn)) void fe10_exit_with(int code) {
#ifdef _WIN32
    TerminateProcess(GetCurrentProcess(), (UINT)code);
#endif
    _exit(code);
}
extern "C" __attribute__((noreturn)) void fe10_exit_now(void) { fe10_exit_with(0); }
