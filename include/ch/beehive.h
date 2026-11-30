#ifndef __CH_BEEHIVE_H__
#define __CH_BEEHIVE_H__

#include "common.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"
#include "su/baddiesect.h"

typedef struct {
    /* 0x00 */ s32 sect;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ f32 home[3];
} BeehiveActorData;

#endif
