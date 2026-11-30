#ifndef __CORE2_PROPMODELLIST_H__
#define __CORE2_PROPMODELLIST_H__

#include "common.h"
#include "core2/sprite/sprite.h"
#include "core2/font.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/sprite/render.h"
#include "core2/ml.h"

struct ImageStruct;
struct ModelBin;

void func_800BFAD0(GraphicsBuffers *, f32*, f32*, f32, s32);
void func_800BFB58(GraphicsBuffers*, f32*, f32, s32, s32, s32, s32, s32, s32);
struct ModelBin *func_800BFC34(s32);
struct ModelBin *func_800BFC54(s32);
void func_800BFC74(s32);
struct ImageStruct *func_800BFC94(s32);
void func_800BFCB4(void);
void func_800BFCBC(void);
void func_800BFCC4(s32);

#endif
