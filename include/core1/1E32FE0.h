#ifndef __CORE1_1E32FE0_H__
#define __CORE1_1E32FE0_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/1EB93C0.h"
#include "core2/1EBA250.h"

void func_8001B4B0(void);
void func_8001B50C(void);
void func_8001B518(s32);
s16 handle_alloc(s32, s32);
void* handle_realloc(s16, s32);
void handle_free(s16);
void* handle_getPointer(s16);
s32 handle_getSize(s16);
void func_8001B7F0(s16, u8, s32);

#endif
