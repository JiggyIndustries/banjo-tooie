#ifndef __CH_KLUNGO_FORCEFIELD_H__
#define __CH_KLUNGO_FORCEFIELD_H__

#include "common.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/model/modelRender.h"
#include "core2/1EC2350.h"
#include "core2/mlscalar.h"
#include "core2/actordraw.h"
#include "core2/actormodel.h"
#include "core2/actorlayer.h"
#include "ch/light/fader.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
} KlungoForcefieldData;

#endif
