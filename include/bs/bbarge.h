#ifndef __BS_BBARGE__
#define __BS_BBARGE__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"
#include "buttons.h"

#include "ba/anim.h"
#include "assets.h"
#include "ba/physics.h"
#include "bs/state.h"
#include "ba/timer.h"

#include "core2/anctrl.h"
#include "ba/hitbox.h"
#include "ba/interrupt.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"

void bsbbarge_setSubstate(PlayerState *self, int substate);
void bsbbarge_end(PlayerState *self);
void bsbbarge_init(PlayerState *self);
void bsbbarge_update(PlayerState *self);
BsScript bsbbarge_entrypoint_0(BsScriptType type);

#endif // __BS_BBARGE__
