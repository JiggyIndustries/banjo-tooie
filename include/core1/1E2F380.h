#ifndef __CORE1_1E2F380_H__
#define __CORE1_1E2F380_H__

#include "common.h"
#include "core2/1E831D0.h"
#include "core1/1E2C940.h"
#include "core1/1E2D890.h"
#include "core1/1E2E730.h"
#include "core1/1E3DBE0.h"
#include "core1/1E3DC30.h"
#include "core1/1E3DE60.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "threads.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
} MotorEntry;

void func_80017850(s32);
void func_80017864(void);
s32 func_800178C4(s32, s32, f32);
s32 func_80017D74(s32, s32, f32);
void func_80017EC0(s32);
void func_80018444();
void func_800184E8();
void func_80018634(void);
void func_800187B4(s32, f32, f32, f32);
void func_800187E8(s32, f32, f32, f32);
void func_80018820(s32, f32, f32);
void func_80018854(s32, f32, f32, f32, f32, f32, f32);
void func_800189A8(s32, MotorEntry*, s16, f32, f32);
#endif
