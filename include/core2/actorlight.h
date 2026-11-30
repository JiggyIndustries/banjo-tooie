#ifndef __CORE2_ACTORLIGHT_H__
#define __CORE2_ACTORLIGHT_H__

#include "common.h"
#include "core2/model/modelbin.h"
#include "core2/lightset.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/vtxcache.h"
#include "core2/actormodel.h"
#include "su/baddiefade.h"

struct ModelBin;
struct LightSet;

void func_80106A20(void);
void func_80106A28(void);
void func_80106A60(void);
void func_80106A98(Actor*, struct ModelBin *);
struct LightSet *func_80106C08(void);
struct LightSet *func_80106C4C(Actor*);
void func_80106D60(Actor*, struct LightSet *, s32*);
void func_80106DA4(s32*, s32*);

#endif
