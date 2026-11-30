#ifndef __CH_HOT_WATERPOOLBITS_H__
#define __CH_HOT_WATERPOOLBITS_H__

#include "common.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlmtxf.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorlist.h"
#include "ca/pod.h"
#include "ch/door.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

void chhotwaterpoolbits_entrypoint_4(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
void _chhotwaterpoolbits_entrypoint_4(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4);
void chhotwaterpoolbits_entrypoint_5(Actor* arg0, f32 arg1);
void _chhotwaterpoolbits_entrypoint_5(Actor* arg0, f32 arg1);

#endif
