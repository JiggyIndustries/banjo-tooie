#ifndef __CORE2_INVENTORY_H__
#define __CORE2_INVENTORY_H__

#include "common.h"
#include "core1/init.h"
#include "core2/huditem.h"
#include "memory.h"
#include "items.h"
#include "gl/gamedata.h"

void inventory_relocate(void);
void inventory_setup(void);
void inventory_free(void);
void inventory_defrag(void);
void inventory_updateHud(void);
void inventory_addValue(s32, s32);
void inventory_decrementValue(s32);
//Inventory Item by 0 to show item value
void inventory_showValue(s32);
//Increment Inventory Value
void inventory_incrementValue(s32);
void inventory_setValueWithHud(u32, u32, u32);
void inventory_refresh(s32, u32);
void inventory_setMaxCount(s32, s32, s32);
//Get Inventory Value
s32 inventory_getValue(s32 a0);
u32 inventory_getMaxCount(u32);
s32 inventory_getDefaultMaxCount(s32);
s32 inventory_getInventIdFromPropId(PropId);
s32 inventory_hasZeroItems(s32);
s32 func_800D1C5C(u32);
void func_800D1C78(u8*, u32);
void func_800D1DFC(u8*);
s32 func_800D1F34(u8*, s32);

#endif
