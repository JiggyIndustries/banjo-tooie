#ifndef __CH_BOGGY_FISH_H__
#define __CH_BOGGY_FISH_H__

#include "common.h"
#include "core2/inventory.h"
#include "core2/asset.h"
#include "core2/flags_bitfield.h"
#include "core2/anim/animtexturecache.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"

#include "core2/actorspline.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"

#include "gl/cutDll.h"

typedef struct {
	f32 unk0[3];
	f32 unkC;
	f32 unk10;
	f32 unk14;
	f32 unk18;
	f32 unk1C;
}BoggyFishActorData;

#endif