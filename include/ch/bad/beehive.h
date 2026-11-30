#ifndef __CH_BAD_BEEHIVE_H__
#define __CH_BAD_BEEHIVE_H__

#include "common.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actorlist.h"
#include "core2/actorrespawn.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "su/chase.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
} BadBeehiveActorData;

typedef struct {
    /* 0x00 */ RouteResult unk0;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 home[3];
} BadBeehiveRoute;

#endif
