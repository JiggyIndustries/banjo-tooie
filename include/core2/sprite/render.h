#ifndef __CORE2_SPRITE_RENDER_H__
#define __CORE2_SPRITE_RENDER_H__

#include "common.h"
#include "core2/sprite/sprite.h"
#include "core1/mlmtx.h"
#include "core2/gameloop.h"
#include "core2/asset.h"
#include "core2/viewport.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"

struct ImageStruct;

void func_800E22F0(GraphicsBuffers *, struct ImageStruct *);
void func_800E2434(s32);
void func_800E2440(s32, s32, s32);
void func_800E249C(s32);
void func_800E24B4(s32);
void func_800E24C0(s32);
void func_800E24CC(s32);
void func_800E24D8(s32);
void func_800E24E4(void (*)(Actor *), Actor *);
void func_800E24F8(s32, s32, s32);
void func_800E2530(f32);
void func_800E253C(f32);
void func_800E2554(f32, f32);
void func_800E2568(s32, s32);
void func_800E257C(s32);
void func_800E2588(u32);
void func_800E2594(GraphicsBuffers *, struct ImageStruct *);
s32 func_800E2720(GraphicsBuffers*, s32, s32, f32[3], f32[3], s32);
s32 func_800E28A4(GraphicsBuffers*, s32, s32, f32[3], f32[3], f32[3], s32);
void func_800E2A14(GraphicsBuffers *);
void func_800E2AA4(GraphicsBuffers*, struct ImageStruct*, s32, s32, f32[3], f32[3]);
void func_800E2C54(GraphicsBuffers*, struct ImageStruct*, s32, s32, f32[3], f32[3], f32[3]);
f32 func_800E2DF0(void);
void func_800E2E48(GraphicsBuffers*, struct ImageStruct*, s32, s32*);
void draw_2D_Image(GraphicsBuffers*, struct ImageStruct*, s32, s32*);

#endif
