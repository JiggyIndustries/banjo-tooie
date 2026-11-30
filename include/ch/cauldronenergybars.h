#ifndef __CH_CAULDRONENERGYBARS_H__
#define __CH_CAULDRONENERGYBARS_H__

#include "common.h"
#include "ch/electricfence.h"
#include "su/baddieaudioloop.h"
#include "su/baddieDll.h"
#include "su/jiggy.h"
#include "gl/cutDll.h"

#include "core2/cheat.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/mlscalar.h"
#include "core2/actor_cubepropsystem.h"

#include "core2/actorcollision.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}CauldronEnergyBarsData;

#endif
