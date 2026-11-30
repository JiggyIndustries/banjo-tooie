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

void func_80098218(PlayerState*, BoneTransformList *);
void func_80098408(PlayerState*);
void func_80098480(PlayerState*, s32, s32);
void func_80098494(PlayerState*, f32, f32, f32, f32);
void func_800984CC(PlayerState*, f32[3]);
void func_800984F0(PlayerState*, f32[3]);
void func_80098520(PlayerState*, f32);
void func_80098538(PlayerState*);
void func_80098590(PlayerState*, f32*);
f32 player_getPoleBottomHeight(PlayerState*);
s32 func_800985C4(PlayerState*, f32[3]);
f32 func_80098610(PlayerState*);
s32 func_8009861C(PlayerState*);
f32 player_getPoleThickness(PlayerState*);
s32 func_80098634(PlayerState *);
s32 func_80098640(PlayerState*);
f32 player_getPoleTopHeight(PlayerState*);
void func_80098658(PlayerState*, f32*, f32*, f32, s32, s32);
void func_80098730(PlayerState*, f32*, f32*, f32, s32, s32);
void func_80098778(PlayerState*, f32*, f32*, f32, s32, s32, f32);
void func_800987CC(PlayerState*);
void player_exitPoleClimb(PlayerState*);

#endif // __CORE2_CLIMB_H__
