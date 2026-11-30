#ifndef __BA_SUB__
#define __BA_SUB__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/hitbox.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/sfx/source.h"
#include "core2/time.h"
#include "core2/anim/boneoverride.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actorevent.h"
#include "core2/sfxchannel.h"
#include "ba/egg/cursor.h"
#include "ba/egg/fire.h"
#include "ba/wobble.h"
#include "ba/yaw.h"
#include "ch/baddiesetup.h"
#include "ch/ping.h"
#include "ch/torpedo.h"

typedef struct ba_sub_s {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ Unk80132ED0 *unk2C[10];
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ u8 unk5C;
    /* 0x5D */ u8 unk5D;
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ u8 unk5F;
    /* 0x60 */ f32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;
} BaSub;

void func_80800834_basub(PlayerState*);
void _basub_entrypoint_1(PlayerState *);
void _basub_entrypoint_10(PlayerState*);
void _basub_entrypoint_11(PlayerState*, f32);
void _basub_entrypoint_12(PlayerState*, f32);
void _basub_entrypoint_13(PlayerState*, f32);
void _basub_entrypoint_14(PlayerState*);
void basub_entrypoint_15(PlayerState*, s32);
void _basub_entrypoint_15(PlayerState*, s32);
f32 _basub_entrypoint_2(PlayerState*);
void _basub_entrypoint_3(PlayerState*, f32, f32);
void _basub_entrypoint_4(s32);
void _basub_entrypoint_5(PlayerState*);
void _basub_entrypoint_6(Unk80132ED0*, s32, s32);
void _basub_entrypoint_7(s32, s32);
void _basub_entrypoint_8(PlayerState*, f32);
void _basub_entrypoint_9(PlayerState*);

#endif // __BA_SUB__
