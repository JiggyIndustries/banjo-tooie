#ifndef __BS_MUM_SWIM_H__
#define __BS_MUM_SWIM_H__

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/mum.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "core1/init.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/particle/particle.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "common.h"
#include "player.h"
#include <ultra64.h>
#include "bs.h"

extern BsScript D_80800B30_bsmumswim[];
extern BsScript D_80800B40_bsmumswim[];
extern BsScript D_80800B50_bsmumswim[];
extern BsScript D_80800B60_bsmumswim[];
extern BsScript D_80800B70_bsmumswim[];

extern void _bsmumswim_entrypoint_0(PlayerState *self);
extern void _bsmumswim_entrypoint_1(PlayerState *self);
extern void _bsmumswim_entrypoint_2(PlayerState *self);
extern BsScript _bsmumswim_entrypoint_3(s32 idx);
extern BsScript _bsmumswim_entrypoint_4(s32 idx);
extern BsScript _bsmumswim_entrypoint_5(s32 idx);
extern BsScript _bsmumswim_entrypoint_6(s32 idx);
extern BsScript _bsmumswim_entrypoint_7(s32 idx);

#endif // __BS_MUM_SWIM_H__
