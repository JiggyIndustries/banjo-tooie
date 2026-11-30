#ifndef __CH_DIGGER_GROUNDGEN_H__
#define __CH_DIGGER_GROUNDGEN_H__

#include "common.h"
#include "ba/activeplayer.h"
#include "core2/particle/dustemitter.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspawn.h"
#include "core2/actorplayer.h"
#include "su/baddieaudioquick.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ BaddieLink link;
    /* 0x08 */ f32 position[3];
} DiggerGroundGenMem;

#endif
