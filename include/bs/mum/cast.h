#ifndef __BS_MUM_CAST_H__
#define __BS_MUM_CAST_H__

#include <ultra64.h>
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "bs/mum.h"
#include "bs/state.h"
#include "ch/jujubagfx.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/interrupt.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "core2/flags_bitfield.h"
#include "core2/musicplayer.h"
#include "common.h"
#include "bs.h"

extern BsScript D_808004A0_bsmumcast[];

extern void _bsmumcast_entrypoint_0(PlayerState *self);
extern void _bsmumcast_entrypoint_1(PlayerState *self);
extern BsScript _bsmumcast_entrypoint_4(s32 idx);

#endif // __BS_MUM_CAST_H__
