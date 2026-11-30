#ifndef __BS_KAZ_CROUCH_H__
#define __BS_KAZ_CROUCH_H__

#include "common.h"

#include "bs.h"
#include "core2/anctrl.h"
#include "ba/key.h"
#include "ba/input.h"
#include "ba/timer.h"
#include "ba/physics.h"
#include "ba/yaw.h"
#include "ba/anim.h"
#include "bs/kaz.h"
#include "ba/model.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "core2/abilityprogress.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "ba/interrupt.h"

extern BanjoStateId _bskazcrouch_entrypoint_0(PlayerState* self, BanjoStateId arg1);
extern void _bskazcrouch_entrypoint_1(PlayerState *self);
// This might be inaccurate
// extern void _bskazcrouch_entrypoint_2(PlayerState *self);
extern void _bskazcrouch_entrypoint_3(PlayerState *self);
extern BsScript _bskazcrouch_entrypoint_4(s32 idx);

#endif // __BS_KAZ_CROUCH_H__
