#ifndef __CORE2_FX_WEATHER_SNOW_H__
#define __CORE2_FX_WEATHER_SNOW_H__

#include "common.h"
#include "core2/sfx/source.h"
#include "gc/newoption.h"
#include "core1/init.h"
#include "core1/heap.h"
#include "core1/mlmtx.h"
#include "ba/activeplayer.h"
#include "core2/gameloop.h"
#include "core2/sprite/sprite.h"
#include "core2/1E8A640.h"
#include "core2/font.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/viewport.h"
#include "core2/string.h"
#include "core2/ml.h"
#include "memory.h"

typedef struct {
	/* 0x00 */ f32 unk0[3];
	/* 0x0C */ f32 unkC[3];
} Struct_80127128_1;

typedef struct {
	/* 0x00 */ f32 unk0[3];
	/* 0x0C */ f32 unkC[3];
	/* 0x18 */ u8 unk18;
	/* 0x1C */ Struct_80127128_1* unk1C;
} Struct_80127128_0;

typedef struct {
	/* 0x00 */ u8 pad0[0xC];
	/* 0x0C */ f32 unkC[3];
} Struct_80127128_2;

typedef struct {
	/* 0x00 */ Struct_80127128_0* unk0;
	/* 0x04 */ s32 unk4;
	/* 0x08 */ u8 pad8[4];
	/* 0x0C */ s32 unkC;
	/* 0x10 */ f32 unk10[3];
	/* 0x1C */ f32 unk1C;
	/* 0x20 */ f32 unk20[3];
	/* 0x2C */ f32 unk2C[3];
	/* 0x38 */ f32 unk38[3];
	/* 0x44 */ f32 unk44[3];
	/* 0x50 */ f32 unk50;
	/* 0x54 */ Gfx* unk54;
	/* 0x58 */ Struct_80127128_2* unk58;
} Struct_80127128;

void func_800B7F14(GraphicsBuffers*);
void func_800B80D0(GraphicsBuffers*);
void func_800B811C(GraphicsBuffers*);
unkStruct800B0D58* func_800B8148(char*);
s32 graphics_drawGlyph(GraphicsBuffers*, s32, s32, char);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32 Transparency);
void graphics_setTextFont(s32 Font);
void graphics_setTextShaky(s32 shakiness);
void func_800B8CB0(s32);
void graphics_setTextColors(u8, u8, u8);
void graphics_setTextPattern(s32 pattern);
void graphics_setTextScale(f32 size);
s32 func_800B8CFC(char*);
void graphics_drawChar(GraphicsBuffers*, s32, s32, char);
void graphics_drawString(GraphicsBuffers*, s32, s32, char*);
void func_800B8FE0(void);
void func_800B8FEC(void);
void func_800B9038(void);
void func_800B90C8(void);
void func_800B90E8(void);
void func_800B9170(void);
void func_800B956C(void);
s32 func_800B97A4(Gfx**, Mtx**, f32[3]);

typedef struct {
	u8 red;
	u8 green;
	u8 blue;
	u8 alpha; //Transparency
	u8 shaky; //Shakiness
	u8 unk5; //
	u8 font; //Font
	u8 unk7;
	u8 unk8;
	u8 pattern; //Pattern
	u8 unkA;
	u8 unkB;
	u8 unkC;
	u8 unkD;
	u8 unkE;
	u8 unkF;
	s32 unk10;
	f32 size; //Size
} TextState;

extern TextState D_801282C0;

#endif
