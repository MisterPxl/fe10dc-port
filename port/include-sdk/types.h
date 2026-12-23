/* Host copy of lib/ogws/include/types.h for the SDK sources fe10_host compiles from lib/
   (docs/port/P3_BOOT.md 1): u32/s32 are 32-bit (the original uses long, 64-bit on LP64). */
#ifndef TYPES_H
#define TYPES_H

#ifdef __cplusplus
#include <cstdarg>
#include <cstddef>
#include <new>
#else
#include <stdarg.h>
#include <stddef.h>
#endif
#include <stdint.h>   /* uintptr_t (MEM/mem_heapCommon.h): glibc's <string.h> does not bring it as macOS' does */

#include <decomp/compat.h>
#include <decomp/decomp.h>
#include <decomp/lang.h>

#include <macros.h>

typedef unsigned long long u64;
typedef signed long long s64;

typedef unsigned int u32;
typedef signed int s32;

typedef unsigned short u16;
typedef signed short s16;

typedef unsigned char u8;
typedef signed char s8;

typedef float f32;
typedef double f64;

typedef int UNKWORD;
typedef void UNKTYPE;

enum { FALSE, TRUE };
typedef int BOOL;

typedef void (*funcptr_t)(void);

#endif
