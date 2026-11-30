#ifndef __CORE2_PARTICLE_PARTICLEDRAW_H__
#define __CORE2_PARTICLE_PARTICLEDRAW_H__

#include "common.h"
#include "core2/frame/framesetup.h"
#include "memory.h"
#include "core2/particle/particle.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/sprite/render.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"

struct FxStep;

void func_800BBD60(Emitter* emitter, GraphicsBuffers* gfx);
void func_800BBED8(Emitter* emitter, f32 arg1, f32 scale[3]);
void func_800BBFDC(Emitter* emitter, GraphicsBuffers* gfx);
void func_800BC358(Emitter* emitter, GraphicsBuffers* gfx, s32 arg2);
void func_800BC3B8(Emitter* emitter, GraphicsBuffers* gfx);
struct FxStep *func_800BC3F0(struct FxStep *arg0);
void func_800BC410(Gfx** gfx, s32 r, s32 g, s32 b);
void func_800BC474(Gfx** gfx, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void func_800BC580(Gfx** gfx, s32 x, s32 y, s32 w, s32 h);
void func_800BC5B0(Gfx** gfx, s32 x, s32 y, s32 w, s32 h);

#endif
