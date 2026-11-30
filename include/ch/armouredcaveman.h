#ifndef __CH_ARMOUREDCAVEMAN_H__
#define __CH_ARMOUREDCAVEMAN_H__

#include "common.h"
#include "jiggies.h"
#include "core1/bamotor.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/nc/camera_motor2.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "ch/baddiesetup.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "su/deflect.h"
#include "su/eggmisc.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 flag;
    /* 0x14 */ s32 index;
} ArmouredCavemanData;

#endif
