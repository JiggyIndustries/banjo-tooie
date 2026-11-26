#ifndef __CORE1_1E36640_H__
#define __CORE1_1E36640_H__

#include "common.h"
#include "core1/1E38970.h"
#include "core1/1E389F0.h"
#include "core1/1E38AA0.h"
#include "core1/1E3DEF0.h"
#include "core1/1E3E910.h"
#include "core1/1E3ECA0.h"
#include "core1/seqevent.h"
#include "core2/1EC2350.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ ALHeap* unkC;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 pad12[0xE];
} unkStructD_8012C800;

typedef struct SndState {
    /* 0x00 */ struct SndState* next;
    /* 0x04 */ struct SndState* prev;
    /* 0x08 */ unkStruct800E9320* sound;
    /* 0x0C */ SndHandle voice;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ struct SndState** unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 unk42;
    /* 0x43 */ u8 unk43;
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 unk45;
} SndState;

void func_8001EB10(unkStructD_8012C800*);
u8 func_80020760(SndState*);
SndState* func_80020790(s16, u16, u8, f32, u8, u8, SndState**);
void func_80020A60(SndState*);
void func_80020C08(SndState*, s16, s32);
void func_80020D80(AudioSynth *, ALSynConfig*);

#endif
