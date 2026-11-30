#ifndef __CH_ANGLERBOSS_BUBBLE_H__
#define __CH_ANGLERBOSS_BUBBLE_H__

#include "common.h"
#include "core1/trig.h"
#include "core1/joy.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/viewport.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "ch/bubble.h"
#include "su/baddieaudioquick.h"

typedef struct {
    /* 0x00 */ f32 timer;
    /* 0x04 */ s32 presses;
    /* 0x08 */ u8 pad8[0x14];
    /* 0x1C */ f32 period;
} AnglerBossBubbleData;

#endif
