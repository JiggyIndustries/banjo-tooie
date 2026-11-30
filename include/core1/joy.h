#ifndef __CORE1_JOY_H__
#define __CORE1_JOY_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/joy.h"
#include "core2/rand.h"
#include "core2/demo.h"
#include "core2/time.h"
#include "gl/record.h"
#include "threads.h"

void controller_copyFaceButtons(s32, s32[6]);
void controller_copyFaceButtonsPrimary(s32, s32[6]);
s32 controller_getHeldFramesForCombo(s32, s32);
void controller_copySideButtons(s32, s32[3]);
void controller_copySideButtonsPrimary(s32, s32[3]);
s32 controller_getStartButton(s32);
//Is Pause Button Pressed
s32 func_80015FA0(s32);
void controller_copyDpadButtons(s32, s32[4]);
void controller_copyJoystick(s32, f32*);
void joy_update(void);
void joy_thread_init(void);
u8 controller_getError(void);
u8 controller_isConnected(s32);
void joy_reset(void);
OSMesgQueue* si_getReplyQueue(void);
void func_80016934(s32);
s32 func_80016A74(s32, f32*);
//Get Number of Frames button held for
s32 controller_getHeldFrames(s32, s32);
s32 func_80016B54(s32, s32);
void joy_setControllerCount(s32);

#endif
