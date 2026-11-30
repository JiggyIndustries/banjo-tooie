#ifndef __CORE2_MODEL_ENVMAP_H__
#define __CORE2_MODEL_ENVMAP_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "core2/vtxcache.h"
#include "core2/nc/camaim.h"

struct ModelRenderState;

void func_8010EF70(struct ModelRenderState *, s32, void *, f32[3]);
void func_8010F070(MtxF*, s32*, s32);
void func_8010F270(void);

#endif
