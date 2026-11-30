#ifndef __BA_WATER_H__
#define __BA_WATER_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/physics.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/1E82660.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "fx/airbub.h"
#include "fx/ripple.h"
#include "fx/splash.h"
#include "fx/splash25d.h"
#include "player.h"

s32 func_800A0E50(void);
f32 func_800A0E58(PlayerState*);
void func_800A0E64(PlayerState*); 
s32 player_isGrounded(PlayerState*);
s32 func_800A0FD8(PlayerState*);
s32 func_800A0FE4(PlayerState*);
void func_800A0FF0(PlayerState*); 
void func_800A1040(PlayerState *);
void func_800A106C(PlayerState *, f32, f32);
void func_800A10A0(PlayerState*);

#endif // __BA_WATER_H__
