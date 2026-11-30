#ifndef __CORE2_FONT_TEXT_H__
#define __CORE2_FONT_TEXT_H__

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
