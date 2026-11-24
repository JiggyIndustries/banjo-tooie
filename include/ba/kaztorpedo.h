#ifndef __BA_KAZTORPEDO_H__
#define __BA_KAZTORPEDO_H__

#include <ultra64.h>

#include "core1/1E2B200.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E78170.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EABAC0.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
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
