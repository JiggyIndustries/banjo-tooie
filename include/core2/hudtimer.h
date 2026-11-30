#ifndef __CORE2_HUDTIMER_H__
#define __CORE2_HUDTIMER_H__

#include "common.h"
#include "ba/playerstate.h"

void func_800CDFD0(Unk80132ED0*);
void func_800CE2DC(void);
void func_800CE308(void);
void func_800CE524(void);
void func_800CE7DC(void);
void func_800CE864(s32);
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE928(s32, void (*)(s32, Unk80132ED0 *), Unk80132ED0 *);
void* func_800CE95C(s32);
void func_800CEA38(s32, s32);
s32 func_800CEA84(s32);
s32 func_800CEAA8(s32);
s32 func_800CEAD0(s32);
void func_800CEBD8(s32, s32);
void hudtimer_clearSavedAir(void);
void hudtimer_initAir(void);
void hudtimer_saveAir(void);
void hudtimer_pushWaterType(s32);
void hudtimer_popWaterType(void);
f32 hudtimer_getAirFraction(void);
s32 func_800CF6B0(void);
s32 hudtimer_getAirMaxCount(void);
void hudtimer_increaseAirMaxCount(void);
void hudtimer_showAirMeter(u32 a0);
void hudtimer_pauseAirMeter(s32);
void func_800C75C0(void);
void func_800CE628(void);
void hudtimer_updateAirMeter(void);

#endif
