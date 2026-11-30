#ifndef __BS_TNTSWIM__
#define __BS_TNTSWIM__


#include <ultra64.h>
#include "common.h"
#include "bs.h"
#include "buttons.h"
#include "player.h"

#include "core1/init.h"

#include "core2/anctrl.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/particle/particle.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"

#include "ba/anim.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "bs/tnt.h"

// func_80800000_bstntswim
// func_808000B0_bstntswim
// func_80800114_bstntswim
// func_80800174_bstntswim
// func_808001CC_bstntswim
// func_80800200_bstntswim
// func_808002D0_bstntswim
// bstntswim_entrypoint_0
// func_8080042C_bstntswim
// func_8080049C_bstntswim
void func_808005FC_bstntswim(PlayerState* self);
// bstntswim_entrypoint_1
// func_80800630_bstntswim
// func_808006E4_bstntswim
void func_80800830_bstntswim(PlayerState* self);
// bstntswim_entrypoint_2
void func_80800864_bstntswim(PlayerState* self);
void func_8080088C_bstntswim(PlayerState* self);
// func_808008B4_bstntswim
// bstntswim_entrypoint_3
void func_8080090C_bstntswim(PlayerState* self);
void func_80800934_bstntswim(PlayerState* self);
void func_8080095C_bstntswim(PlayerState* self);
// bstntswim_entrypoint_4

#endif // __BS_TNTSWIM__
