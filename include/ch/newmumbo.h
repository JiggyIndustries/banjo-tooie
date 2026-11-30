#ifndef __CH_NEWMUMBO_H__
#define __CH_NEWMUMBO_H__

#include "common.h"
#include "ca/pod.h"
#include "su/expression.h"
#include "su/baddiedialog.h"
#include "su/baddieaudioquick.h"

#include "ch/jujubagfx.h"

#include "gl/cutDll.h"
#include "gc/dialogcamera.h"
#include "pl/su.h"

#include "core1/trig.h"
#include "ba/activeplayer.h"
#include "core2/inventory.h"
#include "core2/time.h"

#include "core2/flags_bitfield.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"

#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/character.h"

#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actorplayer.h"

typedef struct NewMumboStruct {
	u8 unk0;
	u8 unk1;
	u8 unk2;
	u8 unk3;
	f32 unk4[3];
	u32 unk10;
	u32 unk14;
	u32 unk18;
	u32 unk1C;
	u32 unk20;
	u8 unk24;
} NewMumboStruct;

typedef struct {
	f32 unk0;
	f32 unk4;
	f32 unk8;
	f32 unkC;
	f32 unk10;
	f32 unk14;
	f32 unk18;
}MumboActorData;

void _chnewmumbo_entrypoint_0(Actor*, f32*);

#endif
