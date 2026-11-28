#ifndef __CORE2_1EAD6C0_H__
#define __CORE2_1EAD6C0_H__

#include "common.h"
#include "cheats.h"
#include "core2/1EA0690.h"
#include "core2/1EAAD80.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"

s32 cheat_isTypeable(s32);
s32 cheat_isAvailable(s32);
//Is Cheat Active
s32 cheat_isActive(u32);
s32 cheat_canEnter(s32);
s32 cheat_isNotAvailable(s32);
void cheat_setTypeable(s32);
void cheat_setAvailable(s32);
void cheat_setActive(s32, s32);
u16 cheat_getPortrait(s32);
void cheat_applyItemMaxCounts(u32);
s32 cheat_getItemAbility(s32);
void cheat_updateItemHud(s32, s32);
void cheat_setItemInfinite(s32, s32);
void cheat_setItemMaxCountDefault(s32, s32);
void cheat_setItemMaxCountDoubled(s32, s32);

#endif
