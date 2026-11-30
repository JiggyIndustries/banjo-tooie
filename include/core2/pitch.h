#ifndef __CORE2_PITCH_H__
#define __CORE2_PITCH_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"

void bapitch_update_limited(PlayerState*, f32, f32);
void bapitch_init(PlayerState*);
void bapitch_update(PlayerState*);
void bapitch_setIdeal(PlayerState *, f32);
void bapitch_applyIdeal(PlayerState*);
f32 bapitch_get(PlayerState *);
f32 bapitch_getIdeal(PlayerState *);
void bapitch_setAngularVelocity(PlayerState *, f32, f32);
void bapitch_resetAngularVelocity(PlayerState *);


#endif // __CORE2_PITCH_H__
