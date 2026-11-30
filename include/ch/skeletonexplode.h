#ifndef __CH_SKELETONEXPLODE_H__
#define __CH_SKELETONEXPLODE_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/anctrl.h"
#include "core2/anim/animcache.h"
#include "ba/model.h"
#include "core2/anim/anim_defrag.h"
#include "core2/map/mapModel.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/anim/bonetransformlist.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actormodel.h"
#include "core2/actoranctrl.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "ch/baddiesetup.h"
#include "db/skeleton.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

void _chskeletonexplode_entrypoint_0(s32, s32, s32, s32, s32, s32);
void _chskeletonexplode_entrypoint_3(Actor*, s32, s32);
void _chskeletonexplode_entrypoint_4(Actor*, s32);
void _chskeletonexplode_entrypoint_5(Actor*, s32);
void _chskeletonexplode_entrypoint_6(Actor *, f32[3], s32, s32);
void _chskeletonexplode_entrypoint_7(Actor*, f32*);
void _chskeletonexplode_entrypoint_8(Actor*, s16*);

#endif
