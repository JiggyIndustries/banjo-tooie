#ifndef __BS_VAN__
#define __BS_VAN__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/bounce.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/statemem.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/van.h"
#include "ba/yaw.h"
#include "bs/mum/move.h"
#include "bs/mum/still.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "bs/vanswim.h"
#include "ch/baddiesetup.h"
#include "ch/fair/coin.h"
#include "ch/fair/coinbox.h"
#include "core2/1E65B90.h"
#include "core2/playerutils.h"
#include "ba/eyeblink_data.h"
#include "ba/model.h"
#include "ba/eyes.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/anctrl.h"
#include "player.h"

void _bsvan_entrypoint_0(PlayerState* self);
void _bsvan_entrypoint_1(PlayerState* self);
void _bsvan_entrypoint_3(PlayerState* self);

#endif // __BS_VAN__
