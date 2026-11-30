#ifndef __CH_TNT_DETONATOR_H__
#define __CH_TNT_DETONATOR_H__

#include "common.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/vec3farray.h"
#include "core2/nc/camera_motor2.h"
#include "core2/sprite/render.h"
#include "core2/ml.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/baddiemem.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "ca/pod.h"
#include "fx/genlist.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefade.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} TntDetonatorData;

s32 _chtntdetonator_entrypoint_1(Actor*, s32);

#endif
