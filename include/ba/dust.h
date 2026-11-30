#ifndef __BA_DUST_H__
#define __BA_DUST_H__

#include "common.h"

#include "fx/dlsmoke.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "core1/trig.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "ba/stepfx.h"
#include "core2/particle/particle.h"
#include "core2/rand.h"
#include "core2/ml.h"

void _badust_entrypoint_1(PlayerState *self);
void _badust_entrypoint_2(PlayerState*, f32 *, f32*, f32, f32, f32);
void _badust_entrypoint_3(PlayerState *self, f32, f32);
void _badust_entrypoint_5(PlayerState *self, f32, f32);
void _badust_entrypoint_7(PlayerState *self);
void _badust_entrypoint_8(PlayerState*);
void _badust_entrypoint_9(PlayerState *self);
void _badust_entrypoint_10(PlayerState *, f32);
void _badust_entrypoint_11(PlayerState*);
void _badust_entrypoint_12(PlayerState*, s32);
void _badust_entrypoint_13(PlayerState*);

#endif
