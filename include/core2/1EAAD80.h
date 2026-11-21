#ifndef __CORE2_1EAAD80_H__
#define __CORE2_1EAAD80_H__

#include "common.h"
s32 inventory_setup();
void inventory_free();
void func_800D162C();
void inventory_addValue(s32, s32);
void inventory_decrementValue(s32);
void inventory_showValue(s32);
//Increment Inventory Value
void inventory_incrementValue(s32);
void func_800D1864(u32, u32, u32);
s32 inventory_getValue(s32 a0);
u32 func_800D1A6C(u32);
s32 inventory_hasZeroItems(s32);
s32 func_800D1C5C(u32);

#endif
