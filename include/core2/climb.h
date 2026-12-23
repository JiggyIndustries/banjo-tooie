#ifndef __CORE2_CLIMB_H__
#define __CORE2_CLIMB_H__

#include <ultra64.h>

#include "common.h"
#include "core2/climb.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "core2/abilityprogress.h"
#include "core2/time.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "ba/playerstate.h"
#include "ba/bonepose.h"

void func_80098538(PlayerState*);
void player_getPoleBottom(PlayerState*, f32*);
f32 player_getPoleBottomHeight(PlayerState*);
s32 func_800985C4(PlayerState*, f32[3]);
f32 player_getLadderAngle(PlayerState*);
s32 player_getClimbType(PlayerState*);
f32 player_getPoleThickness(PlayerState*);
s32 func_80098634(PlayerState *);
s32 func_80098640(PlayerState*);
f32 player_getPoleTopHeight(PlayerState*);
void func_80098658(PlayerState*, f32*, f32*, f32, s32, s32);
void player_startPoleClimb(PlayerState*, f32*, f32*, f32, s32, s32);
void player_startLadderClimb(PlayerState*, f32*, f32*, f32, s32, s32, f32);
void func_800987CC(PlayerState*);
void player_exitPoleClimb(PlayerState*);

#endif // __CORE2_CLIMB_H__
