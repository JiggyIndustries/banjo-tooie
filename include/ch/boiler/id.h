#ifndef __CH_BOILER_ID_H__
#define __CH_BOILER_ID_H__

#include "common.h"
#include "core1/trig.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/hudtimer.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorlist.h"
#include "core2/actorplayer.h"
#include "gl/id.h"
#include "ml/wave.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefind.h"
#include "su/baddielink.h"

void _chboilerid_entrypoint_1(s32, Vtx*, Vtx*, s32, Unk80132ED0*);
void _chboilerid_entrypoint_2(s32, Vtx*, Vtx*, s32, Unk80132ED0*);
void _chboilerid_entrypoint_3(s32, Vtx*, Vtx*, s32, Unk80132ED0*);
void _chboilerid_entrypoint_4(s32, Vtx*, Vtx*, s32, Unk80132ED0*);
void chboilerid_entrypoint_5(Actor*);
void _chboilerid_entrypoint_5(Actor*);
void _chboilerid_entrypoint_6(Actor*, f32);

#endif
