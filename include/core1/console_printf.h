#ifndef __CORE1_CONSOLE_PRINTF_H__
#define __CORE1_CONSOLE_PRINTF_H__

#include "common.h"
#include "core1/console.h"
#ifdef __sgi
#include "ido/stdarg.h"
#else
#include <stdarg.h>
#endif

void console_printf(const char*, ...);
void console_printfAt(s16, s16, const char*, ...);

#endif
