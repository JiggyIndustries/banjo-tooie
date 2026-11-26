#ifndef __CORE2_1E8D2C0_H__
#define __CORE2_1E8D2C0_H__

#include "common.h"
#include "memory.h"
#include "core1/heap.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
} Unk800B42FCEntry;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ Unk800B42FCEntry unk4;
} Unk800B42FC;

Unk800B42FCEntry *func_800B39D0(Unk800B42FC* pool, s32 index);
void func_800B39E8(Unk800B42FC* pool);
void func_800B3A40(Unk800B42FC* pool, Unk800B42FCEntry* prev, s32 index, s32 count);
void func_800B3B08(Unk800B42FC* pool, s32 index, s32 count);
void func_800B3B8C(Unk800B42FC* pool, Unk800B42FCEntry* node, Unk800B42FCEntry* prev, s32 count);
Unk800B42FCEntry *func_800B3BDC(Unk800B42FC* pool, Unk800B42FCEntry* prev);
Unk800B42FCEntry* func_800B3C40(Unk800B42FC** poolp, s32 index, s32 count);
void* func_800B3CDC(Unk800B42FC** poolp, Unk800B42FCEntry* handle);
void func_800B3EDC(Unk800B42FC** poolp, s32 arg1);
void func_800B3FD0(Unk800B42FC** poolp, Unk800B42FCEntry* handle, s32 index);
s32 func_800B4134(Unk800B42FC** poolp, Unk800B42FCEntry* handle);
void func_800B422C(Unk800B42FC** poolp, Unk800B42FCEntry* handle);
void func_800B4290(Unk800B42FCEntry* handle);
void* func_800B42A0(Unk800B42FC* pool, Unk800B42FCEntry* handle);
void func_800B42DC(Unk800B42FC *arg0);
Unk800B42FC* func_800B42FC(s32 size, s32 count);
void func_800B4354(Unk800B42FC** poolp);
s32 func_800B4374(Unk800B42FC* pool);

#endif
