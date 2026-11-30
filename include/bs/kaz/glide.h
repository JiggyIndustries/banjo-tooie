#ifndef __BS_KAZ_GLIDE_H__
#define __BS_KAZ_GLIDE_H__

#include "common.h"
#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/interrupt.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/fly.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/kaz.h"
#include "bs/kaz/move.h"
#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/iFrame.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "player.h"
#include "bs.h"

extern BsScript D_80800AB0_bskazglide[];
extern BsScript D_80800AC0_bskazglide[];
extern BsScript D_80800AD0_bskazglide[];
extern BsScript D_80800AE0_bskazglide[];
extern BsScript D_80800AF0_bskazglide[];

extern BsScript _bskazglide_entrypoint_0(s32 idx);
extern BsScript _bskazglide_entrypoint_1(s32 idx);
extern BsScript _bskazglide_entrypoint_2(s32 idx);
extern BsScript _bskazglide_entrypoint_3(s32 idx);
extern BsScript _bskazglide_entrypoint_4(s32 idx);

#endif // __BS_KAZ_GLIDE_H__
