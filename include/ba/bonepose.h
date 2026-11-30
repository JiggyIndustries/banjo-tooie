#ifndef __BA_BONEPOSE_H__
#define __BA_BONEPOSE_H__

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

#endif // __BA_BONEPOSE_H__
