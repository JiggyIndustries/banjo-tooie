#ifndef __BA_PLAYERAPI_H__
#define __BA_PLAYERAPI_H__

#include "common.h"
#include "core2/demo.h"
#include "ba/playerstate.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/roll.h"
#include "ba/shoes.h"
#include "ba/statetimer.h"
#include "ba/stick.h"
#include "ba/yaw.h"
#include "core1/heap.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/hitbox.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/bounds.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "ba/lookat.h"
#include "core2/bs/statemachine.h"
#include "ba/modelappendages.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/inventory.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actorlist.h"
#include "memory.h"
#include "vector.h"
#include "freelist.h"
#include "bs/jump.h"
#include "core2/mlcurve.h"

void player_destroy(PlayerState*);
int func_800F38A8(PlayerState*, s32);
s32 func_800F3930(PlayerState*, s32, s32);
f32 func_800F3B3C(PlayerState*, f32*, s32);
f32 func_800F3B90(PlayerState*, f32*);
void player_getCoords_Dupe(PlayerState*, f32*);
void func_800F3BD0(PlayerState*, s32, f32[3]);
void player_getRotation(PlayerState*, f32[3]);
s32 player_movementGroup(PlayerState*);
s32 func_800F40EC(PlayerState*);
void func_800F4200(PlayerState*, f32*);
s32 func_800F4244(PlayerState*);
s32 func_800F424C(PlayerState*);
PlayerState* func_800F43A8(s32);
void func_800F44DC(PlayerState*, s32);
void func_800F452C(PlayerState*, f32*);
void func_800F457C(PlayerState*, s32);
void func_800F45B0(PlayerState*, s32, f32*);
void func_800F4648(PlayerState*, f32*);
void func_800F468C(PlayerState*);
PlayerState* func_800F46D8(PlayerState*);
f32 func_800F3780(f32, Vec2f *, s16);
s32 func_800F3A78(PlayerState *, s32, s32);
void func_800F4524(PlayerState *, s32);
void player_setRotation(PlayerState *, f32[3]);

#endif // __BA_PLAYERAPI_H__
