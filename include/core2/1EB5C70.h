#ifndef __CORE2_1EB5C70_H__
#define __CORE2_1EB5C70_H__

#include "common.h"
#include "core1/1E2A0E0.h"
#include "core1/1E36640.h"
#include "core2/1EC2350.h"

struct SndState;
struct unkStructD_80128B08;

void func_800DC380(void);
void func_800DC3D4(s32, f32, u16, u8, u8, struct unkStructD_80128B08 *);
void func_800DC42C(struct SndState *, f32);
void func_800DC454(struct SndState *, u16);
void func_800DC48C(struct SndState *, s32);
void func_800DC4B0(struct SndState *, s32);
void func_800DC4D4(struct SndState *);
s32 func_800DC548(s32, s32);

#endif
