#ifndef __BA_CARRIEDOBJ_H__
#define __BA_CARRIEDOBJ_H__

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

s32 func_8008F4F0(PlayerState *, Unk80132ED0 *);
s32 func_8008F568(PlayerState*, PropId, Actor**);
void func_8008F6B8(PlayerState*, PropId);
void func_8008F748(PlayerState *, PropId, Actor *);
void inventory_incrementByProp(PlayerState *, PropId);
void func_8008F7B4(PlayerState *, PropId);
s32 inventory_getValueByProp(PlayerState *, PropId);
void inventory_showValueByProp(PlayerState *, PropId);
void func_8008F880(Unk80132ED0*, f32*);

#endif // __BA_CARRIEDOBJ_H__
