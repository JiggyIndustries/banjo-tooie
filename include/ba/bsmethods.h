#ifndef __BA_BSMETHODS_H__
#define __BA_BSMETHODS_H__

#include "common.h"

#include "ba/playerstate.h"
#include "ba/attach.h"
#include "ba/bounce.h"
#include "ba/babykaz.h"
#include "ba/anim.h"
#include "ba/cough.h"
#include "ba/deathmatch.h"
#include "ba/drone.h"
#include "ba/dronemem.h"
#include "ba/dust.h"
#include "ba/duo.h"
#include "ba/egg/cursor.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"	
#include "ba/hold.h"
#include "ba/input.h"
#include "ba/invisible.h"
#include "ba/key.h"
#include "ba/mum.h"
#include "ba/packctrl.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/setup.h"
#include "ba/squash.h"
#include "ba/shoes.h"
#include "ba/statetimer.h"
#include "ba/statemem.h"
#include "ba/stick.h"
#include "bs/state.h"
#include "ba/translate.h"
#include "gc/frontend.h"

#include "core2/playerutils.h"
#include "ba/eyeblink_data.h"
#include "ba/bubbles.h"
#include "ba/enablemask.h"
#include "ba/model.h"
#include "ba/eyes.h"
#include "ba/falldamage.h"
#include "ba/groundprobe.h"
#include "core2/climb.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "ba/lookat.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/health.h"
#include "ba/tint.h"
#include "ba/light.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/gamestate.h"
#include "core2/cheat.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/character.h"

s32 func_80098BA0(void);
void func_80098BA8(PlayerState* self, GraphicsBuffers *arg1);
void func_80098BE0(PlayerState* self);
void func_80098C48(PlayerState* self);
void func_80098E64(PlayerState* self);
void func_8009919C(PlayerState* self, void (*arg1)(s32), s32 arg2);
void player_updateComponents(PlayerState* self);
void func_80099544(PlayerState* self);

#endif
