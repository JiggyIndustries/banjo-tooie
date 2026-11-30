#ifndef __CORE2_SHAREDANIM_H__
#define __CORE2_SHAREDANIM_H__

#include "common.h"
#include "core2/anim/animcache.h"
#include "ba/model.h"
#include "core2/gameloop.h"
#include "core2/anim/anim_defrag.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/vtxcache.h"
#include "core2/actordraw.h"
#include "core2/baddiemem.h"
#include "core2/actoranctrl.h"
#include "core2/anctrl.h"

struct ModelBin;

void func_8010DAE0(struct anctrl_s*, s32);
void func_8010DC50(s32);
void func_8010DCB4(s32);
void func_8010DD20(Actor*, s32, struct ModelBin *);
void func_8010DEFC(void);
void func_8010DF3C(void);
void func_8010DF98(void);

#endif
