#ifndef __CH_FOG_H__
#define __CH_FOG_H__

#include "common.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 dirX;
    /* 0x04 */ f32 dirY;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 timer;
} FogData;

#endif
