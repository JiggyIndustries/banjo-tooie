#ifndef __BS_BEGGASS__
#define __BS_BEGGASS__


#include <ultra64.h>
#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/eggs.h"
#include "ba/physics.h"

#include "bs/crouch.h"
#include "bs/state.h"

#include "core2/anctrl.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/interrupt.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/mlscalar.h"

void bsbeggass_entrypoint_0(PlayerState* arg0);
void bsbeggass_entrypoint_1(PlayerState* arg0);
void bsbeggass_entrypoint_2(PlayerState* arg0);
void (*bsbeggass_entrypoint_3(s32 arg0))(PlayerState *);

#endif // __BS_BEGGASS__
