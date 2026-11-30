#ifndef __NC_BA_FLY_H__
#define __NC_BA_FLY_H__

#include "common.h"
#include "nc/dyncam.h"
#include "player.h"

#include "core1/trig.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/nc/dynamicCamera.h"
#include "core2/nc/camlookat.h"
#include "core2/nc/camyaw.h"
#include "core2/nc/camdistance.h"
#include "core2/nc/campitch.h"
#include "core2/nc/camaim.h"

// ncbafly_entrypoint_1
void ncbafly_entrypoint_2(DynCam *arg0);
void func_808000A4_ncbafly(DynCam*, f32*);
// ncbafly_entrypoint_3
void ncbafly_entrypoint_4(DynCam*, f32, f32, f32);
void _ncbafly_entrypoint_4(DynCam*, f32, f32, f32);
void ncbafly_entrypoint_5(); // callers pass a second argument it doesn't take
void _ncbafly_entrypoint_5(DynCam *, s32);

#endif
