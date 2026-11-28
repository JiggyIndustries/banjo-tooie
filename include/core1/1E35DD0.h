#ifndef __CORE1_1E35DD0_H__
#define __CORE1_1E35DD0_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/1E2C940.h"
#include "core1/1E34E70.h"
#include "core1/1E34F80.h"
#include "core1/1E357E0.h"
#include "gz/public.h"
#include "gz/reg.h"

void debugger_displayError(s32);
s32 debugger_getThreadPri(s32);
void debugger_setActive(s32);
s32 debugger_isActive(void);
s32 debugger_getType(void);

#endif
