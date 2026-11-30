#ifndef __BS_KAZ_MOVE_H__
#define __BS_KAZ_MOVE_H__

#include "common.h"
#include <ultra64.h>

#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/drone.h"
#include "ba/duo.h"
#include "ba/dust.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/shoes.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/kaz.h"
#include "bs/splat.h"
#include "core2/playerutils.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/mlscalar.h"
#include "player.h"
#include "bs.h"

extern BsScript D_80800C70_bskazmove[];
extern BsScript D_80800C80_bskazmove[];

extern void _bskazmove_entrypoint_0(PlayerState *self);
extern void _bskazmove_entrypoint_1(PlayerState *self);
extern void _bskazmove_entrypoint_2(PlayerState *self);
extern void _bskazmove_entrypoint_3(PlayerState *self);
extern BsScript _bskazmove_entrypoint_4(s32 idx);
extern void _bskazmove_entrypoint_5(PlayerState *self, s32 arg1);
extern void _bskazmove_entrypoint_6(PlayerState *self);
extern void _bskazmove_entrypoint_7(PlayerState *self);
extern void _bskazmove_entrypoint_8(PlayerState *self);
extern void _bskazmove_entrypoint_9(PlayerState *self);
extern BsScript _bskazmove_entrypoint_10(s32 idx);
extern void _bskazmove_entrypoint_11(PlayerState *self, s32 arg1);

#endif // __BS_KAZ_MOVE_H__
