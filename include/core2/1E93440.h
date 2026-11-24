#ifndef __CORE2_1E93440_H__
#define __CORE2_1E93440_H__

#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x6];
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 pad2E[0x2];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ u8 pad32[0x6];
    /* 0x38 */ u16 pad38_8 : 8;
    /* 0x38 */ u16 unk38_7 : 1;
    /* 0x38 */ u16 pad38_0 : 7;
    /* 0x3A */ u8 pad3A[0x2];
} unkStruct800BA198Entry;

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 pad6[0x1];
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB[0x1];
    s16 unkC[3];
    u8 pad12[0x18 - 0x12];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x53 - 0x30];
    u8 unk53;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60[3];
    f32 unk6C[3];
    f32 unk78;
    f32 unk7C;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    s16 unk84;
    s16 unk86;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    u8 padA6[0xA8 - 0xA6];
    u16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    s16 unkCE;
} unkStruct800BA198;

#include "core2/1E8DFA0.h"
#include "core2/1EC8070.h"
#include "ba/assets.h"

void func_800BA1D0(s32, f32*, f32*, s32);
void func_800BA22C(s32, s32);
int func_800BA28C(unkStruct800BA198*);
s32 func_800BA2C4(unkStruct800BA198*);
unkStruct800BA198* func_800BA2E8(s32);
void func_800BA3FC(s32, AssetId);
void func_800BA450(s32, s32, s32, s32, s32, s32, s32);
void func_800BA4D0(unkStruct800BA198*, s16);
void func_800BA544(unkStruct800BA198*, s32);
void func_800BA568(unkStruct800BA198*, s16);
void func_800BA594(unkStruct800BA198*, f32, f32);
void func_800BA5A8(s16*, s32);
void func_800BA5B0(unkStruct800BA198*, s32, s32);
void func_800BA5BC(unkStruct800BA198*, f32, f32);
void func_800BA5D0(s32, s16);
void func_800BA610(s32, s16, s16);
void func_800BA660(unkStruct800BA198*, s32, s16);
void func_800BA670(unkStruct800BA198*, s32);
void func_800BA6B0(s32, s16, s16, s16, s16, s16, s16);
void func_800BA714(unkStruct800BA198*, s16, s16);
void func_800BA730(unkStruct800BA198*, s16, s16, s16, s16);
void func_800BA75C(s32, f32*);
void func_800BA77C(s32, s16, s16, s16);
void func_800BA7C4(unkStruct800BA198*, f32, f32);
void func_800BA7FC(unkStruct800BA198*, f32, f32);
void func_800BA834(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
void func_800BA8F8(unkStruct800BA198*, f32, f32);
void func_800BA930(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
void func_800BA994(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
void func_800BAA60(unkStruct800BA198*, f32*, s16, s16);
void func_800BAB60(s32, u8*);
void func_800BAB80(s32, s32*); 
void func_800BABA0(unkStruct800BA198*, f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);

#endif // __CORE2_1E93440_H__
