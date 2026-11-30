#ifndef __BS_REST_H__
#define __BS_REST_H__

#include <ultra64.h>
#include "core2/bs/player_spawn.h"
#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/lookat.h"
#include "ba/yawmode.h"
#include "ba/modelappendages.h"
#include "ba/camera.h"
#include "core2/1E7E9A0.h"
#include "core2/mlangle.h"
#include "ba/playerapi.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camaim.h"
#include "nc/ba/1p.h"
#include "common.h"
#include "player.h"
#include "bs.h"

extern BsScript D_80800910_bsrest[];
extern BsScript D_80800920_bsrest[];
extern BsScript D_80800930_bsrest[];

extern void _bsrest_entrypoint_0(PlayerState *self);
extern void _bsrest_entrypoint_1(PlayerState *self);
extern void _bsrest_entrypoint_2(PlayerState *self);
extern void _bsrest_entrypoint_3(PlayerState *self);
extern BsScript _bsrest_entrypoint_4(s32 idx);
extern void _bsrest_entrypoint_5(PlayerState *self);
extern void _bsrest_entrypoint_6(PlayerState *self);
extern void _bsrest_entrypoint_7(PlayerState *self);
extern BsScript _bsrest_entrypoint_8(s32 idx);
extern void _bsrest_entrypoint_9(PlayerState *self);
extern void _bsrest_entrypoint_10(PlayerState *self);
extern void _bsrest_entrypoint_11(PlayerState *self);
extern BsScript _bsrest_entrypoint_12(s32 idx);
extern BanjoStateId _bsrest_entrypoint_13(PlayerState *self);
extern void _bsrest_entrypoint_14(PlayerState *self);
extern void _bsrest_entrypoint_15(PlayerState *self, s32 arg1);
extern void _bsrest_entrypoint_16(PlayerState *self);
extern void _bsrest_entrypoint_17(PlayerState *self, s32 arg1);
extern void _bsrest_entrypoint_18(PlayerState *self);
extern s32 _bsrest_entrypoint_19(PlayerState *self, s32 arg1);
extern s32 _bsrest_entrypoint_20(PlayerState *self);

#endif // __BS_REST_H__
