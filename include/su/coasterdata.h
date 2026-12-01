#ifndef __SU_COASTERDATA_H__
#define __SU_COASTERDATA_H__

#include "common.h"

typedef struct {
    /* 0x00 */ s16 sound;
    /* 0x02 */ s16 volume;
    /* 0x04 */ s16 pitch;
    /* 0x06 */ s16 time;
} CoasterKindSound;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ CoasterKindSound unk4[7];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u16 unk4A;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ u8 pad5A[0x2];
} CoasterData;

s32 _sucoasterdata_entrypoint_0(Actor*);
CoasterData* _sucoasterdata_entrypoint_1(s32);
s32 _sucoasterdata_entrypoint_2(u32);
s32 _sucoasterdata_entrypoint_3(u32);
s32 _sucoasterdata_entrypoint_4(u32);
void* _sucoasterdata_entrypoint_5(u32, PropId, s32*);

#endif
