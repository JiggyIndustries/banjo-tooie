#ifndef __BS_WALK_H__
#define __BS_WALK_H__

#include "common.h"
#include "ba/stepfx.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/dust.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/mum/move.h"
#include "bs/mum/still.h"
#include "bs/state.h"
#include "core2/anim/animcache.h"
#include "core2/playerutils.h"
#include "core2/pitch.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "core2/anctrl.h"
#include "player.h"

f32 _bswalk_entrypoint_0(PlayerState *);
void _bswalk_entrypoint_1(PlayerState *self);

#endif // __BS_WALK_H__
