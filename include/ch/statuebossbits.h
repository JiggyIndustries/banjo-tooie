#ifndef __CH_STATUEBOSSBITS_H__
#define __CH_STATUEBOSSBITS_H__

#include "common.h"
#include "core1/init.h"
#include "core2/particle/particle.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/sfxchannel.h"
#include "ch/doormake.h"
#include "ch/exploder.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 unk10[3];
} StatueBossBitsData;

#endif
