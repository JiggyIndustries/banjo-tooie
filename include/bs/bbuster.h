#ifndef __BS_BBUSTER__
#define __BS_BBUSTER__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"
#include "buttons.h"

#include "ba/anim.h"
#include "assets.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/motor.h"
#include "ba/physics.h"

#include "bs/state.h"

#include "core2/anctrl.h"
#include "core2/playerutils.h"
#include "ba/hitbox.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/time.h"
#include "core2/float_asm.h"

void bsbbuster_setSubstate(PlayerState *self, int substate);
void bsbbuster_end(PlayerState *self);
void bsbbuster_init(PlayerState *self);
void bsbbuster_update(PlayerState *self);
BsScript bsbbuster_entrypoint_0(BsScriptType type);

#endif // __BS_BBUSTER__
