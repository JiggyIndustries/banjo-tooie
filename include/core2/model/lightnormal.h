#ifndef __CORE2_MODEL_LIGHTNORMAL_H__
#define __CORE2_MODEL_LIGHTNORMAL_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/model/volumelist.h"
#include "core2/lightset.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "gl/packvtx.h"

struct ModelRenderState;

void func_8010E070(void);
void func_8010E204(struct ModelRenderState *, s32, f32 *);
void func_8010E2C4(struct ModelRenderState *, s32, LightSet*, f32 *);
void func_8010E334(void);
void func_8010E358(void);
void func_8010E390(void);
LightSet* func_8010E3B8(void);
void func_8010E3C4(MtxF*, s32*, f32*);
void func_8010E4C4(MtxF*, s32*, s32);
void func_8010E7F4(void);

#endif
