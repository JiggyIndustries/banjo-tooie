#ifndef __BS_RIDE__
#define __BS_RIDE__


#include <ultra64.h>
#include "common.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "core2/bs/player_spawn.h"
#include "ba/stepfx.h"
#include "core2/time.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/anctrl.h"
#include "ba/anim.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "bs/state.h"
#include "ch/flysaucer.h"
#include "ch/handcart.h"
#include "su/baddiefind.h"

typedef struct {
    /* 0x00 */ s16 msg;
    /* 0x02 */ s16 anim_id;
    /* 0x04 */ f32 duration;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} BsRideAnim;

// func_80800000_bsride
// func_8080008C_bsride
// func_808000F0_bsride
// func_8080011C_bsride
void func_8080016C_bsride(PlayerState *self);
// func_8080018C_bsride
// func_808001CC_bsride
// bsride_entrypoint_0
// func_808002A0_bsride
// func_808004AC_bsride
// func_808004D8_bsride
// func_80800524_bsride
// bsride_entrypoint_1
void func_808005B8_bsride(PlayerState *self);
// func_808005D8_bsride
// func_8080060C_bsride
// func_8080066C_bsride
// bsride_entrypoint_2
// func_808006D0_bsride
// func_80800798_bsride
void func_8080084C_bsride(PlayerState *self);
// func_80800878_bsride
// func_80800904_bsride
// bsride_entrypoint_3

#endif // __BS_RIDE__
