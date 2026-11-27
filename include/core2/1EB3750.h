#ifndef __CORE2_1EB3750_H__
#define __CORE2_1EB3750_H__

#include "common.h"
#include "gameflags.h"

s32 flag_getValue(GameFlag index);
void flag_setValue(GameFlag index, s32 set);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
s32 flag_getMultipleValue(GameFlag, s32);
void flag_setMultipleValue(GameFlag startIndex, s32 set, s32 length);
void func_800D9FFC(void);
void func_800DA048(void);
void func_800DA0B4(void);
void func_800DA0D8(void);
void func_800DA104(void);
void func_800DA188(void);
void func_800DA1E0(void);
void func_800DA238(void);
void func_800DA268(void);
s32 func_800DA944(GameFlag startIndex, s32 length);
s32 func_800DA980(GameFlag, s32);
s32 flag_getAndSetValue(GameFlag, s32);
s32 func_800DAA1C(void);
BAD_RETURN(s32) func_800DAA28(s32);
s32 func_800DAC78(u8*, s32);
#endif
