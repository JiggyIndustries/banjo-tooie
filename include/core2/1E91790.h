#ifndef __CORE2_1E91790_H__
#define __CORE2_1E91790_H__

#include "common.h"
#include "gc/newoption.h"

void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32 Transparency);
void graphics_setTextFont(s32 Font);
void graphics_setTextShaky(s32 shakiness);

void graphics_setTextPattern(s32 color);
void graphics_setTextScale(f32 size);
extern struct {
	u8 data[0x14];  // D_801282C0
	f32 value;
} D_801282C0;
extern s8 D_801282C1; 
extern s8 D_801282C2; 
extern s8 D_801282C3; //Transparency
extern s8 D_801282C4; //Shakiness
extern u8 D_801282C6; //Font
extern s8 D_801282C7;

extern s8 D_801282C9; //Pattern

extern f32 D_801282D4; //Size

#endif
