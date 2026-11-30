#ifndef __CORE2_REFLECTION_H__
#define __CORE2_REFLECTION_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/particle/particleupdate.h"
#include "core2/view.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/frame/framesetup.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"

void func_800BC690(void);
void func_800BC8A0(void);
void func_800BC8F8(GraphicsBuffers* gfx);
void func_800BC948(GraphicsBuffers* gfx);
void func_800BCC28(f32 dst[3], f32 src[3]);
int func_800BCC58(void);
u8 func_800BCC84(void);
void func_800BCC90(Gfx** gfx);

#endif
