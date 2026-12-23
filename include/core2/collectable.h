#ifndef __CORE2_COLLECTABLE_H__
#define __CORE2_COLLECTABLE_H__

#include "common.h"
#include "core2/1EDC7B0.h"
#include "props.h"

#include "collectableTypes.h"
#include "ch/baddiesetup.h"
#include "ch/bounce.h"
#include "su/baddieDll.h"

#include "core2/vtx/gclights.h"
#include "core2/flags_bitfield.h"
#include "core2/rand.h"

#include "core2/ml.h"
#include "core2/musicplayer.h"
#include "core2/actorevent.h"
#include "core2/actorlist.h"

#include "core2/actorspawn.h"
#include "ch/nests.h"

void func_800CF870(s32);
s32 func_800CF87C(void);
void func_800CF9E4(s32, s32, s32);
s32 collectable_getSpecialColorIdx_DUPE(s32, CollectableId);
s32 collectable_setJinjoPattern(void);
void collectable_setupActor(Actor*, s32, CollectableId, s32);
s32 collectable_getTotalInLevel(CollectableId, s32);
s32 collectable_isValidIndex(s32, CollectableId);
//Get Total Number of Given Object
s32 collectable_getCollectedInLevel(CollectableId, s32);
s32 collectable_getCollectedTotal(CollectableId);
s32 collectable_isCollectedInSaveData(u8 *, s32, CollectableId);
s32 collectable_getCollectedCountInSaveData(u8 *, CollectableId);
void func_800D053C(u32, u32);
void collectable_setMapForJiggy(s32, CollectableId, s16);
void collectable_setMarkerForJiggy(s32, CollectableId, ActorMarker*);
ActorMarker *collectable_getMarkerForJiggy(s32, CollectableId);
s16 func_800D0684(s32, CollectableId);
//Get Associated Level Id of given item
s32 func_800D06D4(s32 itemIndex, CollectableId itemType);
void func_800D0778(s32, s32, f32*);
void collectable_getJiggyCoords(s32, CollectableId, f32*);
//Check if collectable is valid type
s32 collectable_getStartIdx(CollectableId itemType);
s32 collectable_getTotalCount(CollectableId itemType);
s32 collectable_getSpawnFlag(s32, CollectableId);
s32 collectable_getCollectedFlag(s32, CollectableId);
//Is Item Spawned
s32 collectable_isSpawned(s32, CollectableId);
void collectable_setSpawnedTrue(s32, CollectableId);
void collectable_setSpawnedFalse(s32, CollectableId);
//Is Item Collected
s32 collectable_isCollected(s32, CollectableId);
void collectable_collectItem(s32, CollectableId);
void collectable_setJiggySpawnedAndCollected(s32, CollectableId, u32);
//Set Item Collected Flag
s32 collectable_getJinjoColor(s32);
ActorMarker* collectable_itemSetup(s32, f32*, s32, ActorMarker*);
//Spawn Collectable
void collectable_spawnItem(u32, CollectableId, f32*, u32, ActorMarker*);
ActorMarker* func_800D10D4(s32, CollectableId, f32*, u32, ActorMarker*);
//Despawn Collectable
void func_800D119C(s32, CollectableId);
void collectable_getJiggyMarkerPosition(s32, CollectableId, f32*);
void func_800D1254(s32, CollectableId, f32*);
//Get Total Number of Jinjos of Type
s32 collectable_getNumJinjoOfColor(u32);
//Get Total Number of Jinjos Collected of Type
s32 collectable_getNumJinjoCollectedColor(s32 JinjoColor);
s32 func_800D13E8(s32, s32);

#endif
