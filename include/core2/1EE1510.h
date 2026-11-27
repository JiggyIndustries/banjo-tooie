#ifndef __CORE2_1EE1510_H__
#define __CORE2_1EE1510_H__

#include "common.h"
#include "core2/1EAF950.h"
#include "core2/1EC4CC0.h"
#include "core2/1EDCA30.h"

#include "core2/1EE4020.h"
#include "su/baddieDll.h"
#include "ge/markersDll.h"
#include "props.h"
#include "core2/1E97EF0.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDDC40.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE06E0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "gs/propctrl.h"

CallbackTable* func_80107C20(void);
Actor *actor_new(s32 *, s32, ActorData *, ActorData *(*)(void), Prop *);
Actor* actor_spawnWithYaw_s32(PropId, s32*, s32);
Actor* actor_spawnWithYaw_f32(s32, f32*, s32);
Actor* spawn_child_actor(s32, Actor**);
Actor* func_80108528(s32, f32[3], s32, Actor **);
Actor* func_8010856C(s32, f32[3], f32*);
Actor* func_801085CC(s32, s16[3], s32);
s32 actor_deleteIfFlagSet(Actor*, s32);
void func_80108658(Actor*, s32, s32, Prop*);
void func_801088A8(Actor*, s32, s32, Prop*);
void func_80108944(Actor*, Actor*);
void func_80108A30(s32, f32 *, f32, s32);
void func_80108A8C(s32, s32, s32, s32, s32, s32);
void actor_queueSpawnCall(Actor*, u32);
void __actor_spawnCallCallback(Unk80132ED0*, s32, s32);
void func_80108B8C(Unk80132ED0*, s32, s32);
void actor_queueSpawnCall2(Actor*, s32);
void func_80108C14(void);
Actor*  func_80108C90(PropId, s32*, u32, Prop*);
Prop* func_80108CF4(s32);
Actor* func_80108DC0(PropId, s32*, u32, s32, s32, Prop*);

#endif
