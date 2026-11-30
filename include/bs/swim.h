#ifndef __BS_SWIM__
#define __BS_SWIM__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "bs/swim.h"
#include "core1/init.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/camera.h"
#include "core2/particle/particle.h"
#include "core2/hudtimer.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/anctrl.h"
#include "player.h"
#include "bs.h"

BsScript _bsswim_entrypoint_0(s32 arg0);
BsScript _bsswim_entrypoint_1(s32 arg0);
BsScript _bsswim_entrypoint_2(s32 arg0);
BsScript _bsswim_entrypoint_3(s32 arg0);

#endif // __BS_SWIM__
