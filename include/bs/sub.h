#ifndef __BS_SUB__
#define __BS_SUB__


#include <ultra64.h>
#include "common.h"
#include "core2/font/print.h"
#include "bs/mum/move.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/bounce.h"
#include "ba/data.h"
#include "ba/fpctrl.h"
#include "ba/key.h"
#include "ba/move/thrust.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/spin.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"
#include "ba/sub.h"
#include "bs/rest.h"
#include "bs/state.h"
#include "core2/playerutils.h"
#include "ba/eyeblink_data.h"
#include "ba/bubbles.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "ba/iFrame.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/map/gsworld.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/anctrl.h"
#include "fx/airbub.h"
#include "player.h"

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 sprite;
} BsSubParticle;


#endif // __BS_SUB__
