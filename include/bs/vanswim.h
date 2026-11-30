#ifndef __BS_VANSWIM__
#define __BS_VANSWIM__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"
#include "buttons.h"

#include "ba/anim.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "bs/van.h"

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

// func_80800000_bsvanswim
// func_808000B0_bsvanswim
// func_80800114_bsvanswim
// func_80800174_bsvanswim
// func_808001CC_bsvanswim
// func_80800200_bsvanswim
// func_808002D0_bsvanswim
// bsvanswim_entrypoint_0
// func_8080042C_bsvanswim
// func_8080049C_bsvanswim
void func_808005E8_bsvanswim(PlayerState* self);
// bsvanswim_entrypoint_1
// func_8080061C_bsvanswim
// func_808006D0_bsvanswim
void func_80800808_bsvanswim(PlayerState* self);
// bsvanswim_entrypoint_2
void func_8080083C_bsvanswim(PlayerState* self);
void func_80800864_bsvanswim(PlayerState* self);
// func_8080088C_bsvanswim
// bsvanswim_entrypoint_3
void func_808008E4_bsvanswim(PlayerState* self);
void func_8080090C_bsvanswim(PlayerState* self);
void func_80800934_bsvanswim(PlayerState* self);
// bsvanswim_entrypoint_4

#endif // __BS_VANSWIM__
