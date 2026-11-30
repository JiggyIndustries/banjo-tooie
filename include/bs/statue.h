#ifndef __BS_STATUE__
#define __BS_STATUE__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "player.h"
#include "core1/init.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/tint.h"
#include "ba/light.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/hudtimer.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "ba/anim.h"
#include "ba/dialog.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"

// func_80800000_bsstatue
// func_80800050_bsstatue
s32 func_80800078_bsstatue(PlayerState* self);
s32 func_8080009C_bsstatue(PlayerState* self);
// func_808000C0_bsstatue
// func_80800104_bsstatue
// func_80800130_bsstatue
// func_808001FC_bsstatue
// bsstatue_entrypoint_0
void _bsstatue_entrypoint_1(PlayerState*);
// func_808003B4_bsstatue
// func_80800474_bsstatue
// func_808004B4_bsstatue
// func_808004F4_bsstatue
// bsstatue_entrypoint_2
// func_8080054C_bsstatue
// func_80800790_bsstatue
// func_808007D4_bsstatue
// func_8080081C_bsstatue
// func_8080084C_bsstatue
// bsstatue_entrypoint_3
// func_808009C0_bsstatue
// func_80800A24_bsstatue
// func_80800AA8_bsstatue
// bsstatue_entrypoint_4
void func_80800BEC_bsstatue(PlayerState* self);
// func_80800C64_bsstatue
// func_80800C98_bsstatue
// func_80800CCC_bsstatue
// bsstatue_entrypoint_5
// func_80800D20_bsstatue
// func_80800D84_bsstatue
// func_80800DB8_bsstatue
void func_80800EAC_bsstatue(PlayerState* self);
// func_80800ED4_bsstatue
// func_80800F3C_bsstatue
// bsstatue_entrypoint_6
void func_80800FCC_bsstatue(PlayerState* self);
// func_80800FEC_bsstatue
// func_80801060_bsstatue
// bsstatue_entrypoint_7
void func_808010B4_bsstatue(PlayerState* self);
// func_808010D4_bsstatue
// func_80801144_bsstatue
// bsstatue_entrypoint_8
void func_80801218_bsstatue(PlayerState* self);
// func_80801238_bsstatue
// func_808012E8_bsstatue
// bsstatue_entrypoint_9
void func_8080147C_bsstatue(PlayerState* self);

#endif // __BS_STATUE__
