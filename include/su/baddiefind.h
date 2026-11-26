#ifndef __SU_BADDIE_FIND_H__
#define __SU_BADDIE_FIND_H__

#include "common.h"
#include "core2/1E96E60.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC8070.h"
#include "core2/1EDD9C0.h"
#include "core2/1EDFED0.h"

//Find the actor currently present in the scene
Actor* _subaddiefind_entrypoint_0(f32*, s32 propId, s32, f32 *);
Actor* _subaddiefind_entrypoint_1(Actor*, s32, s32, f32 *);
Actor* _subaddiefind_entrypoint_2(s32 propId, s32*);
Actor* _subaddiefind_entrypoint_3(s32 propId, s32*);
s32 _subaddiefind_entrypoint_4(s32 propId, Actor**, s32);
s32 _subaddiefind_entrypoint_5(s32 propId, Actor**, s32, f32*, f32, f32 (*)(f32*, f32*));
s32 _subaddiefind_entrypoint_6(s16*, Actor**, s32);
s32 _subaddiefind_entrypoint_7(Actor*, s32, s32);
Actor* _subaddiefind_entrypoint_8(s32);
s32 _subaddiefind_entrypoint_9(s32 propId);
s32 _subaddiefind_entrypoint_10(Actor*, s32, s32);
Actor* _subaddiefind_entrypoint_11(s32, s32);
Actor* _subaddiefind_entrypoint_12(s32);
#endif
