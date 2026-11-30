#ifndef __BS_BKFLAMETHROWER_H__
#define __BS_BKFLAMETHROWER_H__

#include "common.h"

#include "ba/anim.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/timer.h"
#include "ba/yaw.h"

#include "bs/state.h"

#include "ba/flamethrower.h"

#include "bs/stand.h"

#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/abilityprogress.h"
#include "core2/ml.h"
#include "bs.h"

// Code
void _bsbkflamethrower_entrypoint_0(PlayerState*, f32*, f32*);
void func_80800094_bsbkflamethrower(PlayerState*, u32);
void bsbkflamethrower_entrypoint_1(PlayerState*);
void bsbkflamethrower_entrypoint_2(PlayerState*);
void bsbkflamethrower_entrypoint_3(PlayerState*);
BsScript bsbkflamethrower_entrypoint_4(s32);

#endif // __BS_BKFLAMETHROWER_H__
