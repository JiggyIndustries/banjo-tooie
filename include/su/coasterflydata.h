#ifndef __SU_COASTERFLYDATA_H__
#define __SU_COASTERFLYDATA_H__

#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x26];
} CoasterFlyData;

s32 _sucoasterflydata_entrypoint_0(Actor*);
CoasterFlyData* _sucoasterflydata_entrypoint_1(s32);
void* _sucoasterflydata_entrypoint_2(u32, s32*);
s32 _sucoasterflydata_entrypoint_3(u32);
s32 _sucoasterflydata_entrypoint_4(u32);
s32 _sucoasterflydata_entrypoint_5(u32);

#endif
