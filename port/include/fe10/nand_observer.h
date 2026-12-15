/* fe10/nand_observer.h: lets host code watch the game's NAND file traffic without changing it.

   port/rvl-extra/nand_host.cpp calls the observer after each read and write and after each
   close. The mod save service (port/mods/save_service.cpp) uses it to follow which save slot
   the game loads and writes, and keeps its own files next to the save, so the console save
   bytes never change. The launcher links nand_host.cpp without any observer.

   The calls come from whatever thread runs the NAND call (the game's save thread for saves).
   `hostPath` is the host file; `offset` is the file position before the read or write;
   `data`/`size` are the bytes actually read or written (valid only during the call). */
#ifndef FE10_NAND_OBSERVER_H
#define FE10_NAND_OBSERVER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Fe10NandObserver {
    void (*read)(int fd, const char* hostPath, long offset, const void* data, size_t size);
    void (*write)(int fd, const char* hostPath, long offset, const void* data, size_t size);
    /* The fd is closed. `committed`: it was open for writing and its contents are now the
       file's (for a safe open: the working copy replaced the file). */
    void (*close)(int fd, int committed);
} Fe10NandObserver;

/* NULL removes the observer. The struct must stay valid while installed. */
void fe10_nand_set_observer(const Fe10NandObserver* observer);

/* port/mods/save_service.cpp: the observer of the fe10.save service, and the probe that tells
   it whether a read went into the game's own save buffer (a real load, not the file menu). */
const Fe10NandObserver* fe10_save_nand_observer(void);
void fe10_save_set_load_probe(int (*probe)(const void* data));

#ifdef __cplusplus
}
#endif

#endif
