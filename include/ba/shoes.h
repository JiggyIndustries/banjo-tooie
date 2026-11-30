#ifndef __BA_SHOES_H__
#define __BA_SHOES_H__

#include "common.h"
#include "core2/bs/storedState.h"
#include "ba/modelappendages.h"
#include "core2/playerutils.h"
#include "ba/activeplayer.h"
#include "ba/model.h"
#include "ba/playerposition.h"
#include "ba/sfx.h"
#include "core2/bs/statemachine.h"
#include "ba/stepfx.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/map/cutscene_triggers.h"
#include "core2/time.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/character.h"
#include "core2/musicplayer.h"
#include "ba/alarm.h"
#include "ba/flag.h"
#include "ba/physics.h"
#include "ba/playerstate.h"
#include "ba/statetimer.h"

typedef enum ShoeTypes {

	SHOETYPE_NO_SHOES = 0x2,
	SHOETYPE_TURBO_TRAINER = 0x3,
	SHOETYPE_CLAW_CLAMBER = 0x4,
	SHOETYPE_SPRINGY_STEP = 0x5
} ShoeType;

//Get Type of shoe being worn
ShoeType _bashoes_entrypoint_1(PlayerState *self);
s32 _bashoes_entrypoint_2(PlayerState *self);
void _bashoes_entrypoint_3(PlayerState*);
void _bashoes_entrypoint_4(PlayerState*);
void _bashoes_entrypoint_5(PlayerState *self, s32);
void _bashoes_entrypoint_6(PlayerState *self, s32);
void bashoes_entrypoint_6(PlayerState *self, s32);
void _bashoes_entrypoint_7(PlayerState*, void (*)(PlayerState *, s32, s32));
void _bashoes_entrypoint_8(PlayerState*, void (*)(PlayerState *, s32));
s32 _bashoes_entrypoint_9(PlayerState *self);
void _bashoes_entrypoint_10(PlayerState *self, f32);
void _bashoes_entrypoint_11(PlayerState *self, s32);
void _bashoes_entrypoint_13(PlayerState*);
void _bashoes_entrypoint_14(PlayerState *self);
void _bashoes_entrypoint_15(PlayerState *);
void _bashoes_entrypoint_16(PlayerState *self);
void _bashoes_entrypoint_17(PlayerState *self);
void _bashoes_entrypoint_18(PlayerState *self);
void _bashoes_entrypoint_19(PlayerState *self);
void _bashoes_entrypoint_20(PlayerState *self);

#endif // __BA_SHOES_H__
