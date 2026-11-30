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

#include "core2/anim/anim_buffer.h"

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

#endif
