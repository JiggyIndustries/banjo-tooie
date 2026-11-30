#ifndef __BA_SHADOW_H__
#define __BA_SHADOW_H__

#include "common.h"
#include "core2/1E82660.h"
#include "core2/demo.h"
#include "core2/reflection.h"
#include "core2/collision/dispatch.h"
#include "core2/vtx/gclights.h"
#include "core2/gamestate.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/float_asm.h"
#include "core2/character.h"
#include "core2/actorlist.h"
#include "core2/actorlayer.h"
#include "pl/su.h"

void playerShadow_drawProjected(Actor*, f32*, f32*, f32*, s32);
void playerShadow_drawFromLights(Actor*);
void func_800A70B0(Unk80132ED0 *);
void func_800A70D0(Unk80132ED0 *, s32);
void func_800A7108(Unk80132ED0 *, f32);

#endif
