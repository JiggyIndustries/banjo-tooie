#ifndef __BS_CROUCH__
#define __BS_CROUCH__


#include <ultra64.h>
#include "common.h"
#include "ba/model.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/dust.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/packctrl.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/crouch.h"
#include "bs/mum/move.h"
#include "bs/mum/still.h"
#include "bs/state.h"
#include "core2/playerutils.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/abilityprogress.h"
#include "core2/taxi.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/anctrl.h"
#include "player.h"
#include "su/inv.h"
#include "bs.h"

void _bscrouch_entrypoint_0(PlayerState*);
void _bscrouch_entrypoint_1(PlayerState*);
void _bscrouch_entrypoint_2(PlayerState*);
BsScript _bscrouch_entrypoint_3(s32);
BanjoStateId _bscrouch_entrypoint_4(PlayerState*, BanjoStateId);

#endif // __BS_CROUCH__
