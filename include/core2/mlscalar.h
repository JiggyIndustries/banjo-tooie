#ifndef __CORE2_MLSCALAR_H__
#define __CORE2_MLSCALAR_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"

#include <ultra64.h>

f32 ml_clamp_f(f32 value, f32 min, f32 max); // mlClamp()
s32 ml_clamp_i(s32, s32, s32);
f32 ml_clamp_abs_f(f32, f32);
f32 ml_max_f(f32, f32);
s32 ml_max_i(s32, s32);
void func_800F0EF0(s32, f32*);
f32 ml_quotient_fractional_f(f32, f32);
f32 func_800F101C(f32, f32);
f32 func_800F1074(f32 arg0, f32 arg1);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_mapRange_f(f32, f32, f32, f32, f32);
f32 ml_mapRangeUnsafe_f(f32 val, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_mapNormal_f(f32 value, f32 min, f32 max); // ml_interpolate_f
f32 func_800F122C(f32, f32, f32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
f32 func_800F130C(f32, f32, f32, f32, f32);
f32 ml_mapAbsRange_f(f32, f32 , f32, f32 , f32);
f32 ml_remainder_f(f32, f32);
f32 ml_min_f(f32, f32);
s32 ml_min_i(s32, s32);
f32 func_800F1434(f32);
f32 func_800F14AC(f32);
int ml_timer_update(f32* timer, f32 delta);
f32 func_800F15F8(f32, f32, f32);
s32 func_800F1660(f32, f32);
f32 func_800F1738(f32, f32, f32);
f32 ml_cos_deg(f32);
f32 ml_sin_rad(f32);

#endif // __CORE2_MLSCALAR_H__
