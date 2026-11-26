#ifndef __CORE2_1EB2840_H__
#define __CORE2_1EB2840_H__

#include <ultra64.h>
#include "core2/1ECA640.h"

void time_setDeltaReal_sec(f32);
void time_reset(void);
void time_setDeltaReal_frames(s32);
s32 time_getDeltaReal_frames(void);
f32 time_getDelta(void); //time_getDelta()
f32 func_800D9004(void);
f32 time_getDelta_frames(void);
s32 time_secondsToFrames(f32);
s32 timer_reachedZero(f32*);
s32 timer_reachedZero_dupe(f32*);
s32 timer_reachedValueDec(f32*, f32);
s32 timer_reachedZeroRepeating(f32*, f32);
f32 timer_countUp(f32*);
s32 timer_reachedValueInc(f32*, f32);

#endif // __CORE2_1EB2840_H__
