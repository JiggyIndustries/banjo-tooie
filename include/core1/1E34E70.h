#ifndef __CORE1_1E34E70_H__
#define __CORE1_1E34E70_H__

#include "common.h"
#include "core1/1E34F80.h"
#ifdef __sgi
#include "ido/stdarg.h"
#else
#include <stdarg.h>
#endif

void console_printf(const char*, ...);
void console_printfAt(s16, s16, const char*, ...);

#endif
