#ifndef __BS_BLONGLEG_H__
#define __BS_BLONGLEG_H__

#include "common.h"
#include "player.h"

#include "ba/alarm.h"
#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/statetimer.h"
#include "ba/stick.h"
#include "ba/timer.h"

#include "bs/drone.h"
#include "bs/rest.h"
#include "bs/state.h"

#include "core2/playerutils.h"
#include "ba/model.h"
#include "core2/pitch.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "ba/sfx.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/mlscalar.h"
#include "bs.h"

// Code
s32 func_80800000_bsblongleg(PlayerState*);
void func_80800020_bsblongleg(PlayerState*, s32);
void func_80800064_bsblongleg(PlayerState*);
void func_808000C8_bsblongleg(PlayerState*);
void func_8080013C_bsblongleg(PlayerState*);
void func_80800204_bsblongleg(PlayerState*);
void func_808002D8_bsblongleg(PlayerState*);
void func_80800378_bsblongleg(PlayerState*);
void bsblongleg_entrypoint_0(PlayerState*);
void bsblongleg_entrypoint_1(PlayerState*);
void bsblongleg_entrypoint_2(PlayerState*);
BsScript bsblongleg_entrypoint_3(s32);
void bsblongleg_entrypoint_4(PlayerState*);
void bsblongleg_entrypoint_5(PlayerState*);
void bsblongleg_entrypoint_6(PlayerState*);
BsScript bsblongleg_entrypoint_7(s32);
void bsblongleg_entrypoint_8(PlayerState*);
void bsblongleg_entrypoint_9(PlayerState*);
void bsblongleg_entrypoint_10(PlayerState*);
BsScript bsblongleg_entrypoint_11(s32);
void func_80800994_bsblongleg(PlayerState*);
void func_80800A18_bsblongleg(PlayerState*);
void bsblongleg_entrypoint_12(PlayerState*);
void bsblongleg_entrypoint_13(PlayerState*);
void bsblongleg_entrypoint_14(PlayerState*);
BsScript bsblongleg_entrypoint_15(s32);
void bsblongleg_entrypoint_16(PlayerState*);
void bsblongleg_entrypoint_17(PlayerState*);
void bsblongleg_entrypoint_18(PlayerState*);
BsScript bsblongleg_entrypoint_19(s32);
void bsblongleg_entrypoint_20(PlayerState*);
void bsblongleg_entrypoint_21(PlayerState*);
void bsblongleg_entrypoint_22(PlayerState*);
BsScript bsblongleg_entrypoint_23(s32);
void bsblongleg_entrypoint_24(PlayerState*);
void bsblongleg_entrypoint_25(PlayerState*);
void bsblongleg_entrypoint_26(PlayerState*);
BsScript bsblongleg_entrypoint_27(s32);
void bsblongleg_entrypoint_28(PlayerState*);
void bsblongleg_entrypoint_29(PlayerState*);
void bsblongleg_entrypoint_30(PlayerState*);
BsScript bsblongleg_entrypoint_31(s32);

#endif
