#ifndef __CORE2_1E82660_H__
#define __CORE2_1E82660_H__

#include "common.h"
#include "core2/gameloop.h"
#include "core2/view.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/nc/camera_nodemanager.h"
#include "gc/sectionDll.h"
#include "gc/statusDll.h"
#include "core1/vimgr.h"

struct Unk8010FB34;

s32 func_800A877C(s32);
void func_800A8D70(s32, s32);
void func_800A8E9C(void);
void func_800A8EF0(GraphicsBuffers *, s32);
void func_800A8F68(void);
s32 func_800A8FDC(void);
s32 func_800A9010(void);
s32 func_800A907C(s32, s32, s32);
void func_800A91A8(s32);
void func_800A91F4(s32);
void func_800A92A8(s32, s32);
void func_800A9318(s32);
void func_800A9378(void);
struct Unk8010FB34 *func_800A93E4(s32);
View *func_800A93F8(s32);
s32 func_800A940C(s32);
s32 func_800A9420(s32);
s32 func_800A946C(void);
s32 func_800A9478(s32);
void func_800A9514(f32[3], f32[3]);
void func_800A95C4(void);
s32 func_800A9768(s32);
void colorImage_resetTarget(void);
void colorImage_setTarget(u16 *, s32, s32);

#endif // __CORE2_1E82660_H__
