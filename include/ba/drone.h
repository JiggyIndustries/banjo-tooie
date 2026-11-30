#ifndef __BA_DRONE_H__
#define __BA_DRONE_H__

#include "common.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/flag.h"
#include "ba/move/goto.h"
#include "bs/state.h"
#include "core2/playerutils.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "core2/ml.h"
#include "player.h"

s32 _badrone_entrypoint_0(void);
s32 _badrone_entrypoint_1(PlayerState* self);
void _badrone_entrypoint_2(PlayerState* self, f32* arg1);
s32 _badrone_entrypoint_3(PlayerState* self);
void _badrone_entrypoint_4(PlayerState* self);
void _badrone_entrypoint_5(PlayerState* self);
void _badrone_entrypoint_6(PlayerState* self);
s32 _badrone_entrypoint_7(PlayerState* self);
void _badrone_entrypoint_8(PlayerState* self, f32* arg1, f32* arg2, f32* arg3);
s32 _badrone_entrypoint_9(PlayerState* self);
void _badrone_entrypoint_10(PlayerState* self, s32 arg1);
void _badrone_entrypoint_11(PlayerState* self, s32 (*arg1)(), Unk80132ED0 *arg2);
void _badrone_entrypoint_12(PlayerState* self, s32 arg1);
void _badrone_entrypoint_13(PlayerState* self, f32* arg1);
void _badrone_entrypoint_14(PlayerState* self, f32* arg1, f32 arg2);
void _badrone_entrypoint_15(PlayerState* self, f32* arg1, f32 arg2);
void _badrone_entrypoint_16(PlayerState* self, f32* arg1, f32 arg2);
s32 _badrone_entrypoint_17(PlayerState* self);
BanjoStateId _badrone_entrypoint_18(PlayerState* self, Unk80132ED0 *arg1);
BanjoStateId _badrone_entrypoint_19(PlayerState* self);
BanjoStateId _badrone_entrypoint_20(PlayerState* self, f32* arg1, s32 arg2);
s32 _badrone_entrypoint_21(PlayerState* self);
BanjoStateId _badrone_entrypoint_22(PlayerState* self, f32* arg1);
BanjoStateId _badrone_entrypoint_23(PlayerState* self, f32* arg1);
BanjoStateId _badrone_entrypoint_24(PlayerState* self);
BanjoStateId _badrone_entrypoint_25(PlayerState* self);
s32 _badrone_entrypoint_26(PlayerState* self);
BanjoStateId _badrone_entrypoint_27(PlayerState* self);
BanjoStateId _badrone_entrypoint_28(PlayerState* self);
BanjoStateId _badrone_entrypoint_29(PlayerState* self);
int _badrone_entrypoint_30(PlayerState* self);
s32 _badrone_entrypoint_31(PlayerState* self);
void _badrone_entrypoint_32(PlayerState* self);
void _badrone_entrypoint_33(PlayerState* self, f32* arg1);

#endif // __BA_DRONE_H__
