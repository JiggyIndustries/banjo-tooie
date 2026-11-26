#ifndef __SU_COASTERFLYDATA_H__
#define __SU_COASTERFLYDATA_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s16 sound;
    /* 0x02 */ s16 volume;
    /* 0x04 */ s16 pitch;
    /* 0x06 */ s16 time;
} CoasterFlyKindSound;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ CoasterFlyKindSound unk4[4];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
} CoasterFlyData;

s32 _sucoasterflydata_entrypoint_0(Actor*);
CoasterFlyData* _sucoasterflydata_entrypoint_1(s32);
void* _sucoasterflydata_entrypoint_2(u32, s32*);
s32 _sucoasterflydata_entrypoint_3(u32);
s32 _sucoasterflydata_entrypoint_4(u32);
s32 _sucoasterflydata_entrypoint_5(u32);

#endif
