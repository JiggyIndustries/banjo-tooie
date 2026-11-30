#ifndef __CH_TNT_BOX_H__
#define __CH_TNT_BOX_H__

#include "common.h"
#include "core1/init.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "ch/light/fader.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "su/baddiejoy.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ f32 velocity[3];
} TntBoxData;

#endif
