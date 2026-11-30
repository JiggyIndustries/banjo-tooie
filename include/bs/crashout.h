#ifndef __BS_CRASHOUT__
#define __BS_CRASHOUT__


#include <ultra64.h>
#include "common.h"
#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/crashout.h"
#include "bs/state.h"
#include "ba/marker.h"
#include "ba/eyes.h"
#include "ba/interrupt.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "core2/health.h"
#include "ba/camera.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "nc/ba/die.h"
#include "bs.h"

void _bscrashout_entrypoint_0(PlayerState*);
void _bscrashout_entrypoint_1(PlayerState*);
void _bscrashout_entrypoint_2(PlayerState*);
BsScript _bscrashout_entrypoint_3(s32);

#endif // __BS_CRASHOUT__
