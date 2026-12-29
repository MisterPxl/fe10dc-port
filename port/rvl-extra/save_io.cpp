/* Big-endian raw blocks of the save stream: see port/include/fe10/saveio.h. */
#include "fe10/saveio.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "fe10/names.h"

extern "C" void streamWriteBytes(void* stream, int n, void* src);   /* raw write */
extern "C" void streamReadBytes(void* stream, int n, void* dst);   /* raw read */

extern "C" void fe10_swap_raw(void* p, int n, const char* fmt) {
    uint8_t* b = (uint8_t*)p;
    const char* f = fmt;
    int i = 0;
    while (i < n) {
        if (!*f) f = fmt;
        int es = *f++ - '0';
        if (es != 1 && es != 2 && es != 4 && es != 8) {
            fprintf(stderr, "fe10: fe10_swap_raw: bad format %s\n", fmt);
            abort();
        }
        if (i + es > n) break;   /* a partial element at the end stays as it is */
        for (int a = 0, z = es - 1; a < z; a++, z--) {
            uint8_t t = b[i + a];
            b[i + a] = b[i + z];
            b[i + z] = t;
        }
        i += es;
    }
}

extern "C" void fe10_save_raw(void* stream, int n, const void* src, const char* fmt) {
    uint8_t stackbuf[0x400];
    uint8_t* tmp = n <= (int)sizeof(stackbuf) ? stackbuf : (uint8_t*)malloc(n);
    memcpy(tmp, src, n);
    fe10_swap_raw(tmp, n, fmt);
    streamWriteBytes(stream, n, tmp);
    if (tmp != stackbuf) free(tmp);
}

extern "C" void fe10_load_raw(void* stream, int n, void* dst, const char* fmt) {
    streamReadBytes(stream, n, dst);
    fe10_swap_raw(dst, n, fmt);
}
