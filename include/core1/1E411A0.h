#ifndef __CORE1_1E411A0_H__
#define __CORE1_1E411A0_H__

#include "common.h"
#include "core1/seqevent.h"
#include "core1/1E38970.h"
#include "core1/1E38AA0.h"
#include "core1/1E3DEF0.h"
#include "core1/1E3E710.h"
#include "core1/1E3EDE0.h"
#include "core1/1E42810.h"
#include "core1/1E440D0.h"
#include "core2/1EC2350.h"

typedef struct SeqVoiceState {
    /* 0x00 */ struct SeqVoiceState* next;
    /* 0x04 */ SndHandle voice;
    /* 0x20 */ unkStruct800E9320* sound;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s32 envEndTime;
    /* 0x2C */ f32 pitch;
    /* 0x30 */ f32 vibrato;
    /* 0x34 */ u8 envGain;
    /* 0x35 */ u8 channel;
    /* 0x36 */ u8 key;
    /* 0x37 */ u8 velocity;
    /* 0x38 */ u8 envPhase;
    /* 0x39 */ u8 phase;
    /* 0x3A */ u8 tremelo;
    /* 0x3B */ u8 flags;
    /* 0x3C */ void* unk3C;
    /* 0x40 */ void* unk40;
} SeqVoiceState;

void func_80029670(SeqPlayer*, SndHandle*);
void func_8002976C(SeqPlayer*, SndHandle*, s32);
u8 func_800298E4(SeqPlayer*, SndHandle*, s32);
SeqVoiceState* func_80029A04(SeqPlayer*, u8, u8, u8, unkStruct800E9320*);
SeqVoiceState* func_80029B18(SeqPlayer*, u8, u8);
unkStruct800E9320* func_80029BA0(SeqPlayer*, u8, u8, u8);
s16 func_80029D54(SeqVoiceState*, SeqPlayer*);
u8 func_80029E64(SeqVoiceState*, SeqPlayer*);
s32 func_80029F5C(SeqVoiceState*, s32);
u8 func_80029FA0(SeqVoiceState*, SeqPlayer*);
void func_8002A024(SeqPlayer*, void*);
void func_8002A0CC(SeqPlayer*);
void func_8002A318(SeqPlayer*, s32, s32);
void func_8002A6A4(SeqPlayer*, SeqVoiceState*);
void func_8002A7E0(SndHandle*, f32);
void func_8002A890(SndHandle*, u8);
ReverbFx *func_8002A940(s16);
PoleFilter* func_8002A9B8(s16);
void func_8002AA30(ReverbFx *, s16, s32 *);
void func_8002AA74(PoleFilter*, s16, s32 *);

#endif
