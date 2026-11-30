#ifndef __SU_EGG_MOVE_H__
#define __SU_EGG_MOVE_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/collision.h"
#include "core2/actor_array.h"
#include "core2/actorlist.h"

struct CollisionTri;

void _sueggmove_entrypoint_0(Unk80132ED0*, Unk80132ED0*);
Unk80132ED0* _sueggmove_entrypoint_1(Unk80132ED0*);
s32 _sueggmove_entrypoint_2(Unk80132ED0*);
void _sueggmove_entrypoint_4(Actor *);
void _sueggmove_entrypoint_5(Actor*, s32);
void _sueggmove_entrypoint_6(Actor*, f32, f32);
void _sueggmove_entrypoint_7(Actor*, f32*);
void _sueggmove_entrypoint_9(Actor *);
void sueggmove_entrypoint_8(Actor*, s32);
struct CollisionTri *_sueggmove_entrypoint_10(f32 *, f32 *);

#endif
