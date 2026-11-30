#ifndef __BS_TNT__
#define __BS_TNT__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/bounce.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/move/goto.h"
#include "ba/physics.h"
#include "ba/pulse.h"
#include "ba/roll.h"
#include "ba/shake.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "bs/tnt.h"
#include "bs/tntswim.h"
#include "core1/trig.h"
#include "core2/1E65B90.h"
#include "core2/playerutils.h"
#include "ba/hitbox.h"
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
#include "core2/health.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/view.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/anctrl.h"
#include "player.h"

void _bstnt_entrypoint_2(PlayerState* self);
void _bstnt_entrypoint_3(PlayerState* self);
void _bstnt_entrypoint_4(PlayerState* self);
s32 _bstnt_entrypoint_8(PlayerState* self);

#endif // __BS_TNT__
