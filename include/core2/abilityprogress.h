#ifndef __CORE2_ABILITYPROGRESS_H__
#define __CORE2_ABILITYPROGRESS_H__

#include "common.h"
#include "abilities.h"

struct ZoomBox;

void ability_setUsedWithJingle(s32);
s32 ability_hasUsed(s32);
s32 ability_getValue(AbilityId); 
void ability_giveStartingAbilities(void);
void ability_setValueWithEvent(s32, s32);
void ability_setValue(AbilityId, s32 set); 
void ability_offsetSetValue(s32, s32 set);
struct ZoomBox *func_800C7150(struct ZoomBox *);
void func_800C7170(void);
void func_800C2E40(u8);
void func_800C6E58(void);
s32 func_800C710C(s32);
void func_800C718C(void);
#endif // __CORE2_ABILITYPROGRESS_H__
