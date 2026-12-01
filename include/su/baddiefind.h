#ifndef __SU_BADDIE_FIND_H__
#define __SU_BADDIE_FIND_H__

#include "common.h"
#include "core2/gccube.h"
#include "core2/cubeprop.h"
#include "core2/ml.h"
#include "core2/baddiemem.h"
#include "core2/actorlist.h"

//Find the actor currently present in the scene
Actor* _subaddiefind_entrypoint_0(f32*, PropId propId, s32, f32 *);
Actor* _subaddiefind_entrypoint_1(Actor*, PropId, s32, f32 *);
Actor* _subaddiefind_entrypoint_2(PropId propId, s32*);
Actor* _subaddiefind_entrypoint_3(PropId propId, s32*);
s32 _subaddiefind_entrypoint_4(PropId propId, Actor**, s32);
s32 _subaddiefind_entrypoint_5(PropId propId, Actor**, s32, f32*, f32, f32 (*)(f32*, f32*));
s32 _subaddiefind_entrypoint_6(s16*, Actor**, s32);
s32 _subaddiefind_entrypoint_7(Actor*, PropId, s32);
Actor* _subaddiefind_entrypoint_8(s32);
s32 _subaddiefind_entrypoint_9(PropId propId);
s32 _subaddiefind_entrypoint_10(Actor*, PropId, s32);
Actor* _subaddiefind_entrypoint_11(PropId, s32);
Actor* _subaddiefind_entrypoint_12(s32);
#endif
