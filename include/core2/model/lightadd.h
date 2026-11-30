#ifndef __CORE2_MODEL_LIGHTADD_H__
#define __CORE2_MODEL_LIGHTADD_H__

#include "common.h"
#include "core1/mlmtx.h"
#include "core2/model/volumelist.h"
#include "core2/vtx/gclights.h"
#include "core2/model/modelRender.h"
#include "core2/ml.h"

struct VertexList;

void func_8010F384(ModelRenderState *, s32, f32 *);
void func_8010F68C(struct VertexList *, GlPackVtx *);
void func_8010F950(ModelRenderState *, s32, void *, f32 *);

#endif
