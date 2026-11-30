#ifndef __CH_BAD_SHAD_H__
#define __CH_BAD_SHAD_H__

#include "common.h"
#include "core1/init.h"
#include "core2/collision/dispatch.h"
#include "core2/timescore.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorfloor.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "ch/baddiesetup.h"
#include "su/baddiefade.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ s32 time;
    /* 0x04 */ u32 flags;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 dist;
} ShadActorData;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 flags;
} ShadCollisionTri;

void _chbadshad_entrypoint_1(Actor*, f32*, f32);
s32 _chbadshad_entrypoint_2(Actor*, s32, f32, f32*);
void _chbadshad_entrypoint_3(Actor*, f32*, s32, f32, s16*);
void _chbadshad_entrypoint_4(Unk80132ED0*, s32, f32, f32, f32);

#endif
