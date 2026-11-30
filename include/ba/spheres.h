#ifndef __BA_SPHERES_H__
#define __BA_SPHERES_H__

#include "common.h"

#include <ultra64.h>
#include "ba/yaw.h"
#include "core1/trig.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "core2/ml.h"
#include "ba/playerapi.h"
#include "memory.h"
#include "ba/playerstate.h"
#include "bs/state.h"

f32 func_8009E138(PlayerState *, s32);
void func_8009E154(PlayerState *, s32, f32 *);
void func_8009E388(PlayerState *);
void func_8009E390(PlayerState*);
void func_8009E474(PlayerState *);
void func_8009E4AC(PlayerState *);
void func_8009E4E0(PlayerState *, s32, void (*)(PlayerState *, f32 *, s16));
void func_8009E4FC(PlayerState*, s32, f32, f32, f32);
void func_8009E53C(PlayerState *, s32, f32);
void func_8009E55C(PlayerState *, s32, f32);
void func_8009E5A4(PlayerState *, s32, s32);

#endif // __BA_SPHERES_H__
