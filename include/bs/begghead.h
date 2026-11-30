#ifndef __BS_BEGGHEAD__
#define __BS_BEGGHEAD__


#include <ultra64.h>
#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/eggs.h"
#include "ba/physics.h"
#include "ba/playerstate.h"

#include "bs/state.h"
#include "bs/crouch.h"

#include "core2/anctrl.h"
#include "ba/interrupt.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/mlscalar.h"

void bsbegghead_entrypoint_0(PlayerState* player);
void bsbegghead_entrypoint_1(PlayerState* player);
void bsbegghead_entrypoint_2(PlayerState* player);
void (*bsbegghead_entrypoint_3(s32 arg0))(PlayerState *);

#endif // __BS_BEGGHEAD__
