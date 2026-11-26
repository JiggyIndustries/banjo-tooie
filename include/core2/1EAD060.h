#ifndef __CORE2_1EAD060_H__
#define __CORE2_1EAD060_H__

#include "common.h"
#include "core2/1EA9160.h"

#include "vector.h"
#include "core2/1EA0690.h"
#include "core2/1ECE0B0.h"
#include "core2/1EAAD80.h"
#include "gl/savegame.h"

typedef struct {
    u8 unk0;
    u8 pad1[3];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} unkStruct800D3B6C;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    void (*unk4)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
} unkStruct800D3BC8;

typedef struct {
    s8  unk0;
    s8  unk1;
    u8  unk2;
    u8  unk3;
    s8  unk4;
    s8  unk5;
    s16 unk6;
    s8  unk8;
    u8  unk9;
    u8  unkA;
    u8  unkB;
} unkStruct8012B3F0;

void func_800D37D4(void);
void func_800D37FC(void);
void func_800D389C(void);
s32 func_800D3934(void);
s32 func_800D3948(void);
s32 func_800D395C(void);
void func_800D3970(void);
void func_800D39A8(void);
void func_800D39D0(s32);
void func_800D39DC(s32);
void func_800D3A14(s32);
void func_800D3A20(s32);
void func_800D3A54(s32, s32);
void func_800D3A88(void);
void func_800D3AF0(s32);
void func_800D3B24(void);
u8 func_800D3B60(void);
void func_800D3B6C(s32, void (*)(), s32, s32, s32);
void func_800D3BC8(unkStruct800D3BC8*);
void func_800D3C70(void);
void func_800D3CF8(s32);
u8 func_800D3D04(void);
void func_800D3D10(s32);
u8 func_800D3D1C(void);
s32 func_800D3D28(void);
s32 func_800D3D58(void);
s32 func_800D3DA4(s32);
void func_800C7010(void);
void func_800D37C0(s32);

#endif // __CORE2_1EAD060_H__
