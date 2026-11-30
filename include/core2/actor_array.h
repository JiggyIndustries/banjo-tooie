#ifndef __CORE2_ACTOR_ARRAY_H__
#define __CORE2_ACTOR_ARRAY_H__

#include "common.h"
#include "su/baddiefade.h"
#include "core2/asset.h"
#include "core2/viewport.h"
#include "core2/1EDC7B0.h"
#include "ch/bounce.h"
#include "core1/trig.h"
#include "core1/handle.h"
#include "core2/map/mapModel.h"
#include "core2/timescore.h"
#include "core2/vec3farray.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actoranctrl.h"
#include "core2/actorfloor.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorlight.h"
#include "core2/actorrespawn.h"
#include "core2/1EE1500.h"
#include "core2/actorplayer.h"
#include "core2/sharedanim.h"
#include "core2/anctrl.h"
#include "overlays.h"
#include "su/autobaddies.h"
#include "su/baddieaudioloop.h"
#include "su/baddiezone.h"

struct BaddieItem;

void func_800FF390(void);
void func_800FF44C(void);
void func_800FF4A4(Actor*);
void actorList_unloadAll(void);
void func_800FF62C(void);
void actorMarker_mark_delete(Unk80132ED0*);
void actor_mark_delete(Actor*);
void func_800FFB74(void);
void func_800FFBE4(void);
void func_800FFBEC(void);
void func_800FFC14(void);
void func_800FFC3C(void);
void func_800FFC90(void);
void func_800FFD10(s32);
void func_800FFDBC(void);
void func_800FFE08(void);
void* __actor_reallocAdditionalMem(Actor*, u32, u32);
void *actor_reallocAdditionalMem(Actor*, s32, u32);
void* actor_getAdditionalMem(Actor*, u32);
struct BaddieItem *actor_getOrAllocAdditionalMem(Actor*, s32, s32);
void func_80100120(Actor*);
void func_801002C0(void);

//Get ActorData for given actor
ActorData* actor_getActorData(Actor*);
int actor_shouldUpdate(Actor*, f32[3]);

#endif
