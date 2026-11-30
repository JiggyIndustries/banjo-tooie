#ifndef __BA_SETUP__
#define __BA_SETUP__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "core2/playerutils.h"
#include "ba/model.h"
#include "core2/bs/statemachine.h"
#include "core2/bs/storedState.h"
#include "ba/modelappendages.h"
#include "ba/stepfx.h"
#include "core2/demo.h"
#include "core2/collision/dispatch.h"
#include "core2/abilityprogress.h"
#include "core2/flags_bitfield.h"
#include "core2/timescore.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/shoes.h"
#include "ba/statetimer.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "gc/cubesearch.h"
#include "gc/level.h"
#include "ge/markersDll.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"
#include "pl/camera.h"
#include "su/deathmatch.h"

typedef struct ba_setup_s {
    /* 0x00 */ s32 unk0;
} BaSetup;

s32 basetup_entrypoint_0(void);
// func_80800008_basetup
// func_80800080_basetup
// func_80800140_basetup
// func_80800194_basetup
// basetup_entrypoint_1
void _basetup_entrypoint_1(s32, s32);
// func_808002D4_basetup
// func_80800394_basetup
// func_80800534_basetup
// func_808006F0_basetup
// func_8080071C_basetup
// func_80800778_basetup
// basetup_entrypoint_2
void _basetup_entrypoint_3(PlayerState *);
void basetup_entrypoint_4(PlayerState *arg0);
void _basetup_entrypoint_4(PlayerState *);

#endif // __BA_SETUP__
