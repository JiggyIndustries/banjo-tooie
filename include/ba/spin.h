#ifndef __BA_SPIN_H__
#define __BA_SPIN_H__

#include <ultra64.h>
#include "core1/trig.h"
#include "ba/marker.h"
#include "ba/model.h"
#include "ba/eyes.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "ba/anim.h"
#include "ba/fpctrl.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/react.h"
#include "ba/roll.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "nc/ba/1p.h"

typedef struct ba_spin_s {
    /* 0x0 */ u8 turns;      // extra full turns
    /* 0x1 */ u8 followCam;  // 1: in first person the camera yaw follows the spin
    /* 0x4 */ f32 startYaw;
} BaSpin;

void _baspin_entrypoint_1(PlayerState* self);
void _baspin_entrypoint_2(PlayerState *self, AssetId, f32, s32, s32);
s32 _baspin_entrypoint_3(PlayerState *self);

#endif // __BA_SPIN_H__
