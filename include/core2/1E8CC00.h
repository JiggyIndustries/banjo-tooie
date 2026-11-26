#ifndef __CORE2_1E8CC00_H__
#define __CORE2_1E8CC00_H__

#include "common.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s32 unkC[3];
    /* 0x18 */ f32 unk18;
} Unk800B3310Entry;

typedef struct Unk800B3310 {
    /* 0x00 */ s32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Unk800B3310Entry* end;
    /* 0x14 */ Unk800B3310Entry* limit;
    /* 0x18 */ Unk800B3310Entry entries[];
} Unk800B3310;

#include "memory.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC8070.h"

Unk800B3310* func_800B3310(s32);
void func_800B3370(Unk800B3310*);
Unk800B3310Entry* func_800B3390(Unk800B3310*, f32);
s32 func_800B3494(Unk800B3310*, f32*, f32);
s32 func_800B36C0(Unk800B3310*, f32*, s32*, f32);
void func_800B3748(Unk800B3310*);
s32 func_800B3784(Unk800B3310*);
void func_800B37A4(Unk800B3310*, Unk800B3310Entry**, Unk800B3310Entry**);
void func_800B37B8(Unk800B3310*, s32*);
void func_800B37E4(Unk800B3310*, Unk800B3310*);
void func_800B388C(Unk800B3310*, s32);
void func_800B38A8(Unk800B3310*, s32*);
void func_800B38C8(Unk800B3310*);
Unk800B3310* func_800B38E8(Unk800B3310*);

#endif
