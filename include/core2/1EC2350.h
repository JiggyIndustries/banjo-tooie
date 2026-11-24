#ifndef __CORE2_1EC2350_H__
#define __CORE2_1EC2350_H__

#include "common.h"
#include "freelist.h"
#include "memory.h"
#include "core1/seqevent.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 padE[0x10 - 0xE];
    /* 0x10 */ ALKeyMap keyMap;
    /* 0x16 */ u8 pad16[0x18 - 0x16];
    /* 0x18 */ SndWaveTable unk18;
    /* 0xD4 */ u8 unkD4;
    /* 0xD5 */ u8 unkD5;
} unkStruct800E9320;

typedef struct {
    /* 0x00 */ u8 volume;
    /* 0x01 */ u8 pan;
    /* 0x02 */ u8 priority;
    /* 0x03 */ u8 pad3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ s16 bendRange;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x12 - 0x10];
} InstrumentEntry;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10[0x10];
} unkStruct800E8CB0;

#include "core1/1E29B60.h"
#include "core1/1E2A0E0.h"
#include "core2/1EAF950.h"
#include "core2/1EB2840.h"
#include "core2/1ECD170.h"

void func_800E8A60(void);
void func_800E8A68(void);
void func_800E8B04(void);
u8 func_800E8B74(u32);
void func_800E8C08(u8 a0);
s32 func_800E8C58(u8);
unkStruct800E8CB0* func_800E8CB0(u8);
void func_800E8CDC(u8);
void func_800E8D28(u8, f32);
void func_800E8D5C(u8, void*, s16);
void func_800E8DB0(u8, s32);
void func_800E8DE4(unkStruct800E8CB0*, f32);
void func_800E8E3C(unkStruct800E8CB0*);
void func_800E8E70(void*, s32, s32, s32);
ALADPCMloop* func_800E8F68(unkStruct800E9320*);
void func_800E8F8C(s32, s32, s32, s32);
s16 func_800E9048(void);
s16 func_800E9054(s32);
void func_800E9070(unkStruct800E9320*, s32);
void func_800E90A4(unkStruct800E9320*, s32);
unkStruct800E9320* func_800E90D8(s32, s32, s32);
unkStruct800E9320* func_800E9300(s32, s32);
unkStruct800E9320* func_800E9320(s32, s32);
void func_800E9340(InstrumentEntry*, s32, s32);
InstrumentEntry* func_800E93AC(s32);
void func_800E93CC(s32);
void func_800E9438(s32);
void func_800E94E4(void);
void func_800E9574(void);
void func_800E95AC(u32, s32);
void func_800E96B0(s32);
#endif
