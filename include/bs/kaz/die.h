#ifndef __BS_KAZ_DIE_H__
#define __BS_KAZ_DIE_H__

#include "common.h"
#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/timer.h"
#include "ba/motor.h"
#include "ba/sudie.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "bs/kaz.h"
#include "nc/ba/die.h"
#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/eyes.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "ba/yawmode.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "bs.h"

extern void _bskazdie_entrypoint_0(PlayerState *self);
extern void _bskazdie_entrypoint_1(PlayerState *self);
extern void _bskazdie_entrypoint_2(PlayerState *self);
extern BsScript _bskazdie_entrypoint_3(s32 idx);

#endif // __BS_KAZ_DIE_H__
