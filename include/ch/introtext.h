#ifndef __CH_INTRO_TEXT_H__
#define __CH_INTRO_TEXT_H__

#include "common.h"
#include "core2/gameloop.h"
#include "core2/demo.h"
#include "core2/fx/weather_snow.h"
#include "core2/vtx/gclights.h"
#include "core2/flags_bitfield.h"
#include "core2/string.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorspawn.h"

#include "gl/dbstring.h"
#include "gc/introtext.h"
#include "ch/baddiesetup.h"
#include "fx/kern.h"
#include "su/baddiefade.h"

void _chintrotext_entrypoint_1(s32, s32, s32, s32);
s32 _chintrotext_entrypoint_2(s32);
void _chintrotext_entrypoint_3(u32, s16, s32, s32);

#endif

