#ifndef __CORE2_FLAGS_BITFIELD_H__
#define __CORE2_FLAGS_BITFIELD_H__

#include "common.h"
#include "gameflags.h"

s32 flag_getValue(GameFlag index);
void flag_setValue(GameFlag index, s32 set);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
s32 flag_getMultipleValue(GameFlag, s32);
void flag_setMultipleValue(GameFlag startIndex, s32 set, s32 length);
void func_800D9FFC(void);
void flag_clearBlock0(void);
void flag_initBlock1(void);
void flag_initBlock2(void);
void flag_initBlock3(void);
void flag_freeBlocks(void);
void flag_defragBlocks(void);
void flag_clearGlobalFlags(void);
void flag_clearBlock5(void);
s32 flag_incrementMultipleValue(GameFlag startIndex, s32 length);
s32 flag_countTrue(GameFlag, s32);
s32 flag_getAndSetValue(GameFlag, s32);
s32 flag_getBlock0(void);
BAD_RETURN(s32) flag_setBlock0(s32);
s32 flag_getValueFromSaveData(u8*, s32);
#endif
