#ifndef __BA_FLOORREGION_H__
#define __BA_FLOORREGION_H__

#include <ultra64.h>
#include "ba/playerstate.h"
#include "player.h"
#include "core2/playerutils.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "ba/camera.h"
#include "core2/gc/bound.h"
#include "ba/playerapi.h"
#include "core2/nc/dynamicCamera.h"

void func_80090B98(PlayerState *);
void func_80090C28(PlayerState *self, s32 arg1);
void func_80090C34(PlayerState*);
s32 func_80090E24(PlayerState*);
s32 func_80090E30(PlayerState*);

#endif