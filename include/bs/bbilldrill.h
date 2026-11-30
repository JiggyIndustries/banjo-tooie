#ifndef __BS_BBILLDRILL_H__
#define __BS_BBILLDRILL_H__

#include <ultra64.h>

#include "common.h"
#include "core2/font/print.h"
#include "buttons.h"

#include "bs.h"
#include "ba/anim.h"
#include "assets.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "bs/state.h"
#include "ba/shake.h"
#include "ba/timer.h"
#include "bs/walk.h"
#include "ch/light/fader.h"

#include "fx/dlsmoke.h"

#include "core1/init.h"

#include "core2/anctrl.h"
#include "core2/playerutils.h"
#include "ba/hitbox.h"
#include "ba/model.h"
#include "core2/climb.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/particle/particle.h"
#include "core2/abilityprogress.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"

// Code
void func_80800000_bsbbilldrill(PlayerState*);
void func_80800008_bsbbilldrill(PlayerState*);
void func_808000C0_bsbbilldrill(PlayerState*);
void func_80800100_bsbbilldrill(PlayerState*);
Emitter *func_80800158_bsbbilldrill(f32[3]);
void func_8080019C_bsbbilldrill(PlayerState*);
void func_80800250_bsbbilldrill(PlayerState*);
void func_80800298_bsbbilldrill(PlayerState*);
void func_808002DC_bsbbilldrill(PlayerState*, s32);
void func_808005C0_bsbbilldrill(PlayerState*);
void bsbbilldrill_entrypoint_0(PlayerState*);
void bsbbilldrill_entrypoint_1(PlayerState*);
void bsbbilldrill_entrypoint_2(PlayerState*);
BsScript bsbbilldrill_entrypoint_3(s32);

#endif // __BS_BBILLDRILL_H__
