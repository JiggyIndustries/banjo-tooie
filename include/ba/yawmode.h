#ifndef __BA_YAWMODE_H__
#define __BA_YAWMODE_H__

#include "common.h"

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "core1/trig.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"

void func_8009CF98(PlayerState*);
void func_8009CFD8(PlayerState *, f32);
void func_8009CFE8(PlayerState*);
void func_8009D088(PlayerState*);
void func_8009D2D8(PlayerState *, s32);
s32 func_8009D2E4(PlayerState*);
void func_8009D2F0(PlayerState *, s32, f32);
void func_8009D3A8(PlayerState *, s32);

#endif // __BA_YAWMODE_H__
