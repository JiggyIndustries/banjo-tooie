#ifndef __CH_DOOR_MAKE_H__
#define __CH_DOOR_MAKE_H__

#include "common.h"
#include "memory.h"
#include "core1/trig.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorcollision.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u16 unk4_15 : 1;
    /* 0x04 */ u16 unk4_0 : 15;
    /* 0x06 */ s16 unk6;
} DoorMakeUnk1E;

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 flagId;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ u32 type : 6;
    /* 0x08 */ u32 unk8_25 : 1;
    /* 0x08 */ u32 unk8_24 : 1;
    /* 0x09 */ u8 pad9;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10[3];
    /* 0x16 */ s16 unk16[3];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ DoorMakeUnk1E unk1E[2];
    /* 0x2E */ s16 unk2E[3];
    /* 0x34 */ s16 unk34[5];
    /* 0x3E */ s16 unk3E[5];
} DoorMakeData;

s32 _chdoormake_entrypoint_0(Actor*, f32, s32, s32);
s32 _chdoormake_entrypoint_1(Actor*, f32, s32, s32);
s32 _chdoormake_entrypoint_2(Actor*, f32, f32, f32, s32, s32);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
s32 _chdoormake_entrypoint_4(Actor*, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_entrypoint_7(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_10(Actor*, s32, s32);
void _chdoormake_entrypoint_11(Actor*, s32, f32);
void _chdoormake_entrypoint_12(Actor*, s32, u16);

#endif
