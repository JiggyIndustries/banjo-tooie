#ifndef __BA_DEATHMATCH_H__
#define __BA_DEATHMATCH_H__

#include "common.h"
#include "ba/playerstate.h"
#include "ba/input.h"
#include "ba/timer.h"
#include "core1/heap.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/vtx/gclights.h"
#include "core2/map/gsworld.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "gc/egg.h"
#include "memory.h"

s32 _badeathmatch_entrypoint_0(PlayerState*);
void _badeathmatch_entrypoint_1(PlayerState*);
void _badeathmatch_entrypoint_2(PlayerState*); 
void _badeathmatch_entrypoint_3(PlayerState*);
s32 _badeathmatch_entrypoint_4(s32);
s32 _badeathmatch_entrypoint_5(PlayerState *, s32, s32);
// badeathmatch_entrypoint_4
// badeathmatch_entrypoint_5
s32 _badeathmatch_entrypoint_6(PlayerState*);
void _badeathmatch_entrypoint_7(PlayerState *, s32);
// badeathmatch_entrypoint_7
// badeathmatch_entrypoint_8
s32 _badeathmatch_entrypoint_9(PlayerState*, s32);
void _badeathmatch_entrypoint_10(PlayerState *, s32, s32, s32);
void _badeathmatch_entrypoint_11(PlayerState *, s32, s32);
// badeathmatch_entrypoint_10
// badeathmatch_entrypoint_11

#endif // __BA_DEATHMATCH__
