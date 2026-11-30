#ifndef __CH_APPEAR_FX_H__
#define __CH_APPEAR_FX_H__

#include "common.h"
#include "memory.h"
#include "core1/init.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/sprite/render.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "ch/baddiesetup.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} AppearFxParticle;

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 max;
    /* 0x04 */ u16 flags;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 alpha;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s16 type;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ BaddieLink link;
    /* 0x1C */ AppearFxParticle particles[1];
} AppearFxData;

typedef struct {
    /* 0x00 */ s32 asset;
    /* 0x04 */ f32 scale;
} AppearFxModel;

void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
void _chappearfx_entrypoint_2(Actor*, s32, s32, f32);
void _chappearfx_entrypoint_3(Unk80132ED0*, s32, s32, s32);
void chappearfx_entrypoint_3(Unk80132ED0*, s32, s32, s32);

#endif
