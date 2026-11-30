#ifndef __CH_LOGGO_H__
#define __CH_LOGGO_H__

#include "common.h"
#include "core2/collectable.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actoranim.h"
#include "core2/actorlist.h"
#include "core2/actorcollision.h"
#include "ca/pod.h"
#include "ch/exploder.h"
#include "gc/cubesearch.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

typedef struct {
    /* 0x00 */ f32 spawnPosition[3];
} LoggoData;

#endif
