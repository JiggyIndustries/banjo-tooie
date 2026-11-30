#ifndef __BS_DRONE_XFORM__
#define __BS_DRONE_XFORM__


#include <ultra64.h>
#include "common.h"
#include "core1/trig.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/lookat.h"
#include "ba/sfx.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/collision/raycast.h"
#include "core2/view.h"
#include "core2/transformation.h"
#include "core2/time.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/nc/camera_motor2.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/dronemem.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "bs/state.h"

// func_80800000_bsdronexform
// func_80800050_bsdronexform
// func_808000E4_bsdronexform
// func_808002CC_bsdronexform
// func_80800304_bsdronexform
// func_808003BC_bsdronexform
// func_808003CC_bsdronexform
// func_808003DC_bsdronexform
// func_808003EC_bsdronexform
// func_8080051C_bsdronexform
// bsdronexform_entrypoint_0
void _bsdronexform_entrypoint_0(BoneTransformList *arg0, s32 arg1);
void func_8080069C_bsdronexform(PlayerState* self);
// func_808006BC_bsdronexform
// func_80800704_bsdronexform
// func_80800714_bsdronexform
// func_80800724_bsdronexform
// func_80800758_bsdronexform
// bsdronexform_entrypoint_1
// bsdronexform_entrypoint_2
// func_80800B5C_bsdronexform
// bsdronexform_entrypoint_3

#endif // __BS_DRONE_XFORM__
