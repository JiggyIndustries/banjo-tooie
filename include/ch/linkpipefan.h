#ifndef __CH_LINKPIPEFAN_H__
#define __CH_LINKPIPEFAN_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "ch/skeletonexplode.h"
#include "gl/id.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 prevYaw;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 timer;
} LinkPipeFanData;

void chlinkpipefan_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
void _chlinkpipefan_entrypoint_0(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);

#endif
