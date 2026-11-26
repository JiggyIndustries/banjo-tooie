#ifndef __CORE2_1EC9740_H__
#define __CORE2_1EC9740_H__

#include "common.h"
#include "core2/1EC8070.h"

void func_800F0410(f32*, f32*, f32*);
void ml_vec3f_interpolate(f32*, f32*, f32*, f32);
int ml_vec3f_inside_box_vec3f(f32*, f32*, f32*);
int position_isWithinRangeOf(f32*, f32, f32[3]);
int func_800F0008(f32*, f32, f32*, f32);
int ml_vec3f_within_horizontal_distance(f32*, f32, f32*);
int func_800F00A4(f32*, f32, f32, f32, f32*);
void func_800F018C(f32*, f32*, f32*, f32*);
void func_800F03AC(f32*, f32*, f32*, f32*);
void func_800F0524(f32*, f32*, f32*);
void func_800F059C(f32*, f32*, f32*);
s32 func_800F0734(f32*, f32*, f32*, f32, f32, f32*, f32*);
s32 func_800F0AA4(f32*, f32*, f32*, f32*);
s32 func_800F0BD0(f32*, f32*, f32, f32);
f32 func_800F0C68(f32 *, f32*, f32, f32);
s32 func_800F0CB4(f32*, f32*, f32*, f32*);

#endif 
