#ifndef __CORE2_VIEWSETTINGS_H__
#define __CORE2_VIEWSETTINGS_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/vimgr.h"
#include "core2/gameloop.h"
#include "core2/screenfade.h"
#include "core2/view.h"
#include "core2/ml.h"
#include "core2/float_asm.h"
#include "core2/mlmtxf.h"

void func_800C4B90(s32, f32, f32);
s32 func_800C4C34(s32, f32*, f32*, s32*);
void func_800C4E58(s32, f32*, f32*);
void func_800C5008(s32, f32*, f32*);
f32 func_800C5190(s32);
void func_800C51A4(s32, f32);
s32 func_800C52F4(s32, s32);
s32 func_800C53EC(s32, s32);
void func_800C5464(void);
void func_800C54CC(s32, f32, f32);
void func_800C54F0(s32);
void func_800C5668(s32, Gfx**);

#endif