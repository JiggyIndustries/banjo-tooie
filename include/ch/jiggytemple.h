#ifndef __CH_JIGGYTEMPLE_H__
#define __CH_JIGGYTEMPLE_H__

#include "common.h"
#include "core1/bamotor.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/collectable.h"
#include "core2/huditem.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/timescore.h"
#include "core2/nc/camera_motor2.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "ba/playerapi.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorplayer.h"
#include "ca/pod.h"
#include "ch/door.h"
#include "ch/doormake.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/fade.h"
#include "su/jiggy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ f32 fade;
    /* 0x08 */ f32 progress;
    /* 0x0C */ u8 sfx;
    /* 0x10 */ f32 rate;
    /* 0x14 */ Emitter *particles;
    /* 0x18 */ s32 unk18;
} JiggyTempleData;

#endif
