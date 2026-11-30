#ifndef __BA_FLAMELINE__
#define __BA_FLAMELINE__


#include <ultra64.h>
#include "common.h"
#include "core1/init.h"
#include "ba/hitbox.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "ba/playerstate.h"

typedef struct ba_flameline_s {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ Emitter *unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x24 */ s32 unk24;
} BaFlameline;

s32 baflameline_entrypoint_0(void);
void _baflameline_entrypoint_1(PlayerState*);
// func_80800184_baflameline
void _baflameline_entrypoint_2(PlayerState*);
void _baflameline_entrypoint_3(PlayerState*);
void _baflameline_entrypoint_4(PlayerState*, f32[3]);
void _baflameline_entrypoint_5(PlayerState*, f32[3]);
void _baflameline_entrypoint_6(PlayerState*, f32);
void _baflameline_entrypoint_7(PlayerState*);

#endif // __BA_FLAMELINE__
