#ifndef __BA_MODELAPPENDAGES_H__
#define __BA_MODELAPPENDAGES_H__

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
#include "ba/water.h"

s32 func_800A06E0(void);
// func_800A06E8
void func_800A0714(PlayerState*, s32);
s32 func_800A0C20(PlayerState*);
f32 player_getLeftEyelidHeight(PlayerState*);
f32 player_getRightEyelidHeight(PlayerState*);
void func_800A0C44(PlayerState*);
void func_800A0CD0(PlayerState*, s32);
void func_800A0CDC(PlayerState *, s32);
void func_800A0CE8(PlayerState *, s32);
void func_800A0CF4(PlayerState *, s32);
void func_800A0D14(PlayerState *, s32, f32);
void func_800A0D44(PlayerState*, s32);
void func_800A0D68(PlayerState*, s32);
void player_setLeftEyelidHeight(PlayerState*, f32);
void player_setRightEyelidHeight(PlayerState*, f32);
void func_800A0D94(PlayerState*, s32);
void func_800A0DA0(PlayerState *, s32);
void func_800A0DAC(PlayerState *, s32);
void func_800A0DB8(PlayerState*, s32);
void func_800A0DC4(PlayerState *, s32);
void func_800A0DD0(PlayerState *, s32);
void func_800A0DDC(PlayerState*);

#endif // __BA_MODELAPPENDAGES_H__
