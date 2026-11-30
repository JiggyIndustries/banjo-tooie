#ifndef __CH_BALLOONBOMB_H__
#define __CH_BALLOONBOMB_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/nc/camera_motor2.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "fx/genlist.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
} BalloonBombActorData;

#endif
