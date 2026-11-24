#ifndef __SU_COASTERDATA_H__
#define __SU_COASTERDATA_H__

#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x48];
    u16 unk4A;
    u8 pad4C[0x10];
} CoasterData;

s32 _sucoasterdata_entrypoint_0(Actor*);
CoasterData* _sucoasterdata_entrypoint_1(s32);
s32 _sucoasterdata_entrypoint_2(u32);
s32 _sucoasterdata_entrypoint_3(u32);
s32 _sucoasterdata_entrypoint_4(u32);
void* _sucoasterdata_entrypoint_5(u32, s32, s32*);

#endif
