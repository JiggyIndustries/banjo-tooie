#ifndef __BS_FIRSTP_H__
#define __BS_FIRSTP_H__

#include "common.h"
#include "ba/playerapi.h"
#include "core2/gamestate.h"
#include "ba/model.h"
#include "core2/health.h"
#include "gl/cutDll.h"
#include "ch/baddiesetup.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/preload.h"
#include "ba/statemem.h"
#include "ba/deathmatch.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/drone.h"
#include "bs/firstp.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "ba/lookat.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/gameloop.h"
#include "core2/map/mapModel.h"
#include "core2/abilityprogress.h"
#include "core2/view.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/timescore.h"
#include "core2/model/modelRender.h"
#include "core2/anim/boneoverride.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/sfxchannel.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/anctrl.h"
#include "gc/statusDll.h"
#include "memory.h"
#include "nc/ba/1p.h"
#include "player.h"


void _bsfirstp_entrypoint_0(PlayerState *, f32 *, f32 *);
void func_80807D48_bsfirstp(PlayerState*);
void func_8080800C_bsfirstp(PlayerState*);

void _bsfirstp_entrypoint_2(PlayerState*);
void _bsfirstp_entrypoint_4(PlayerState *, s32);
void _bsfirstp_entrypoint_5(PlayerState *, s32, s32);
void _bsfirstp_entrypoint_6(PlayerState *, f32 *, f32 *, f32 *);
void _bsfirstp_entrypoint_7(PlayerState *, f32 *, f32 *);
void _bsfirstp_entrypoint_14(PlayerState*);
void _bsfirstp_entrypoint_18(PlayerState *, s32);
void _bsfirstp_entrypoint_26(PlayerState *);
void _bsfirstp_entrypoint_27(PlayerState*);
void _bsfirstp_entrypoint_28(PlayerState*, PlayerState*);
void _bsfirstp_entrypoint_37(PlayerState*);

#endif
