#ifndef __BA_SWIM__
#define __BA_SWIM__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/fpctrl.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/swim.h"
#include "ba/yaw.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/stepfx.h"
#include "core2/abilityprogress.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

s32 baswim_entrypoint_0(void);
s32 _baswim_entrypoint_1(PlayerState*);
s32 _baswim_entrypoint_2(PlayerState*);
s32 _baswim_entrypoint_3(PlayerState*);
void _baswim_entrypoint_4(PlayerState*);
void _baswim_entrypoint_5(PlayerState*);
void _baswim_entrypoint_6(PlayerState*, s32);
void _baswim_entrypoint_7(PlayerState*, s32, s32);
void _baswim_entrypoint_8(PlayerState*, f32);
void _baswim_entrypoint_9(PlayerState*, f32);
void _baswim_entrypoint_10(PlayerState*, f32);
void _baswim_entrypoint_11(PlayerState*);
void _baswim_entrypoint_12(PlayerState*);
void _baswim_entrypoint_13(PlayerState*);
f32 _baswim_entrypoint_14(PlayerState*);

#endif // __BA_SWIM__
