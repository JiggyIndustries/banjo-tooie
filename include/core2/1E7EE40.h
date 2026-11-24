#ifndef __CORE2_1E7EE40_H__
#define __CORE2_1E7EE40_H__

#include "common.h"
#include "memory.h"
#include "core1/1E32FE0.h"
#include "core2/1E82660.h"
#include "core2/1EE92B0.h"
#include "ca/dbmgrDll.h"
#include "nc/ba/spline.h"

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_5 : 11;
    u16 unk1A_0 : 5;
} UNKfunc_800A5550_ARG1;

void func_800A5550(void*, UNKfunc_800A5550_ARG1*);
void func_800A5598(void*, UNKfunc_800A5550_ARG1*);
void func_800A55E0(void);
void func_800A5608(s32);
void func_800A5630(void);
void func_800A5654(void);
void func_800A56A4(void);
s32 func_800A5790(s32, s32);
s32 func_800A57EC(s32);
s32 func_800A5800(s32);
s32 func_800A5854(s32);
s32 func_800A586C(void);
s32 func_800A587C(void);
s32 func_800A5898(void);
void func_800A58A8(s32, s32);
s32 func_800A58F0(void);
s32 func_800A5904(s32);

#endif
