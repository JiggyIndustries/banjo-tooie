#ifndef __CORE2_1EB45C0_H__
#define __CORE2_1EB45C0_H__

#include "common.h"
#include "core2/1E80A70.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"

void itemscore_timeScores_clear(void);
s32 itemscore_timeScores_getTotal(void);
u16 itemscore_timeScores_get(s32);
void itemscore_timeScores_update(void);
s32 itemscore_timeScores_getTotalFromSaveData(u8 *);
s32 itemscore_timeScores_getFromSaveData(u8 *, s32);
void time_to_string(char*, s32);
int func_800DB9B0(void);
#endif
