#ifndef __BA_MODEL_H__
#define __BA_MODEL_H__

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

struct DbSkeleton;

struct ModelBin;

u8 func_8009224C(PlayerState*);
s32 func_80092258(PlayerState*);
u8 func_8009239C(PlayerState *);
void func_80092444(PlayerState*, GraphicsBuffers *);
void func_8009272C(PlayerState*, s32);
void func_80092744(PlayerState*, s32);
void func_80092750(PlayerState*, s32, s32, s32, s32);
void func_80092778(PlayerState*);
void func_80092864(PlayerState *, f32);
void func_80092880(PlayerState *, s32);
void func_80092898(PlayerState*);
void func_80092A1C(PlayerState*);
void func_80092AA4(PlayerState*);
void func_80092AB0(PlayerState*);
Unkfunc_800E0960_1 *func_80092AD8(PlayerState *);
struct ModelBin *func_80092B04(PlayerState *, s32);
s32 player_getCurrentModel(PlayerState*);
// This might take a s32 instead of a PlayerState pointer
// This might return a s32 instead of a PlayerState pointer
f32 func_80092B8C(PlayerState*, f32*);
s32 func_80092BC4(PlayerState*);
f32 func_80092BD0(PlayerState*);
f32 player_getModelScale(PlayerState*);
f32 player_getModelYaw(PlayerState *);
f32 func_80092BF4(PlayerState *);

void func_80092C00(PlayerState*, f32[3]);
void func_80092C24(PlayerState*, f32[3]);
void func_80092C48(PlayerState*, f32[3]);
void func_80092C6C(PlayerState*, f32[3]);
void func_80092C90(PlayerState*, f32*, s32);
s32 func_80092CDC(PlayerState*, f32*, s32);
void func_80092D18(PlayerState*, f32*);
void func_80092D44(PlayerState*, f32[3]);
void func_80092D9C(PlayerState*, f32 *);
void func_80092DC0(PlayerState*, f32 *);
void func_80092DE4(PlayerState*, f32 *);
void func_80092E08(PlayerState*, f32 *);
void func_80092E2C(PlayerState*, f32 *);
void func_80092E5C(PlayerState*, f32 *);
s32 func_80092EA4(PlayerState*);
s32 func_80092EB0(PlayerState*);
void func_80092EBC(PlayerState*, s32);
void func_80092EC8(PlayerState*, s32);
void func_8009312C(PlayerState*, s32);
void func_8009316C(PlayerState *, s32);
void func_800931AC(PlayerState*, s32);
void player_setModelScale(PlayerState*, f32);
void player_setModelYaw(PlayerState*, f32);
void func_800932BC(PlayerState*, f32);
void func_800932CC(PlayerState*, s32);
void func_80093300(PlayerState*, f32);
void func_8009332C(PlayerState*, f32);
void func_80093360(PlayerState*, f32);
void func_80093370(PlayerState*, s32);
void func_8009337C(PlayerState*, s32);
void func_80093388(PlayerState*);
void func_80093448(PlayerState*);
void func_800934C4(PlayerState*);
void func_80093504(PlayerState *, f32 *, f32 *);
void func_80093528(PlayerState*);
void func_80093584(PlayerState*); 
void func_8009359C(PlayerState *, s32);
void func_800936CC(PlayerState *, s32);
void func_800936E8(PlayerState*, s32);
s32 func_800936F4(PlayerState *);
void func_80093700(PlayerState*, s32);
s32 func_80093DF4(PlayerState*, s32);
void func_80093E18(PlayerState *, GraphicsBuffers *);
struct ModelBin *func_80093F7C(PlayerState*, s32);
s32 func_80094348(PlayerState*, s32);
void func_80094390(PlayerState*);
s32 func_800944E0(PlayerState *, s32);
s32 func_800944F8(PlayerState*, s32);
//Get Current Egg Type

s32 func_80094510(PlayerState *);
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
void func_80094E40(s32);
// This might return a s32 instead of a PlayerState pointer

struct DbSkeleton *modelbin_getSkeleton(ModelBin *);

#endif // __BA_MODEL_H__
