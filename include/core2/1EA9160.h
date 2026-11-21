#ifndef __CORE2_1EA9160_H__
#define __CORE2_1EA9160_H__

#include "common.h"
#include "ch/baddiesetup.h"
#include "core2/1EC8070.h"

s32 func_800CF87C();
s32 collectable_setJinjoPattern();
void func_800CFBC8(Actor*, u32, s32, s32);
u32 collectable_getTotalInLevel(s32, s32);
s32 collectable_getCollectedInLevel(s32, s32);
s32 func_800D035C(s32 a0);
void func_800D053C(u32, u32);
void func_800D0594(s32, s32, s16);
void func_800D05E4(s32, s32, s32);
s32 func_800D0634(u32, u32);
//Get Associated Level Id of given item
s32 func_800D06D4(s32 itemIndex, s32 itemType);
void func_800D0778(s32, s32, s32*);
//Check if collectable is valid type
s32 collectable_getStartIdx(s32 itemType);
void func_800CF870(s32);
s32 func_800CFFBC(u32, s32);
//Get Total Number of Given Object
s32 collectable_getTotalCount(s32 itemType);
s32 collectable_getSpawnFlag(s32, s32);
s32 collectable_getCollectedFlag(s32, s32);
//Is Item Spawned
s32 collectable_isSpawned(u32, u32);
void collectable_setSpawnedFalse(s32, s32);
//Is Item Collected
s32 collectable_isCollected(u32, u32);
void collectable_collectItem(s32, u32);
void func_800D0C78(u32, u32, u32);
//Set Item Collected Flag
void collectable_collectItem(s32, u32);
//Spawn Collectable
void collectable_spawnItem(u32, u32, f32*, u32, Unk80132ED0*);
//Get Total Number of Jinjos of Type
s32 func_800D129C(u32);
//Get Total Number of Jinjos Collected of Type
u32 collectable_getNumJinjoCollectedColor(u32 JinjoColor);

#endif
