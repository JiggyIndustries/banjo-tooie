#ifndef __BS_DRONE_GOTO__
#define __BS_DRONE_GOTO__


#include <ultra64.h>
#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/move/goto.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "gc/goto.h"

#include "core2/playerutils.h"
#include "ba/enablemask.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/mlangle.h"

// func_80800000_bsdronegoto
// func_8080009C_bsdronegoto
void func_808000C0_bsdronegoto(PlayerState* self);
// func_808000E0_bsdronegoto
void func_80800148_bsdronegoto(PlayerState* self);
// func_80800150_bsdronegoto
// func_8080026C_bsdronegoto
// func_8080032C_bsdronegoto
// bsdronegoto_entrypoint_0
// bsdronegoto_entrypoint_1
// bsdronegoto_entrypoint_2
// bsdronegoto_entrypoint_3

#endif // __BS_DRONE_GOTO__
