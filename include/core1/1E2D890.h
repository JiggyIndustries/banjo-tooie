#ifndef __CORE1_1E2D890_H__
#define __CORE1_1E2D890_H__

#include "common.h"
#include "core1/1E2B200.h"
#include "core1/1E2D890.h"
#include "core2/rand.h"
#include "core2/1E831D0.h"
#include "core2/1EB2840.h"
#include "gl/record.h"
#include "threads.h"

void func_80015E80(s32, s32[6]);
void func_80015ECC(s32, s32[6]);
s32 func_80015F0C(s32, s32);
void func_80015F28(s32, s32[3]);
void func_80015F5C(s32, s32[3]);
s32 func_80015F84(s32);
//Is Pause Button Pressed
s32 func_80015FA0(s32);
void func_80015FFC(s32, s32[4]);
void func_80016068(s32, f32*);
void func_8001608C(void);
void func_80016734(void);
u8 controller_getError(void);
u8 func_80016800(s32);
void func_80016864(void);
OSMesgQueue* func_80016928(void);
void func_80016934(s32);
s32 func_80016A74(s32, f32*);
//Get Number of Frames button held for
s32 func_80016B30(s32, s32);
s32 func_80016B54(s32, s32);
void func_80016BDC(s32);

#endif
