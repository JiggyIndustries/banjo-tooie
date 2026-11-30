#ifndef __CORE1_DEBUGGER_H__
#define __CORE1_DEBUGGER_H__

#include "common.h"
#include "core1/init.h"
#include "core1/vimgr.h"
#include "core1/console_printf.h"
#include "core1/console.h"
#include "core1/thread.h"
#include "gz/public.h"
#include "gz/reg.h"

void debugger_displayError(s32);
s32 debugger_getThreadPri(s32);
void debugger_setActive(s32);
s32 debugger_isActive(void);
s32 debugger_getType(void);

#endif
