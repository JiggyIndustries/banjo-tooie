#ifndef __CORE2_BS_STATEMACHINE_H__
#define __CORE2_BS_STATEMACHINE_H__

#include "common.h"

#include <ultra64.h>
#include "ba/yaw.h"
#include "core1/trig.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "core2/ml.h"
#include "ba/playerapi.h"
#include "memory.h"
#include "ba/playerstate.h"
#include "bs/state.h"

f32 func_8009E138(PlayerState *, s32);
void func_8009E154(PlayerState *, s32, f32 *);
void func_8009E388(PlayerState *);
void func_8009E390(PlayerState*);
void func_8009E474(PlayerState *);
void func_8009E4AC(PlayerState *);
void func_8009E4E0(PlayerState *, s32, void (*)(PlayerState *, f32 *, s16));
void func_8009E4FC(PlayerState*, s32, f32, f32, f32);
void func_8009E53C(PlayerState *, s32, f32);
void func_8009E55C(PlayerState *, s32, f32);
void func_8009E5A4(PlayerState *, s32, s32);
s32 bs_getStructSize(void);
void bs_setState(PlayerState*, BanjoStateId);
s32 bs_currentStateHasFlag(PlayerState*, s32);
s32 bs_nextStateHasFlag(PlayerState *, s32);
s32 bs_previousStateHasFlag(PlayerState *, s32);
s16 bs_getInterruptType(PlayerState *);
BanjoStateId bs_getCurrentState(PlayerState*);
BanjoStateId bs_getNextState(PlayerState*);
BanjoStateId bs_getPreviousState(PlayerState*);
s32 bs_matchesCurrentStateType(PlayerState*, BanjoStateType);
s32 bs_matchesNextStateType(PlayerState *, BanjoStateType);
s32 bs_matchesPreviousStateType(PlayerState *, BanjoStateType);
void bs_clearState(PlayerState*);
s32 bs_checkInterrupt(PlayerState*, s32);
void bs_setInterruptResponse(PlayerState *, s32);
void bs_stateUpdate(PlayerState*);

#endif // __CORE2_BS_STATEMACHINE_H__
