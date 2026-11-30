#ifndef __BA_SHOWSSUCK_H__
#define __BA_SHOWSSUCK_H__

#include "common.h"
#include "core1/trig.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/collision/dispatch.h"
#include "core2/spline.h"
#include "core2/asset.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "ba/move/spline.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/shoes.h"
#include "ba/yaw.h"
#include "gc/cubesearch.h"
#include "gl/splinefind.h"
#include "gs/propctrl.h"

extern void _bashoessuck_entrypoint_1(PlayerState*, f32[3]);
extern void _bashoessuck_entrypoint_2(PlayerState*);
extern void _bashoessuck_entrypoint_3(PlayerState*);
extern void _bashoessuck_entrypoint_4(PlayerState*);
extern s32 _bashoessuck_entrypoint_5(PlayerState*, f32[3]);

#endif // __BA_SHOWSSUCK_H__
