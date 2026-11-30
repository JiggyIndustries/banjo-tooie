#ifndef __BS_KAZ_PADDLE_H__
#define __BS_KAZ_PADDLE_H__

#include <ultra64.h>

#include "ba/stepfx.h"
#include "bs/drone.h"
#include "ba/playerstate.h"
#include "bs/kaz.h"
#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/rest.h"
#include "core1/init.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "ba/camera.h"
#include "core2/particle/particle.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "player.h"
#include "bs.h"

extern BsScript _bskazpaddle_entrypoint_0(s32 idx);
extern BsScript _bskazpaddle_entrypoint_1(s32 idx);
extern BsScript _bskazpaddle_entrypoint_2(s32 idx);
extern BsScript _bskazpaddle_entrypoint_3(s32 idx);
extern BsScript _bskazpaddle_entrypoint_4(s32 idx);
extern BsScript _bskazpaddle_entrypoint_5(s32 idx);

#endif // __BS_KAZ_PADDLE_H__
