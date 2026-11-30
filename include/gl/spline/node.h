#ifndef __GL_SPLINE_NODE_H__
#define __GL_SPLINE_NODE_H__

#include "common.h"
#include "core2/gc/dialog.h"
#include "core2/collectable.h"
#include "core2/asset.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/actoranim.h"
#include "core2/actoranctrl.h"
#include "core2/actorspline.h"
#include "core2/anctrl.h"
#include "gl/spline/funcs.h"
#include "seq/dat.h"

struct GlSplines;

void _glsplinenode_entrypoint_0(s32, s32, s32);
s32 _glsplinenode_entrypoint_1(struct GlSplines *, Actor*, void*, void*);

#endif
