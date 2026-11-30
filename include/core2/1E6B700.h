#ifndef __CORE2_1E6B700_H__
#define __CORE2_1E6B700_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core2/bs/player_spawn.h"
#include "core2/timescore.h"
#include "core2/character.h"
#include "core2/actorevent.h"

void baenablemask_free(PlayerState*);
void baenablemask_init(PlayerState*);
void baenablemask_push(PlayerState*, s32);
void baenablemask_pop(PlayerState*);
s32 baenablemask_isEnabled(PlayerState*, s32);
void func_80091EA8(PlayerState*);
void func_80091EC8(PlayerState*);
void func_80091EF0(PlayerState*);
void func_80091F30(PlayerState*);
void func_80091F74(PlayerState*, s32);
s32 func_80091FE4(void);

#endif 
