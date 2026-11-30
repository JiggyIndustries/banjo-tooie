#ifndef __BS_BPECK_H__
#define __BS_BPECK_H__

#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/timer.h"
#include "ba/yaw.h"

#include "bs/state.h"
#include "bs/walk.h"

#include "ba/sfx.h"
#include "ba/falldamage.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/time.h"
#include "bs.h"

// CODE
void bsbpeck_entrypoint_0(PlayerState*);
void func_80800168_bsbpeck(PlayerState*);
void bsbpeck_entrypoint_1(PlayerState*);
void bsbpeck_entrypoint_2(PlayerState*);
BsScript bsbpeck_entrypoint_3(s32);

#endif // __BS_BPECK_H__
