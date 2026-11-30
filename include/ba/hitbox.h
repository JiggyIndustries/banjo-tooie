#ifndef __BA_HITBOX_H__
#define __BA_HITBOX_H__

#include <ultra64.h>

#include "ba/playerstate.h"
#include "ba/flag.h"
#include "ba/hold.h"
#include "ba/physics.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "ch/baddiesetup.h"
#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "ba/playerposition.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "core2/collider.h"
#include "core2/inventory.h"
#include "core2/ml.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "player.h"

void func_8008ED88(PlayerState *, f32 *, Unk80132ED0 *);
void func_8008EE88(PlayerState *, f32);
void func_8008EEC4(PlayerState *, f32 *, f32, s32);
s32 func_8008EF3C(PlayerState*, Unk80132ED0 *);
s32 func_8008F4F0(PlayerState *, Unk80132ED0 *);
s32 func_8008F568(PlayerState*, s32, Actor**);
void func_8008F6B8(PlayerState*, s32);
void func_8008F748(PlayerState *, s32, Actor *);
void inventory_incrementByProp(PlayerState *, s32);
void func_8008F7B4(PlayerState *, s32);
s32 inventory_getValueByProp(PlayerState *, s32);
void inventory_showValueByProp(PlayerState *, s32);
void func_8008F880(Unk80132ED0*, f32*);

#endif // __BA_HITBOX_H__
