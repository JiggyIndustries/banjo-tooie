#ifndef __BA_ENABLEMASK_H__
#define __BA_ENABLEMASK_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core2/bs/player_spawn.h"
#include "core2/timescore.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "ba/respawn.h"

void baenablemask_free(PlayerState*);
void baenablemask_init(PlayerState*);
void baenablemask_push(PlayerState*, s32);
void baenablemask_pop(PlayerState*);
s32 baenablemask_isEnabled(PlayerState*, s32);

#endif 
