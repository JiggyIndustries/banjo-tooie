#ifndef __BA_MOVE_SPLINE_H__
#define __BA_MOVE_SPLINE_H__

#include "common.h"
#include "core1/trig.h"
#include "ba/playerposition.h"
#include "core2/spline.h"
#include "core2/asset.h"
#include "core2/collision/polydetect.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/stick.h"

extern void _bamovespline_entrypoint_0(PlayerState *self, f32[3]);
extern s32 _bamovespline_entrypoint_1(PlayerState *self, f32);
extern s32 _bamovespline_entrypoint_2(PlayerState *self);
extern s32 _bamovespline_entrypoint_3(PlayerState *self);
extern s32 _bamovespline_entrypoint_4(PlayerState *self);
extern void _bamovespline_entrypoint_5(PlayerState *);
extern void _bamovespline_entrypoint_6(PlayerState*);
extern void _bamovespline_entrypoint_7(PlayerState*, s32);
extern void _bamovespline_entrypoint_8(PlayerState*);
extern void _bamovespline_entrypoint_9(PlayerState*, f32);
extern void _bamovespline_entrypoint_10(PlayerState*);

#endif // __BA_MOVE_SPLINE_H__
