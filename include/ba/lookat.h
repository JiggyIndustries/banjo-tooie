#ifndef __BA_LOOKAT_H__
#define __BA_LOOKAT_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "ba/iFrame.h"
#include "core2/bs/statemachine.h"
#include "core2/ml.h"

s32 func_8009CC18(PlayerState *self, f32[3]);
s32 bs_getControlState(PlayerState *self);
void func_8009CC90(PlayerState*);
void func_8009CCA4(PlayerState*);
void func_8009CCFC(PlayerState*, s32);
void func_8009CD70(PlayerState*, f32*);
void func_8009CEE8(PlayerState*);
void func_8009CDE0(PlayerState*, s32);
void func_8009CF04(PlayerState*);
#endif // __BA_LOOKAT_H__
