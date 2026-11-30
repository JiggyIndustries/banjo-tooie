#ifndef __BS_MUM_H__
#define __BS_MUM_H__

#include "core2/anctrl.h"
#include "ba/interrupt.h"
#include "ba/anim.h"
#include "ba/bounce.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/mum.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/mum/move.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/eyes.h"
#include "core2/pitch.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "common.h"
#include "player.h"
#include <ultra64.h>
#include "bs.h"

extern BsScript D_80801140_bsmum[];
extern BsScript D_80801150_bsmum[];
extern BsScript D_80801160_bsmum[];
extern BsScript D_80801170_bsmum[];
extern BsScript D_80801180_bsmum[];
extern BsScript D_80801190_bsmum[];
extern BsScript D_808011A0_bsmum[];
extern BsScript D_808011B0_bsmum[];

extern void _bsmum_entrypoint_0(PlayerState *self);
extern void _bsmum_entrypoint_1(PlayerState *self);
extern void _bsmum_entrypoint_2(PlayerState *self);
extern BsScript _bsmum_entrypoint_3(s32 idx);
extern BsScript _bsmum_entrypoint_4(s32 idx);
extern BsScript _bsmum_entrypoint_5(s32 idx);
extern BsScript _bsmum_entrypoint_6(s32 idx);
extern BsScript _bsmum_entrypoint_7(s32 idx);
extern void _bsmum_entrypoint_8(PlayerState *self);
extern void _bsmum_entrypoint_9(PlayerState *self);
extern void _bsmum_entrypoint_10(PlayerState *self);
extern BsScript _bsmum_entrypoint_11(s32 idx);
extern BsScript _bsmum_entrypoint_12(s32 idx);
extern void _bsmum_entrypoint_13(PlayerState *self);
extern BsScript _bsmum_entrypoint_14(s32 idx);
#endif // __BS_MUM_H__
