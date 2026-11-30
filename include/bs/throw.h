#ifndef __BS_THROW__
#define __BS_THROW__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/hold.h"
#include "ba/physics.h"
#include "ba/statetimer.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "ba/marker.h"
#include "ba/hitbox.h"
#include "ba/interrupt.h"
#include "ba/playerposition.h"
#include "ba/yawmode.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "core2/mlangle.h"
#include "core2/actorlist.h"
#include "core2/anctrl.h"
#include "bs.h"

void _bsthrow_entrypoint_0(PlayerState* self);
void _bsthrow_entrypoint_1(PlayerState* self);
void _bsthrow_entrypoint_2(PlayerState* self);
BsScript _bsthrow_entrypoint_3(s32 arg0);
void _bsthrow_entrypoint_4(PlayerState* self);

#endif // __BS_THROW__
