#ifndef __CORE2_ACTORSPAWN_H__
#define __CORE2_ACTORSPAWN_H__

#include "common.h"
#include "core2/asset.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/actormodel.h"

#include "core2/actorlayer.h"
#include "su/baddieDll.h"
#include "ge/markersDll.h"
#include "props.h"
#include "core2/map/mapModel.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorfloor.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorrespawn.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "gs/propctrl.h"

CallbackTable* func_80107C20(void);
Actor *actor_new(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);
Actor* actor_spawnWithYaw_s32(PropId, s32*, s32);
Actor* actor_spawnWithYaw_f32(PropId, f32*, s32);
Actor* spawn_child_actor(PropId, Actor**);
Actor* func_80108528(PropId, f32[3], s32, Actor **);
Actor* func_8010856C(PropId, f32[3], f32*);
Actor* func_801085CC(PropId, s16[3], s32);
s32 actor_deleteIfFlagSet(Actor*, s32);
void func_80108658(Actor*, s32, s32, Prop*);
void func_801088A8(Actor*, s32, s32, Prop*);
void func_80108944(Actor*, Actor*);
void func_80108A30(s32, f32 *, f32, s32);
void func_80108A8C(PropId, s32, s32, s32, s32, s32);
void actor_queueSpawnCall(Actor*, u32);
void __actor_spawnCallCallback(Unk80132ED0*, s32, s32);
void func_80108B8C(Unk80132ED0*, s32, s32);
void actor_queueSpawnCall2(Actor*, s32);
void func_80108C14(void);
Actor*  func_80108C90(PropId, s32*, u32, Prop*);
Prop* func_80108CF4(s32);
Actor* func_80108DC0(PropId, s32*, u32, s32, s32, Prop*);

#endif
