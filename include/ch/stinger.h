#ifndef __CH_STINGER_H__
#define __CH_STINGER_H__

#include <ultra64.h>
#include "common.h"
#include "core1/trig.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/collision/dispatch.h"
#include "core2/collider.h"
#include "core2/cubecollision.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "su/missilehome.h"

typedef struct {
    /* 0x00 */ MissileHome missile;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ u8 unk28;
} StingerMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 unk1C;
} StingerData;

Unk80132ED0* _chstinger_entrypoint_0(f32[3], f32[3], f32[3], f32, s32);

#endif // __Ch_STINGER_H__
