#ifndef __BS_BAN_PACKWHACK__
#define __BS_BAN_PACKWHACK__


#include <ultra64.h>
#include "common.h"
#include "player.h"
#include "bs.h"

#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/physics.h"
#include "ba/yaw.h"
#include "ba/backpack.h"
#include "bs/state.h"

#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/mlscalar.h"

void bsbanpackwhack_entrypoint_0(PlayerState *self);
void bsbanpackwhack_entrypoint_1(PlayerState *self);
void bsbanpackwhack_entrypoint_2(PlayerState *self);
BsScript bsbanpackwhack_entrypoint_3(BsScriptType type);

#endif // __BS_BAN_PACKWHACK__
