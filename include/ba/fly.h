#ifndef __BY_FLY_H__
#define __BY_FLY_H__

#include <ultra64.h>

#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/motor.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"

#include "bs/state.h"

#include "ba/fpctrl.h"
#include "ba/egg/fire.h"

#include "nc/ba/fly.h"

#include "gc/statusDll.h"

#include "su/inv.h"

#include "core1/trig.h"

#include "core2/anctrl.h"

#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/groundprobe.h"
#include "ba/iFrame.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/sfx/source.h"
#include "core2/view.h"
#include "core2/nc/camera_motor2.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/nc/dynamicCamera.h"

// Code
void _bafly_entrypoint_1(PlayerState*, f32 *, f32 *, f32);
s32 _bafly_entrypoint_2(PlayerState*);
u8 bafly_entrypoint_3(PlayerState*);
void _bafly_entrypoint_4(PlayerState*);
void _bafly_entrypoint_5(PlayerState*);
void _bafly_entrypoint_6(PlayerState*, f32);
void _bafly_entrypoint_7(PlayerState*, s32);
void _bafly_entrypoint_8(PlayerState*, f32, f32, f32, f32, f32, f32, f32);
void _bafly_entrypoint_9(PlayerState*);
void _bafly_entrypoint_10(PlayerState*, f32, f32);
void _bafly_entrypoint_11(PlayerState*);
s32 _bafly_entrypoint_12(PlayerState*);
void _bafly_entrypoint_13(PlayerState*, s32, enum asset_e, f32);
void _bafly_entrypoint_14(PlayerState *, BanjoStateId, BanjoStateId);
void bafly_entrypoint_14(PlayerState* arg0, BanjoStateId, BanjoStateId);
void _bafly_entrypoint_15(PlayerState*);
void _bafly_entrypoint_16(PlayerState*, enum asset_e, f32);
void _bafly_entrypoint_17(PlayerState *, BanjoStateId, BanjoStateId, s32 *);
void _bafly_entrypoint_18(PlayerState*);
void _bafly_entrypoint_19(PlayerState*);
void _bafly_entrypoint_20(PlayerState*);
void _bafly_entrypoint_21(PlayerState*);

#endif // __BY_FLY_H__
