#ifndef __CH_BALLOONBOMB_H__
#define __CH_BALLOONBOMB_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/1E2F380.h"
#include "core2/1E691A0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/rand.h"
#include "core2/1EBAA10.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "fx/genlist.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
} BalloonBombActorData;

#endif
