#ifndef __CORE2_1E7AB30_H__
#define __CORE2_1E7AB30_H__

#include "common.h"

#include <ultra64.h>

#include "overlays/ba/playerstate.h"

void func_800A1364();
void func_800A13A0();
void func_800A16BC(s32);
s32 player_getCurrentHealth(PlayerState *);
void player_affectCurrentHealth(PlayerState *, s32);

#endif // __CORE2_1E7AB30_H__
