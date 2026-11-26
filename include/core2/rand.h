#ifndef __CORE2_RAND_H__
#define __CORE2_RAND_H__

#include "common.h"

s32 rand_i(void);
f32 rand_f(void);
s32 rand_iBounded(s32, s32);
//Randomize Float
f32 rand_fBounded(f32, f32);
f32 rand2_f(void);
s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);
int rand_percentChance(f32);
int rand2_percentChance(f32);
void rand_setInitSeed(void);
void rand_setSeed(s32);
void rand_saveCurrentSeed(void);
void rand_restoreCurrentSeed(void);
#endif // __CORE2_RAND_H__
