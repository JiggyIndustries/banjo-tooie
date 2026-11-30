#ifndef __BS_KAZ_FLY_H__
#define __BS_KAZ_FLY_H__

#include "common.h"
#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/interrupt.h"
#include "ba/anim.h"
#include "ba/boost.h"
#include "ba/drone.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/fly.h"
#include "ba/fpctrl.h"
#include "ba/key.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/statemem.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/splat.h"
#include "ch/usefeather.h"
#include "core1/init.h"
#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/health.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/particle/particle.h"
#include "core2/abilityprogress.h"
#include "core2/view.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "nc/ba/die.h"
#include "nc/ba/dive.h"
#include "nc/ba/fly.h"
#include "player.h"
#include "bs.h"


extern s16 D_80801C10_bskazfly[20];
BsScript D_80801C38_bskazfly[];
BsScript D_80801C48_bskazfly[];
BsScript D_80801C58_bskazfly[];
BsScript D_80801C68_bskazfly[];
BsScript D_80801C78_bskazfly[];
BsScript D_80801C88_bskazfly[];
BsScript D_80801C98_bskazfly[];
BsScript D_80801CA8_bskazfly[];
BsScript D_80801CB8_bskazfly[];
BsScript D_80801CC8_bskazfly[];

extern BsScript _bskazfly_entrypoint_0(s32 idx);
extern BsScript _bskazfly_entrypoint_1(s32 idx);
extern BsScript _bskazfly_entrypoint_2(s32 idx);
extern BsScript _bskazfly_entrypoint_3(s32 idx);
extern BsScript _bskazfly_entrypoint_4(s32 idx);
extern BsScript _bskazfly_entrypoint_5(s32 idx);
extern BsScript _bskazfly_entrypoint_6(s32 idx);
extern BsScript _bskazfly_entrypoint_7(s32 idx);
extern BsScript _bskazfly_entrypoint_8(s32 idx);
extern BsScript _bskazfly_entrypoint_9(s32 idx);

#endif // __BS_KAZ_FLY_H__
