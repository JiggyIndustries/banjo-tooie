#ifndef __CORE2_ANIM_ANIMCACHE_H__
#define __CORE2_ANIM_ANIMCACHE_H__

#include "common.h"
#include "ba/anim.h"
#include "core2/anctrl.h"
#include "ba/key.h"
#include "core1/heap.h"
#include "core2/anim/anim_defrag.h"
#include "core2/inventory.h"
#include "core2/asset.h"
#include "core2/actorlist.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "core2/anim/animationfile.h"

struct DbSkeleton;

void animCache_init(void);
void animCache_free(void);
void animCache_flushStale(void);
void animCache_flushAll(void);
void animCache_update(void);
s16 animCache_getNew(void);
s32 animCache_inUse(s16);
void animCache_release(s16);
s32 animCache_getBoneTransformList(s16, BoneTransformList**);
void animCache_defrag(void);
void func_8008BBF0(Animation*, s32);
void func_8008BC2C(Animation*);
void func_8008BC4C(Animation*);
s32 func_8008BC6C(Animation*, s32);
s32 func_8008BC94(Animation*);
s32 func_8008BCB4(Animation*);
BoneTransformList* func_8008BCEC(Animation*, s32);
BoneTransformList* func_8008BD1C(Animation*);
BoneTransformList* func_8008BD3C(Animation*);
BoneTransformList* func_8008BD74(Animation*);
void func_8008BD94(Animation*);
void func_8008BEB4(Animation*);
void func_8008C038(Animation*);
void func_8008C0AC(Animation*);
s32 func_8008C0B8(void);
s32 func_8008C0C0(Animation*);
f32 func_8008C0C8(Animation*);
f32 func_8008C0D0(Animation*);
void func_8008C0D8(Animation*);
void func_8008C124(Animation*, s32);
void func_8008C1B8(Animation*, s32);
void func_8008C1C0(Animation*, f32);
void func_8008C1CC(Animation*, s32);
void func_8008C1D4(Animation*, void (*)(BoneTransformList*, s32));
void func_8008C1DC(Animation*, s32);
void func_8008C1E4(Animation*, f32);
void func_8008C1F0(Animation*, s32);
void func_8008C200(s16, struct DbSkeleton *, Animation*);
void func_8008C238(s16, struct DbSkeleton *, Animation*);
void func_8008C270(Animation*);
BoneTransformList* func_8008C27C(Animation*);

#endif
