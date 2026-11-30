#ifndef __BS_BAN_BFLIP__
#define __BS_BAN_BFLIP__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"

#include "ba/anim.h"
#include "ba/stick.h"
#include "ba/physics.h"

#include "bs/state.h"

#include "ba/interrupt.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

void func_80800000_bsbanbflip(PlayerState *self);
void __bsbanbflip_set_substate(PlayerState *self, BanjoStateId next_state);
void bsbanbflip_end(PlayerState *self);
void bsbanbflip_init(PlayerState *self);
void bsbanbflip_update(PlayerState *self);
BsScript bsbanbflip_entrypoint_3(BsScriptType type);

#endif // __BS_BAN_BFLIP__
