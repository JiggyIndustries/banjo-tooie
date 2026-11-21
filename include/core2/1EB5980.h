#ifndef __CORE2_1EB5980_H__
#define __CORE2_1EB5980_H__

#include "common.h"

f32 rand_f(void);
u8 rand_iBounded(s32, s32);
//Randomize Float
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
void rand_setInitSeed();

#endif // __CORE2_1EB5980_H__
