#ifndef __CORE2_VPDEFRAG_H__
#define __CORE2_VPDEFRAG_H__

#include "common.h"
#include "ba/anim.h"
#include "ba/key.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"

struct VpModule;

typedef struct {
    s32 unk0;
    void* unk4;
} Struct_800F9F90_Entry;

typedef struct {
    u8 pad0[0x8];
    Struct_800F9F90_Entry unk8[1];
} Struct_800F9F90;

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
} Struct_800F9F90_Info;

struct VpModule *func_800F9F90(Struct_800F9F90* arg0, Struct_800F9F90_Info* arg1);

#endif
