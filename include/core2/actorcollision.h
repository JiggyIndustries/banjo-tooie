#ifndef __CORE2_ACTORCOLLISION_H__
#define __CORE2_ACTORCOLLISION_H__

#include "common.h"
#include "core2/collision/dispatch.h"
#include "core2/rand.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/particle/dustemitter.h"

CallbackTable *func_80108ED0(void);
CallbackTable *func_80108EDC(void);
CallbackTable *func_80108EE8(void);
s32 func_80108EF4(Prop*, Actor *);
void actorCollision_applyDamage(Unk80132ED0 *, Unk80132ED0 *, s32);
void func_801094E0(f32*, f32);
void func_80109600(Actor*, Unk80132ED0*);
void func_8010963C(Actor*, f32*, Unk80132ED0*);
void func_8010965C(Actor*);
void func_801096C8(Actor*, Unk80132ED0*);
void func_80109704(Actor*, s32, s32, s32, f32, s32, s32, s32);
void func_80109748(f32[3], s32, s32, s32, f32, s32, s32, s32);
void func_80109BEC(f32[3], f32, s32, int (*)(Actor*, s32), s32, Unk80132ED0*);
void func_80109C4C(f32[3], f32, s32, int (*)(Actor*, s32), s32, Unk80132ED0*, MarkerId);
s32 func_80109CC4(f32*, f32, Unk80132ED0*);
s32 func_80109EE0(Actor*, s32);
void func_80109EEC(Actor*, s32);
void func_80109EF4(Actor*, s32);
void func_80109F08(Actor*, s32);
void actorCollision_sendTouched(Unk80132ED0 *, Unk80132ED0 *);
void actorCollision_sendHit(Unk80132ED0 *, Unk80132ED0 *);
void actorCollision_sendKilled(Unk80132ED0 *, Unk80132ED0 *);
s32 actorCollision_sendHitCheck(Unk80132ED0 *, Unk80132ED0 *);
void func_80109FB8(Unk80132ED0*, Unk80132ED0*);
void func_80109FE8(Actor*, s32);
Unk80132ED0* func_8010A01C(f32*, f32*, f32, f32, MarkerId);
void func_8010A2FC(Actor*, f32*, f32*);
void func_8010A3E8(Actor*, f32);
f32 func_8010A40C(Actor*);
s32 func_8010A430(Actor*);
//Disable Actor Collision
s32 actor_disableCollision(Actor*);
//Enable Actor Collision
void actor_enableCollision(Actor*);
//Set Actor Collision
s32 actor_setCollision(Actor*, s32);
//Get Actor Collision State
u32 actor_getCollision(Actor*);
void func_8010A624(Actor*);
void func_8010A63C(Actor*);
u32 func_8010A654(Actor*, s32);
u32 func_8010A698(Actor*);
s32 func_8010A6B0(Actor*, s32);
#endif
