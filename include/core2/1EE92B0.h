#ifndef __CORE2_1EE92B0_H__
#define __CORE2_1EE92B0_H__

#include "common.h"
#include "nc/dyncam.h"
#include "memory.h"
#include "core1/heap.h"
#include "core2/1E82660.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB3750.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1EE9AB0.h"
#include "core2/1EEC090.h"
#include "core2/1EEE770.h"
#include "nc/pod.h"
#include "nc/start.h"
#include "nc/fixposrot.h"

struct ClipState;
struct NcPod;

void func_8010F9C0(Unk8010FB34 *, s32);
s32 func_8010FAE4(Unk8010FB34 *);
void func_8010FAEC(GraphicsBuffers *, Unk8010FB34 *);
Unk8010FB34 *func_8010FB34(Unk800CA334 *, s32);
void func_8010FBD4(Unk8010FB34 *);
void func_8010FC38(Unk8010FB34 *);
void func_8010FD08(Unk8010FB34 *);
void func_8010FD38(Unk8010FB34 *, f32);
void func_8010FD60(Unk8010FB34 *, f32);
void func_8010FD88(Unk8010FB34 *);
void func_8010FDA8(Unk8010FB34 *, f32[3], f32[3]);
void func_8010FDEC(Unk8010FB34 *, f32);
void func_8010FE14(Unk8010FB34 *, f32*, f32*);
void func_8010FE34(Unk8010FB34 *, s32);
Unk800CA334 *func_8010FF80(Unk8010FB34 *);
void func_8010FF88(Unk8010FB34 *, f32*, f32*);
s32 func_8010FFA8(Unk8010FB34 *);
void func_8010FFB0(Unk8010FB34 *, f32*, f32*);
s32 func_8010FFD0(Unk8010FB34 *);
s32 func_8010FFD8(Unk8010FB34 *);
DynCam *func_80110014(Unk8010FB34 *);
struct nc_fixposrot_s *func_8011001C(Unk8010FB34 *);
struct NcPod *func_80110024(Unk8010FB34 *);
struct ClipState *func_80110060(Unk8010FB34 *);
Unk8010FB34 *func_80110068(Unk8010FB34 *, Unk800CA334 *);
void func_801100E4(Unk8010FB34 *, Unk8010FB34 *);
void func_80110164(Unk8010FB34 *);
void func_8010FE00(Unk8010FB34 *, s32, s32);
#endif
