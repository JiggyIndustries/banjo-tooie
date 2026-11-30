#ifndef __CORE2_FONT_H__
#define __CORE2_FONT_H__

#include "common.h"
#include "core2/1E8A640.h"
#include "core2/reflection.h"
#include "core2/gccube.h"
#include "core2/asset.h"
#include "core2/viewport.h"
#include "core2/string.h"
#include "core2/cubeprop.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "gc/cubeDll.h"

struct CubeDll;

s32 func_800D2F20(void);
void func_800D3104(GraphicsBuffers *, struct CubeDll *);
void func_800D34A0(void);
unkStruct800B0D58* func_800D3524(s32);
s32 func_800D3574(s32);
s32 func_800D35BC(s32);
s32 func_800D35D0(s32, s32);
void func_800D36A8(void);
s32 func_800D36C4(s32, s32);
s32 func_800D3724(s32);

#endif
