#ifndef __CH_TORPEDO_H__
#define __CH_TORPEDO_H__

#include "common.h"
#include "core2/particle/particle.h"
#include "core2/collision/dispatch.h"
#include "core2/vtx/gclights.h"
#include "core2/collider.h"
#include "core2/cubecollision.h"
#include "core2/time.h"
#include "core2/nc/camera_motor2.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "ch/light/fader.h"
#include "fx/airbub.h"
#include "fx/dlsmoke.h"
#include "su/missilehome.h"

typedef void (*TorpedoCallback)(Unk80132ED0* marker, s32 msg, s32 arg);

typedef struct {
    /* 0x00 */ MissileHome missile;
    /* 0x14 */ f32 prevPos[3];
    /* 0x20 */ f32 timer;
    /* 0x24 */ f32 waterY;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ TorpedoCallback callback;
    /* 0x30 */ s32 callbackArg;
} TorpedoMem;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 unk1C;
} TorpedoData;

Unk80132ED0* _chtorpedo_entrypoint_0(f32 position[3], f32 arg1[3], f32 velocity[3], TorpedoCallback callback, s32 arg4, f32 waterY);

#endif
