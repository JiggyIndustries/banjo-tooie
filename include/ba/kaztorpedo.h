#ifndef __BA_KAZTORPEDO_H__
#define __BA_KAZTORPEDO_H__

#include <ultra64.h>

#include "core1/trig.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/storedState.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/huditem.h"
#include "core2/time.h"
#include "core2/anim/boneoverride.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "ba/playerstate.h"

typedef struct ba_kaztorpedo_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ u8 unk1C;
} BaKazTorpedo;

extern f32 _bakaztorpedo_entrypoint_1(PlayerState *self);
extern void _bakaztorpedo_entrypoint_2(PlayerState *self);
void _bakaztorpedo_entrypoint_3(PlayerState*);
extern void _bakaztorpedo_entrypoint_4(PlayerState *self);
extern void _bakaztorpedo_entrypoint_5(PlayerState *self, f32, f32);
extern void _bakaztorpedo_entrypoint_6(PlayerState *self, s32);
extern void _bakaztorpedo_entrypoint_7(PlayerState *self, f32);
extern void _bakaztorpedo_entrypoint_8(PlayerState *self);

#endif // __BA_KAZTORPEDO_H__
