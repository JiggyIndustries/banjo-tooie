#include "core2/1EB2840.h"


// D_8012C760
f32 s_dTimeReal_sec;
// D_8012C764
u32 s_dTimeReal_frames;
// Unused; nothing reads these two floats.
f32 D_8012C768[2];
// func_800D8F50
void time_setDeltaReal_sec(f32 arg0)
{
    if (arg0 < 0.050000004f)
    {
        s_dTimeReal_sec = arg0;
        return;
    }
    s_dTimeReal_sec = 0.050000004f;
}

// func_800D8F84
void time_reset(void) {
    s_dTimeReal_sec = 0.01f;
    s_dTimeReal_frames = 0;
}

// func_800D8FA0
void time_setDeltaReal_frames(s32 arg0)
{
    s_dTimeReal_frames = ml_clamp_i(arg0, 1, 0xF);
    time_setDeltaReal_sec((s32)s_dTimeReal_frames * 0.016666668f);
}

// func_800D8FEC
s32 time_getDeltaReal_frames(void)
{
	return s_dTimeReal_frames;
}
//Get Gamespeed
f32 time_getDelta(void)
{
	return s_dTimeReal_sec;
}

// time_getDeltaRealUnclamped?
f32 func_800D9004(void)
{
    return (s32)s_dTimeReal_frames * 0.016666668f;
}

// func_800D902C
f32 time_getDelta_frames(void) {
    return time_getDelta() * 30.0f;
}

// func_800D9058
s32 time_secondsToFrames(f32 arg0)
{
    return (s32)(arg0 * 30.0f);
}

s32 timer_reachedZero(f32* timer)
{
    return ml_timer_update(timer, time_getDelta());
}

s32 timer_reachedZero_dupe(f32* timer)
{
    if (*timer > 0.0f)
    {
        return ml_timer_update(timer, time_getDelta());
    }
    *timer = 0.0f;
    return TRUE;
}

s32 timer_reachedValueDec(f32* timer, f32 arg1)
{
    *timer -= time_getDelta();
    if (*timer < arg1)
    {
        *timer = arg1;
        return TRUE;
    }
    return FALSE;
}

// func_800D9154
s32 timer_reachedZeroRepeating(f32* timer, f32 arg1)
{

    *timer -= time_getDelta();
    if (*timer < 0.0f)
    {
        *timer = *timer + arg1;
        return TRUE;
    }
    return FALSE;
}

f32 timer_countUp(f32* timer)
{
    *timer += time_getDelta();
    return *timer;
}

s32 timer_reachedValueInc(f32* timer, f32 timerLength)
{
    if (timerLength < timer_countUp(timer))
    {
        *timer = timerLength;
        return TRUE;
    }
    return FALSE;
}