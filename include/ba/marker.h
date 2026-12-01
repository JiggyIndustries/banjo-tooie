#ifndef __BA_MARKER_H__
#define __BA_MARKER_H__

#include <ultra64.h>

#include "core2/actor_array.h"
#include "ba/playerstate.h"
#include "ba/flag.h"
#include "ba/motor.h"
#include "bs/firstp.h"
#include "ch/bounce.h"
#include "gl/hittabledll.h"
#include "core2/playerutils.h"
#include "ba/enablemask.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "core2/health.h"
#include "core2/collider.h"
#include "core2/cubecollision.h"
#include "core2/gamestate.h"
#include "core2/map/gsworld.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/actorlist.h"

void func_8008E530(PlayerState*, Unk80132ED0*);
void func_8008E618(PlayerState*);
void func_8008E6BC(PlayerState*);
void func_8008E6F0(PlayerState*);
Unk80132ED0* func_8008E938(PlayerState*);
void func_8008E944(PlayerState *);
void func_8008E95C(PlayerState *);
s32 func_8008E974(PlayerState*);
void func_8008E9A0(PlayerState *, PropId);
s32 func_8008E9AC(PlayerState*);
s32 func_8008E9B8(PlayerState*, s32**);
CallbackTable *func_8008ED70(void);

#endif // __BA_MARKER_H__
