#ifndef __CORE2_PLAYERUTILS_H__
#define __CORE2_PLAYERUTILS_H__

#include <ultra64.h>

#include "common.h"

#include "ba/duo.h"
#include "ba/activeplayer.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/abilityprogress.h"
#include "core2/vtx/gclights.h"
#include "core2/flags_bitfield.h"
#include "core2/timescore.h"
#include "core2/map/gsworld.h"
#include "core2/mlgeom.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "ba/fpctrl.h"
#include "nc/ba/1p.h"

#include "ba/flag.h"
#include "ba/physics.h"

#include "ba/playerstate.h"
#include "ba/drone.h"
#include "gc/mapsects.h"

int player_canBeakBarge(PlayerState*);
int player_canBeakBomb(PlayerState *);
int player_canBeakBust(PlayerState*);
int func_8008D18C(PlayerState*);
int player_canPeck(PlayerState*);
int player_canClimb(PlayerState*);
int player_canDive(PlayerState*);
s32 player_canEggShoot(PlayerState*);
int player_canFeatheryFlap(PlayerState*);
int player_canFlapFlip(PlayerState *);
int player_canFly(PlayerState *);
int player_shouldRejoin(PlayerState* self);
s32 player_canFullJump(PlayerState *);
int player_canPackWhack(PlayerState*);
int player_canRataTatRap(PlayerState*);
s32 func_8008D630(PlayerState*);
int player_canRoll(PlayerState *);
int player_canShockSpring(PlayerState*);
int player_canSplitUp(PlayerState*);
int player_canWadingBoots(PlayerState*);
int player_canSwap(PlayerState *);
s32 player_canTalonTorpedo(PlayerState*);
int player_canTalonTrot(PlayerState*);
int player_canTalonTrot_dupe(PlayerState*);
int player_canWonderwing(PlayerState*);
s32 func_8008D9A4(PlayerState*);
int player_canGripGrab(PlayerState*);
s32 func_8008DAA8(PlayerState*);
s32 func_8008DAC8(s32);
s32 func_8008DAE8(PlayerState*, f32*, f32); 
int func_8008DC90(PlayerState*, f32*, f32);
int func_8008DD04(PlayerState *);
s32 player_inFirstPState(PlayerState*);
s32 func_8008DD90(PlayerState*);
s32 player_within_horiz_dist(PlayerState*, f32*, f32);
s32 player_should_wade(PlayerState *);
s32 func_8008DE44(s32);
s32 func_8008DE50(PlayerState*);
s32 func_8008DE74(PlayerState*);
int func_8008DEA4(PlayerState*, f32*, f32);
int player_shouldSlideTrot(PlayerState *);
int func_8008DF8C(PlayerState *, s32);
int player_isStable(PlayerState*);
s32 func_8008E0C8(PlayerState*);
int func_8008E0E8(PlayerState*);
s32 bs_isUncontrolled(PlayerState*);
int player_isSliding(PlayerState*);
s32 func_8008E1A0(PlayerState*);
int func_8008E1C4(PlayerState*);
//Are we Solo Banjo
s32 player_isSplitUp(PlayerState *);
s32 func_8008E260(PlayerState*);
// player_isSwimming
int func_8008E300(PlayerState*); 
int player_inWater(PlayerState*);
s32 func_8008E37C(PlayerState*);
int func_8008E39C(PlayerState*);
s32 player_wearingTurboTrainers(PlayerState*);
s32 player_wearingClawClambers(PlayerState*);
s32 player_wearingSpringyStep(PlayerState*);
s32 func_8008E454(PlayerState*);

#endif // __CORE2_PLAYERUTILS_H__
