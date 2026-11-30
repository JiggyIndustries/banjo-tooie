#ifndef __BS_MUM_MOVE_H__
#define __BS_MUM_MOVE_H__

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/dust.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/mum.h"
#include "bs/state.h"
#include "core2/playerutils.h"
#include "core2/pitch.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "common.h"
#include "player.h"
#include <ultra64.h>
#include "bs.h"

void func_8008CA30(PlayerState *self, f32 scale);
extern void func_8009D2F0(PlayerState *self, s32, f32);

extern BsScript D_808005B0_bsmummove[];
extern BsScript D_808005C0_bsmummove[];

f32 _bsmummove_entrypoint_0(PlayerState *self);
f32 _bsmummove_entrypoint_1(PlayerState *self);
f32 _bsmummove_entrypoint_2(PlayerState *self);

#endif // __BS_MUM_MOVE_H__
