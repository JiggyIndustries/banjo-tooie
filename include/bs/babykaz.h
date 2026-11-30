#ifndef __BS_BABYKAZ_H__
#define __BS_BABYKAZ_H__

#include "common.h"
#include "ba/playerstate.h"
#include "player.h"
#include "core2/playerutils.h"
#include "ba/eyeblink_data.h"
#include "core2/1E6B700.h"
#include "ba/model.h"
#include "ba/eyes.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/lookat.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "ba/camera.h"
#include "core2/collision/dispatch.h"
#include "core2/time.h"
#include "core2/timescore.h"
#include "core2/anim/boneoverride.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/babykaz.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "ch/egg/clockwork.h"

void _bsbabykaz_entrypoint_0(PlayerState *);
void _bsbabykaz_entrypoint_3(PlayerState *);
void _bsbabykaz_entrypoint_4(PlayerState *);
void _bsbabykaz_entrypoint_5(PlayerState *);
void _bsbabykaz_entrypoint_13(PlayerState *);
void bsbabykaz_entrypoint_3(PlayerState* self);
void bsbabykaz_entrypoint_4(PlayerState* self);
void bsbabykaz_entrypoint_5(PlayerState* self);
s32 _bsbabykaz_entrypoint_14(f32*);

#endif
