#ifndef __TYPES_H__
#define __TYPES_H__

#include <ultra64.h>

#define SQ(x) ((x) * (x))

#define ARRLEN(x) ((s32)(sizeof(x) / sizeof(x[0])))

// IDO has no <stdint.h>; its pointers are 32 bits.
#ifdef __sgi
typedef u32 uintptr_t;
typedef s32 intptr_t;
#else
#include <stdint.h>
#endif

#define offsetof(type, member) \
    ((size_t)&((type*)0)->member)

#define UNUSED

// The matching build keeps the original's undefined behavior where its code depends on it. With
// AVOID_UB defined, each case becomes defined code that does the same thing. NON_MATCHING
// selects plain C in place of code that is only there to reproduce the ROM's bytes.

// A function declared to return a value that it never sets: its callers' code depends on the
// declaration.
#ifdef AVOID_UB
#define BAD_RETURN(type) void
#else
#define BAD_RETURN(type) type
#endif

#endif
