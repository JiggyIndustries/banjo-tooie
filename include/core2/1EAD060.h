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
    s8  unk0; // the file to load at the next game start, or -1
    s8  file; // the loaded file, or -1
    u8  unk2;
    u8  unk3;
    s8  unk4;
    s8  unk5;
    s16 putAsideHandle;
    s8  unk8;
    u8  putAsideState; // 0 none, 1 asked for, 2 put aside, 3 to bring back
    u8  unkA;
    u8  unkB;
} unkStruct8012B3F0;

void func_800D37D4(void);
void gameState_load(void);
void gameState_save(void);
s32 game_isBottlesRevenge(void);
s32 game_isMultiplayer(void);
s32 game_isReplayMinigame(void);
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
s32 gameState_requestPutAside(void);
s32 gameState_requestBringBack(void);
s32 func_800D3DA4(s32);
void func_800C7010(void);
void func_800D37C0(s32);

#endif // __CORE2_1EAD060_H__
