#ifndef __CH_DIGGER_BOSSSHELL_H__
#define __CH_DIGGER_BOSSSHELL_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/bamotor.h"
#include "core2/particle/particle.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/nc/camera_motor2.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "ch/light/fader.h"
#include "fx/egg.h"
#include "fx/genlist.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
} DiggerBossShellActorData;

#endif
