#ifndef __CH_ELECTRICFENCE_H__
#define __CH_ELECTRICFENCE_H__

#include "common.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/map/gsworld.h"
#include "core2/actor_cubepropsystem.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "ch/light/fader.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

void chelectricfence_entrypoint_1(Actor*, f32*);
void chelectricfence_entrypoint_2(Actor*, f32*, f32*);
void _chelectricfence_entrypoint_1(Actor*, f32*);
void _chelectricfence_entrypoint_2(Actor*, f32*, f32*);

#endif
