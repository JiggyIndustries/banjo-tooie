#ifndef __CORE2_1ED3900_H__
#define __CORE2_1ED3900_H__

#include "common.h"
#include "memory.h"
#include "core2/1EB2840.h"
#include "core2/1EB45C0.h"
#include "sc/infobar.h"
#include "core2/1E831D0.h"

void func_800FA010(void);
void func_800FA240(s32, s32);
void func_800FA2C0(void);
void hudSlots_draw(GraphicsBuffers*);
void func_800FA660(void);
void func_800FA6B8(s32, u32, u32);
//Draw Item Tag
s32 func_800FA708(u32 amount, s32 positionSlot, s32 icon, u32 style);
s32 func_800FA818(s32, s32);
int func_800FA874(s32, s32);
s32 func_800FA8E8(s32, s32);
int func_800FA934(s32, s32);
void func_800FA9B4(s32, u32);
void func_800FA9F4(s32, s32);
void func_800FAA34(s32);
void func_800FAA74(s32);
s32 func_800FAAB4(s32,s32);

#endif
