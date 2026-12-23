#ifndef __BA_EGGAMMO_H__
#define __BA_EGGAMMO_H__

#include <ultra64.h>

#include "core2/character.h"
#include "ba/playerstate.h"
#include "ba/physics.h"

#include "core2/anctrl.h"
#include "core2/anim/animcache.h"
#include "core2/1E75B90.h"
#include "ba/modelappendages.h"
#include "ba/light.h"
#include "ba/camera.h"
#include "ba/shadow.h"
#include "core2/gameloop.h"
#include "core2/anim/anim_defrag.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/inventory.h"
#include "core2/huditem.h"
#include "core2/asset.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/anim/boneoverride.h"
#include "core2/mlmtxf.h"
#include "core2/vtxcache.h"
#include "core2/actorspawn.h"
#include "ba/preload.h"
#include "gc/egg.h"
#include "ba/egg/fire.h"
#include "core1/mlmtx.h"
#include "ba/backpack.h"
#include "ba/roll.h"
#include "ba/input.h"
#include "ba/invisible.h"
#include "ch/baddiesetup.h"

s32 func_80094348(PlayerState*, s32);
void func_80094390(PlayerState*);
s32 func_800944E0(PlayerState *, s32);
s32 func_800944F8(PlayerState*, s32);
//Get Current Egg Type

s32 player_getCurrentEggType(PlayerState *);
void func_80094538(PlayerState*);
void func_80094574(PlayerState *, s32);
void func_80094644(PlayerState*);
void func_800946C4(PlayerState*, s32);
void func_800947EC(PlayerState *, s32, s32);
void func_80094824(PlayerState*);
void func_80094864(PlayerState*);
int func_800949BC(PlayerState*);
s32 func_80094A10(PlayerState*);

//Show amount of eggs for currently selected egg type

void func_80094AB4(PlayerState*);
s32 func_80094B14(PlayerState *);
//Do we have eggs for current type
s32 func_80094BC0(PlayerState *);
void func_80094C0C(PlayerState*, s32);
s32 func_80094C64(PlayerState*, s32);
void func_80094C88(PlayerState*);
s32 func_80094DA8(PlayerState*);
void egg_playSwapSound(s32);

#endif // __BA_EGGAMMO_H__
