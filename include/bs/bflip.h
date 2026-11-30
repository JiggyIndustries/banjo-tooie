#ifndef __BS_BFLIP__
#define __BS_BFLIP__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"

#include "ba/anim.h"
#include "ba/physics.h"
#include "ba/stick.h"

#include "bs/state.h"

#include "core2/anctrl.h"
#include "core2/playerutils.h"
#include "ba/interrupt.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"

void func_80800000_bsbflip(PlayerState *self);
void func_80800064_bsbflip(PlayerState *self, s32 substate);
void bsbflip_end(PlayerState *self);
void bsbflip_init(PlayerState *self);
void bsbflip_update(PlayerState *self);
BsScript bsbflip_entrypoint_3(BsScriptType type);

#endif // __BS_BFLIP__
