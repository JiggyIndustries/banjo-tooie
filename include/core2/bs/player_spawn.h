#ifndef __CORE2_BS_PLAYER_SPAWN_H__
#define __CORE2_BS_PLAYER_SPAWN_H__

#include "ba/playerapi.h"
#include "core2/particle/particle.h"
#include "physicstypes.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/yaw.h"
#include "bs/beemain.h"
#include "bs/mum/move.h"
#include "bs/mum/still.h"

#include "ba/physics.h"
#include "bs/state.h"
#include "core1/mlmtx.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/lookat.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/demo.h"
#include "core2/view.h"
#include "core2/gamestate.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/musicplayer.h"
#include "core2/theme.h"
#include "core2/anctrl.h"
#include "fx/airbub.h"
#include "fx/ripple.h"
#include "fx/splash.h"
#include "player.h"

struct Emitter;

s32 func_8009F300(void);
f32 func_8009F308(PlayerState *);
BanjoStateId func_8009F354(PlayerState *);
// func_8009F354
f32 func_8009F3BC(PlayerState *, f32, f32, f32, f32);
s32 func_8009F440(PlayerState*, f32*, f32*, f32*, f32*, f32);
s32 func_8009F678(PlayerState*, f32*, f32*, f32);
s32 func_8009F860(PlayerState*, f32*, f32, f32, f32, f32);
// func_8009FA20
struct Emitter *func_8009FBB0(PlayerState *, f32[3], f32);
// func_8009FBE8
void func_8009FC34(PlayerState *, s32);
void func_8009FC80(PlayerState*);
void func_8009FD24(PlayerState *, s32);
void func_8009FE58(PlayerState*);
void func_8009FE78(PlayerState*);
// bs_getTypeOfJump
void func_8009FF00(PlayerState*);
void func_8009FF44(PlayerState*, s32, f32, f32, f32, f32); 
void func_8009FFD8(PlayerState *, BaAnimUpdateType anim_update_type, YawType yaw_state, s32 arg2, BaPhysicsType arg3);
void func_800A0024(PlayerState*);
void func_800A0064(PlayerState*, f32[3]);
void func_800A00CC(PlayerState *, f32[3]);
void func_800A0110(PlayerState*, AnimCtrl*);
// func_800A0150
void func_800A0180(PlayerState *);
BanjoStateId func_800A01F8(PlayerState *, BanjoStateId arg1);
BanjoStateId func_800A02DC(PlayerState *, BanjoStateId arg1);
void func_800A042C(PlayerState *);
void func_800A046C(PlayerState *);
BanjoStateId func_800A04F4(PlayerState*, BanjoStateId);
BanjoStateId bs_getTypeOfGroundedAttack(PlayerState*, BanjoStateId);
void func_800A05DC(PlayerState*);

#endif // __CORE2_BS_PLAYER_SPAWN_H__
