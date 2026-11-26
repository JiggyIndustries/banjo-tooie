#ifndef __CORE1_1E34F80_H__
#define __CORE1_1E34F80_H__

#include "common.h"
#include "gfx.h"
#include "core1/1E2C940.h"

void console_clear(void);
void console_setCol(u16);
void console_setCursor(u16, u16);
void console_write(u8*, s32);
void console_draw(u16 *);
void console_tintCell(u16*, s32, s32, void*);
#endif
