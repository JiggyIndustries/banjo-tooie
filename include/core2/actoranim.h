#ifndef __CORE2_ACTORANIM_H__
#define __CORE2_ACTORANIM_H__

#include "common.h"
#include "core2/anctrl.h"
#include "core2/rand.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranctrl.h"

struct Unkfunc_800E0960_1;

s32 __subaddie_set_state(Actor*, u32);
void func_80101CDC(Actor*, f32);
void func_80101D4C(Actor*);
void func_80101D7C(Actor*);
void func_80101DAC(Actor*, s32);
s32 func_80101DDC(Actor*);
s32 func_80101E14(Actor*, f32);
s32 func_80101E4C(Actor*, f32*);
void func_80101EE4(Actor*, f32);
f32 func_80101F24(Actor *);
s32 func_80101F64(Actor *, s32);
void func_80101FDC(Actor*, u32);
void func_80102078(Actor*, f32);
void func_801020DC(Actor*, s32);
s32 func_80102128(Actor*, s32, s32, f32, s32);
void func_80102190(Actor*, s32);
int func_801021BC(Actor*, s32);
void func_80102204(Actor*);
s32 func_801022E4(Actor*);
s32 func_80102320(Actor*, f32, f32);
//Set actor state 
void func_80102424(Actor*, s32);
struct Unkfunc_800E0960_1 *func_8010262C(Unk80132ED0*, u32);

typedef struct Vec3s32 {
    s32 x, y, z;
} Vec3s32;
void func_801026CC(Actor*, Vec3f, f32);

#endif
