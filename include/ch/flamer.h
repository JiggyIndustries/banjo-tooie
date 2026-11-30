#ifndef __CH_FLAMER_H__
#define __CH_FLAMER_H__

#include "common.h"
#include "memory.h"
#include "core2/map/mapModel.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/sprite/render.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlmtxf.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "ch/baddiesetup.h"
#include "ch/light/fader.h"
#include "su/baddieaudioloop.h"
#include "su/baddielink.h"
#include "su/baddievolume.h"

void _chflamer_entrypoint_1(Actor*, Unk80132ED0*);
void _chflamer_entrypoint_2(Unk80132ED0*, s32);

#endif
