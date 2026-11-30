#ifndef __CORE2_DEPTHPROBE_H__
#define __CORE2_DEPTHPROBE_H__

#include "common.h"
#include "core2/viewport.h"
#include "core1/display_list.h"
#include "core2/gameloop.h"
#include "core2/viewsettings.h"
#include "core2/view.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/float_asm.h"
#include "ch/jiggygamenew.h"
#include "freelist.h"

void func_800E829C(void);
void func_800E82EC(void);
void func_800E86DC(void);
u8 func_800E8714(s32);
void func_800E87E0(u8);
void func_800E8830(u8, f32*);
void func_800E8870(u8, f32);
s16 func_800E88AC(u8, f32*);
s16 func_800E88E4(u8);
s16 func_800E8918(u8, s32, f32*, f32*);

#endif
