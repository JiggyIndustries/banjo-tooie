#ifndef __SU_BADDIE_DLL_H__
#define __SU_BADDIE_DLL_H__

#include "common.h"
#include "core1/init.h"
#include "core2/gc/bound.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/1EDC7B0.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "gc/cubesearch.h"

void _subaddieDll_entrypoint_0(Actor*);
s32 _subaddieDll_entrypoint_1(Actor*);
s32 subaddieDll_entrypoint_2(Actor*, f32[3]);
s32 _subaddieDll_entrypoint_2(Actor*, f32[3]);
s32 _subaddieDll_entrypoint_3(Actor*);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 _subaddieDll_entrypoint_5(Actor*, Unk80132ED0*);
s32 _subaddieDll_entrypoint_6(Actor*, s32);
void _subaddieDll_entrypoint_7(Actor*, s32);
void _subaddieDll_entrypoint_10(PropId, s16[4]);
s32 _subaddieDll_entrypoint_11(Actor*, s32, s32);
void _subaddieDll_entrypoint_12(s16[4], s16[2]);

#endif
