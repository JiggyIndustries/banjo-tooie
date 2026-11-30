#ifndef __BS_BEEFLY_H__
#define __BS_BEEFLY_H__

#include <ultra64.h>

#include "common.h"
#include "player.h"

#include "ba/anim.h"
#include "ba/bee.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "ba/roll.h"
#include "ba/stick.h"

#include "bs/rest.h"
#include "bs/state.h"

#include "ba/boost.h"
#include "ba/buzz.h"
#include "ba/fly.h"
#include "ba/fpctrl.h"

#include "bs/bee.h"

#include "nc/ba/fly.h"

#include "core1/trig.h"

#include "core2/anctrl.h"

#include "ba/model.h"
#include "core2/pitch.h"
#include "ba/playerposition.h"
#include "core2/bs/list.h"
#include "ba/sfx.h"
#include "core2/font/print.h"
#include "core2/particle/particle.h"
#include "core2/rand.h"
#include "core2/mlscalar.h"
#include "core2/rand.h"
#include "bs.h"

// Code
void func_80800000_bsbeefly(PlayerState*);
void func_808000A4_bsbeefly(PlayerState*);
void func_8080010C_bsbeefly(PlayerState*);
void func_808001C4_bsbeefly(PlayerState*);
void func_808002B0_bsbeefly(PlayerState*);
BsScript bsbeefly_entrypoint_0(s32);
void func_808002E4_bsbeefly(PlayerState*);
void func_8080039C_bsbeefly(PlayerState*);
void func_80800480_bsbeefly(PlayerState*);
void func_808005B0_bsbeefly(PlayerState*);
void func_80800600_bsbeefly(PlayerState*);
void func_80800708_bsbeefly(PlayerState*);
void func_80800B18_bsbeefly(PlayerState*);
BsScript bsbeefly_entrypoint_1(s32);
void func_80800B54_bsbeefly(PlayerState*);
void func_80800BA4_bsbeefly(PlayerState*);
void func_80800BE8_bsbeefly(PlayerState*);
BsScript bsbeefly_entrypoint_2(s32);
void func_80800C2C_bsbeefly(PlayerState*);
void func_80800C5C_bsbeefly(PlayerState*);
void func_80800C94_bsbeefly(PlayerState*);
BsScript bsbeefly_entrypoint_3(s32);
void func_80800CE0_bsbeefly(PlayerState*);
void func_80800D10_bsbeefly(PlayerState*);
void func_80800D50_bsbeefly(PlayerState*);
BsScript bsbeefly_entrypoint_4(s32);

#endif // __BS_BEEFLY_H__
