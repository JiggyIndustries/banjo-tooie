#ifndef __GC_EGG_H__
#define __GC_EGG_H__

#include "common.h"
#include "core2/abilityprogress.h"
#include "core2/gamestate.h"

s32 _gcegg_entrypoint_0(MarkerId);
s32 _egg_getTypeFromPropId(PropId);
s32 _egg_getSwapSound(s32 eggType);
s32 _gcegg_entrypoint_3(s32 eggType);
s32 _gcegg_entrypoint_4(s32 eggType);
//Get Inventory Id of given egg
s32 _egg_getInventoryId(s32);
//Do we have the given egg type
int _egg_hasAbility(s32);
int _gcegg_entrypoint_7(s32);

#endif
