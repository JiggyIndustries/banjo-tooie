#ifndef __CORE2_FONT_PRINT_H__
#define __CORE2_FONT_PRINT_H__

#include "common.h"
#include "core2/sprite/render.h"
#include "core2/1E8A640.h"
#include "core2/particle/particleemittermanager.h"
#include "core2/font.h"
#include "core2/asset.h"
#include "core2/rand.h"
#include "core2/string.h"
#include "fx/leaves.h"
#include "fx/rain.h"
#include "vector.h"
#include "core2/fx/weather_snow.h"
#include "core2/renderstate.h"
#include "core2/particle/emitterpool.h"
#include "core2/fx/weather.h"

void func_800B4428(void);
void func_800B43E0(void);
void func_800B5DD4(void);
void func_800B5DF4(void);
void func_800B5DFC(void);
void graphics_freeSimpleText(void);
void graphics_defragSimpleText(void);
s32 func_800B5E74(char);
void func_800B62CC(GraphicsBuffers*, char, f32*, f32*, f32);
void func_800B7448(GraphicsBuffers*);
void func_800B7A98(void);
void graphics_setSimpleTextKern(s32);
void graphics_setSimpleTextScale(f32);

#endif // __CORE2_FONT_PRINT_H__
