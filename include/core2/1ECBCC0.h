#ifndef __CORE2_1ECBCC0_H__
#define __CORE2_1ECBCC0_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1EC8070.h"

void func_800F23D0(MtxF*, f32[3], f32[3]);
void func_800F24D0(MtxF*, f32[3], f32[3]);
void func_800F274C(MtxF*);
void func_800F293C(MtxF*, MtxF*);
void func_800F2984(f32[4][4], LookAt*, f32[3], f32[3], f32[3]);
void func_800F2C1C(MtxF*, f32[3]);
void func_800F2D34(MtxF *, f32[4], f32[4]);
void ml_vec3i_copy_dupe(s32[3], s32[3]);
void ml_vec4i_copy(s32[4], s32[4]);
void func_800F2EA0(u8[3], u8[3]);
void func_800F2EBC(u8[4], u8[4]);
void func_800F2EE0(s32*, u8*);
void func_800F2EFC(s32*, u8*);
void func_800F2F20(u8*, s32*);
void func_800F2F3C(u8*, s32*);
void func_800F2F60(s32[3], s32[3], f32);
void func_800F2FD0(u8*, u8*, f32);
void func_800F31DC(s32*, s32, s32, s32);
void func_800F31EC(u8*, s32, s32, s32);
void func_800F31FC(u8*, s32, s32, s32, s32);
s32 func_800F3214(s32[3], s32[3], s32[3], f32);
s32 func_800F3320(u8*, u8*, u8*, f32);
int func_800F36D4(s32[3], s32[3]);
int ml_vec4i_isEqual(s32[4], s32[4]);
#endif
