#ifndef __BA_ACTIVEMODULES_H__
#define __BA_ACTIVEMODULES_H__

#include "bs/firstp.h"
#include "physicstypes.h"
#include "ba/anim.h"
#include "ba/playerstate.h"
#include "ba/yaw.h" // for YawType
#include "ba/move/goto.h"
#include "ba/move/ledge.h"
#include "ba/move/hover.h"
#include "ba/move/spline.h"
#include "ba/move/thrust.h"
#include "ba/stick.h"
#include "core2/playerutils.h"
#include "ba/underwater.h"
#include "ba/groundprobe.h"
#include "core2/climb.h"
#include "ba/playerposition.h"
#include "ba/stepfx.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/float_asm.h"

s32 func_8009AD70(void);
s32 func_8009AD78(PlayerState*, s32);
void func_8009AD88(PlayerState *);
void func_8009AD90(PlayerState*);
void func_8009ADF0(PlayerState*, s32, s32);

#endif
