#ifndef __BA_EGG_SETUP__
#define __BA_EGG_SETUP__


#include "common.h"
#include "core1/trig.h"
#include "ba/model.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/sfx/source.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/sfxchannel.h"
#include "ba/babykaz.h"
#include "ba/playerstate.h"
#include "ch/baddiesetup.h"
#include "ch/egg/clockwork.h"
#include "ch/egg/fire.h"
#include "ch/egg/golden.h"
#include "ch/egg/grenade.h"
#include "ch/egg/ice.h"
#include "ch/egg/normal.h"
#include "ch/egg/proximity.h"

typedef struct ba_egg_setup_s {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ u8 unk24;
} BaEggSetup;

s32 baeggsetup_entrypoint_0(void);
// func_80800008_baeggsetup
void _baeggsetup_entrypoint_1(s32);
void _baeggsetup_entrypoint_3(s32, s32, f32[3], f32[3], f32[3]);
// baeggsetup_entrypoint_2
// baeggsetup_entrypoint_3
void _baeggsetup_entrypoint_4(s32);
// baeggsetup_entrypoint_5
void _baeggsetup_entrypoint_6(PlayerState*, s32, f32*, f32*, f32*);
void _baeggsetup_entrypoint_7(PlayerState *, void (*)(s32));
// baeggsetup_entrypoint_7
void _baeggsetup_entrypoint_8(PlayerState*, s32);
// baeggsetup_entrypoint_9
void _baeggsetup_entrypoint_10(PlayerState*);

#endif // __BA_EGG_SETUP__
