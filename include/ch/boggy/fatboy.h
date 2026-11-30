#ifndef __CH_BOGGY_FATBOY_H__
#define __CH_BOGGY_FATBOY_H__

#include "common.h"
#include "core2/particle/particle.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/taxi.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actorfloor.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "ch/baddiesetup.h"
#include "ch/boggy/kids.h"
#include "gc/dialogcamera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieitem.h"
#include "su/baddietaxi.h"
#include "su/deflect.h"
#include "su/expression.h"

struct TaxiCallbacks *_chboggyfatboy_entrypoint_0(void);
void func_80800FAC_chboggyfatboy(Actor* arg0);

#endif
