#ifndef __CORE2_LIGHTSET_H__
#define __CORE2_LIGHTSET_H__

#include "common.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s32 unkC[3];
    /* 0x18 */ f32 unk18;
} Unk800B3310Entry;

typedef struct LightSet {
    /* 0x00 */ s32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Unk800B3310Entry* end;
    /* 0x14 */ Unk800B3310Entry* limit;
    /* 0x18 */ Unk800B3310Entry entries[];
} LightSet;

#include "memory.h"
#include "core2/vtx/gclights.h"
#include "core2/ml.h"

LightSet* func_800B3310(s32);
void func_800B3370(LightSet*);
Unk800B3310Entry* func_800B3390(LightSet*, f32);
s32 func_800B3494(LightSet*, f32*, f32);
s32 func_800B36C0(LightSet*, f32*, s32*, f32);
void func_800B3748(LightSet*);
s32 func_800B3784(LightSet*);
void func_800B37A4(LightSet*, Unk800B3310Entry**, Unk800B3310Entry**);
void func_800B37B8(LightSet*, s32*);
void lightset_copy(LightSet*, LightSet*);
void func_800B388C(LightSet*, s32);
void func_800B38A8(LightSet*, s32*);
void func_800B38C8(LightSet*);
LightSet* func_800B38E8(LightSet*);

#endif
