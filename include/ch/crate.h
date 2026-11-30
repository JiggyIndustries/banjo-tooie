#ifndef __CH_CRATE_H__
#define __CH_CRATE_H__

#include "common.h"
#include "core2/particle/particle.h"
#include "core2/collectable.h"
#include "core2/flags_bitfield.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "ch/baddiesetup.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"

void chcrate_entrypoint_3(s32 x, s32 y, s32 z, s32 rotation, s32 variant);
void _chcrate_entrypoint_3(s32 x, s32 y, s32 z, s32 rotation, s32 variant);

#endif
