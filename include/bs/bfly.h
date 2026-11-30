#ifndef __BS_BFLY_H__
#define __BS_BFLY_H__

#include "common.h"

#include "ba/anim.h"
#include "ba/dust.h"
#include "ba/flag.h"
#include "ba/fpctrl.h"
#include "ba/input.h"
#include "ba/key.h"
#include "ba/motor.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/roll.h"
#include "ba/statemem.h"
#include "ba/stick.h"
#include "ba/sudie.h"
#include "ba/timer.h"
#include "ba/yaw.h"

#include "bs/state.h"
#include "bs/drone.h"

#include "ch/usefeather.h"

#include "ba/boost.h"
#include "ba/fly.h"

#include "nc/ba/die.h"

#include "core1/init.h"
#include "core1/trig.h"

#include "core2/anctrl.h"

#include "core2/playerutils.h"
#include "ba/marker.h"
#include "ba/model.h"
#include "ba/groundprobe.h"
#include "ba/interrupt.h"
#include "core2/pitch.h"
#include "ba/lookat.h"
#include "ba/yawmode.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/player_spawn.h"
#include "ba/modelappendages.h"
#include "ba/stepfx.h"
#include "ba/camera.h"
#include "core2/particle/particle.h"
#include "core2/abilityprogress.h"
#include "core2/view.h"
#include "core2/time.h"
#include "core2/rand.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "bs.h"

// Code
void func_80800000_bsbfly(PlayerState*);
void func_808000AC_bsbfly(PlayerState*);
void func_80800128_bsbfly(PlayerState*);
void func_80800188_bsbfly(PlayerState*);
void func_80800248_bsbfly(PlayerState*);
void func_80800320_bsbfly(PlayerState*);
void func_808003E0_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_0(s32);
void func_8080042C_bsbfly(PlayerState*);
void func_80800454_bsbfly(PlayerState*);
void func_8080050C_bsbfly(PlayerState*);
void func_80800624_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_1(s32);
void func_808009D0_bsbfly(PlayerState*);
void func_80800A24_bsbfly(PlayerState*, s32);
void func_80800C38_bsbfly(PlayerState*);
void func_80800D50_bsbfly(PlayerState*);
s32 func_80800D80_bsbfly(PlayerState*, s32);
void func_80800F10_bsbfly(PlayerState*);
void func_80801138_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_2(s32);
void func_80801178_bsbfly(PlayerState*);
void func_80801208_bsbfly(PlayerState*);
void func_80801334_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_3(s32);
void func_8080145C_bsbfly(PlayerState*);
void func_808014E8_bsbfly(PlayerState*);
void func_808015C4_bsbfly(PlayerState*);
void func_808016B4_bsbfly(PlayerState*);
void func_8080183C_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_4(s32);
void func_8080188C_bsbfly(PlayerState*);
void func_808018D0_bsbfly(PlayerState*);
void func_808018F4_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_5(s32);
void func_8080193C_bsbfly(PlayerState*);
void func_80801980_bsbfly(PlayerState*);
void func_808019A4_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_6(s32);
void func_808019EC_bsbfly(PlayerState*);
void func_80801A1C_bsbfly(PlayerState*);
void func_80801A44_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_7(s32);
void func_80801A80_bsbfly(PlayerState*);
void func_80801AEC_bsbfly(PlayerState*);
void func_80801B80_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_8(s32);
void func_80801BB4_bsbfly(PlayerState*);
void func_80801C58_bsbfly(PlayerState*);
void func_80801C9C_bsbfly(PlayerState*);
void func_80801CBC_bsbfly(PlayerState*);
BsScript bsbfly_entrypoint_9(s32);

#endif // __BS_BFLY_H__
