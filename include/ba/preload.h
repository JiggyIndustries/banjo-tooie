#ifndef __BA_PRELOAD_H__
#define __BA_PRELOAD_H__

#include "common.h"
#include "core2/bs/storedState.h"
#include "core2/1E82660.h"
#include "core2/gamestate.h"
#include "core2/map/gsworld.h"
#include "ba/playerstate.h"
#include "transformations.h"

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
} BaPreloadPair;

void _bapreload_entrypoint_0(PlayerState *, enum transform_e, s16*, s16*);

#endif
