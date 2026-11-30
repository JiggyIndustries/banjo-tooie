#ifndef __BS_TWIRL__
#define __BS_TWIRL__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"
#include "buttons.h"

#include "ba/anim.h"
#include "assets.h"
#include "ba/physics.h"

#include "bs/state.h"

#include "core2/anctrl.h"
#include "ba/interrupt.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/rand.h"

void func_80800000_bstwirl(PlayerState *self);
void bstwirl_init(PlayerState *self);
void bstwirl_update(PlayerState *self);
BsScript bstwirl_entrypoint_0(BsScriptType type);

#endif // __BS_TWIRL__
