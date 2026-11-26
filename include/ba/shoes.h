#ifndef __BA_SHOES_H__
#define __BA_SHOES_H__

#include "common.h"
#include "core2/1E78170.h"
#include "core2/1E79FD0.h"
#include "core2/1E66990.h"
#include "core2/1E691A0.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E7BFA0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EA0AA0.h"
#include "core2/1EB2840.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED4E30.h"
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
