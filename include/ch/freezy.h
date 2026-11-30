#ifndef __CH_FREEZY_H__
#define __CH_FREEZY_H__

#include "common.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/viewport.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorlayer.h"
#include "ch/baddiesetup.h"
#include "ch/newfreezy.h"
#include "fx/twinkle.h"
#include "su/baddieaudioquick.h"
#include "su/baddielink.h"
#include "su/deflect.h"
#include "su/freezy.h"

void _chfreezy_entrypoint_1(Actor *, s16[3]);
void _chfreezy_entrypoint_2(Unk80132ED0*, s32, s32, s32, s32);

#endif
